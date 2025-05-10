#include "main.h"

int global_pid = 0;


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

    printf("Cantidad de argumentos: %d\n", argc);
for (int i = 0; i < argc; i++) {
    printf("argv[%d] = %s\n", i, argv[i]);
}

    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char * pseudocode_file = argv[1];
    int process_size = atoi(argv[2]);
    printf("Argumentos recibidos:\n");
    printf("Archivo pseudocódigo: %s\n", pseudocode_file);
    printf("Tamaño del proceso: %d\n", process_size);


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
 
    start_queues();
    start_semaphores();
    create_process(pseudocode_file, process_size, global_pid);
    printf("Proceso creado con exito");
    t_package *package = package_to_send(global_pid, process_size);

    connect_kernel_memory(ip_memoria, puerto_memoria, global_pid, process_size,package);

    global_pid++;

    //Creamos los hilos para levantar a la vez el dispatch y el interrupt
    pthread_t dispatch_thread, interrupt_thread;
    pthread_create(&dispatch_thread, NULL, start_kernel_as_server, dispatch_args);
    pthread_create(&interrupt_thread, NULL, start_kernel_as_server, interrupt_args);
    //Ejecuto los hilos
    pthread_join(dispatch_thread, NULL);
    pthread_join(interrupt_thread, NULL);

    //Conectamos el kernel a la memoria
    
    // Esperamos el enter y comenzamos con la planificacion
    //wait_large_term_init(&large_term_semaphore);
    
    //return EXIT_SUCCESS;

    free(dispatch_args);
    free(interrupt_args);
    config_destroy(config);
    
}

