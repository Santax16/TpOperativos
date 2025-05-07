#include "main.h"

int global_pid = 0;

char *ip_memoria;
char *puerto_memoria;
char *puerto_escucha_dispatch;
char *puerto_escucha_interrupt;
char *puerto_escucha_io;
char *algoritmo_planificacion;
char *algoritmo_cola_new;
char *alfa;
char *tiempo_suspension;
char *log_level;

void read_configs_kernel(t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_escucha_dispatch = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH");
    puerto_escucha_interrupt = config_get_string_value(config, "PUERTO_ESCUCHA_INTERRUPT");
    puerto_escucha_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO");
    algoritmo_planificacion = config_get_string_value(config, "ALGORITMO_PLANIFICACION");
    algoritmo_cola_new = config_get_string_value(config, "ALGORITMO_COLA_NEW");
    alfa = config_get_string_value(config, "ALFA");
    tiempo_suspension = config_get_string_value(config, "TIEMPO_SUSPENSION");
    log_level = config_get_string_value(config,"LOG_LEVEL");

}

int main(int argc, char *argv[]) {

    if (argc < 0) {
        fprintf(stderr, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char *pseudocode_file = argv[1];
    int process_size = atoi(argv[2]);

    //Conexiones del Kernel a los otros modulos
    t_config *config = config_create("kernel.config");
    read_configs_kernel(config);

    //Asocio los respectivos argumentos al dispatch
    server_args_t *dispatch_args = malloc(sizeof(server_args_t));
    dispatch_args->port = puerto_escucha_dispatch;
    dispatch_args->type = "DISPATCH";

    //Asocio los respectivos argumentos al interrupt
    server_args_t *interrupt_args = malloc(sizeof(server_args_t));
    interrupt_args->port = puerto_escucha_interrupt;
    interrupt_args->type = "INTERRUPT";

    //Creamos los hilos para levantar a la vez el dispatch y el interrupt
    pthread_t dispatch_thread, interrupt_thread;
    pthread_create(&dispatch_thread, NULL, start_kernel_as_server, dispatch_args);
    pthread_create(&interrupt_thread, NULL, start_kernel_as_server, interrupt_args);

    //Conectamos el kernel a la memoria
    global_pid++;
    create_process(archivo_pseudocodigo, tamanio_proceso,global_pid); 
    connect_kernel_memory(ip_memoria, puerto_memoria, global_pid, process_size);
    
    // Esperamos el enter y comenzamos con la planificacion
    //wait_large_term_init(&large_term_semaphore);
    
    return EXIT_SUCCESS;

}

