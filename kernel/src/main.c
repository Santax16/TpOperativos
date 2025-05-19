#include "global.h"
#include <utilsKernel/planificacion.h>
#include "functionsKernel.h"
#include <utils/semaforos.h>

void read_configs_kernel(t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_escucha_dispatch = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH");
    puerto_escucha_interrupt = config_get_string_value(config, "PUERTO_ESCUCHA_INTERRUPT");
    puerto_escucha_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO");
    algoritmo_corto_plazo = config_get_string_value(config, "ALGORITMO_CORTO_PLAZO");
    algoritmo_ingreso_a_ready = config_get_string_value(config, "ALGORITMO_INGRESO_A_READY");
    alfa = config_get_string_value(config, "ALFA");
    estimacion_inicial = config_get_string_value(config, "ESTIMACION_INICIAL");
    tiempo_suspension = config_get_string_value(config, "TIEMPO_SUSPENSION");
    log_level = config_get_string_value(config,"LOG_LEVEL");

}

//int global_pid = 1;
extern t_log * logger1;

pthread_t long_term_thread;
pthread_t short_term_thread;
pthread_t dispatch_thread;
pthread_t interrupt_thread;

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char * pseudocode_file = argv[1];
    int process_size = atoi(argv[2]);

    start_queues();
    start_semaphores();
    
    //wait_large_term_init(&large_term_semaphore);
 
    t_long_term_args* args = malloc(sizeof(t_long_term_args));
    //args->pid = global_pid;
    args->size = process_size;
    args->pseudocode_file = strdup(pseudocode_file);
    
    //Creamos el hilo de largo plazo
    int err_long = pthread_create(&long_term_thread, NULL, long_term_planning, args);
    pthread_detach(long_term_thread);

    if(err_long != 0){
        log_error(logger1, "Error al crear el hilo de largo plazo");
    }

    //Creamos el hilo de corto plazo
    int err_short = pthread_create(&short_term_thread, NULL, short_term_planning, NULL);
    pthread_detach(short_term_thread);

    if(err_short != 0){
        log_error(logger1, "Error al crear el hilo de corto plazo");
    }

    //global_pid++;

    //Asocio los respectivos argumentos al dispatch
    server_args_t *dispatch_args = malloc(sizeof(server_args_t));
    dispatch_args->port = puerto_escucha_dispatch;
    dispatch_args->type = "DISPATCH";

    //Asocio los respectivos argumentos al interrupt
    server_args_t *interrupt_args = malloc(sizeof(server_args_t));
    interrupt_args->port = puerto_escucha_interrupt;
    interrupt_args->type = "INTERRUPT";

    //Creamos los hilos para levantar a la vez el dispatch y el interrupt
    pthread_create(&dispatch_thread, NULL, start_kernel_as_server, dispatch_args);
    pthread_create(&interrupt_thread, NULL, start_kernel_as_server, interrupt_args);
    
    //Ejecuto los hilos
    pthread_join(dispatch_thread, NULL);
    pthread_join(interrupt_thread, NULL);

    //Conectamos el kernel a la memoria
    
    // Esperamos el enter y comenzamos con la planificacion
    
    //return EXIT_SUCCESS;
    free(dispatch_args);
    free(interrupt_args);
    
}
