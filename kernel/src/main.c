#include <utils/semaforos.h>
#include <utilsKernel/planificacion.h>
#include "functionsKernel.h"
#include "global.h"

int dispatch_socket;
int interrupt_socket;

pthread_t long_term_thread;
pthread_t short_term_thread;
pthread_t dispatch_thread;
pthread_t interrupt_thread;
pthread_t hilo_listen_io;

int main(int argc, char *argv[]) {

    if (argc < 3) {
        log_error(logger1, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    t_config * configKernel = config_create("kernel.config");
    read_configs_kernel(configKernel);
    
    dispatch_socket = start_kernel_as_server(puerto_escucha_dispatch, "DISPATCH");
    interrupt_socket = start_kernel_as_server(puerto_escucha_interrupt, "INTERRUPT");

    /*//Asocio los respectivos argumentos al dispatch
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
*/
    char * pseudocode_file = argv[1];
    int process_size = atoi(argv[2]);

    start_queues();
    start_semaphores();
 
    t_long_term_args* args = malloc(sizeof(t_long_term_args));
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


    //Creamos el hilo de IOs
    //int err_io = pthread_create(&hilo_listen_io, NULL, init_listen_io, NULL);
    //pthread_detach(hilo_listen_io);

    //if (err_io != 0) {
    //    log_error(logger1, "Error al crear el hilo de IOs");
    //}

    pthread_exit(long_term_thread);
    pthread_exit(short_term_thread);
    pthread_exit(dispatch_thread);
    pthread_exit(interrupt_thread);

    // free(dispatch_args);
    // free(interrupt_args);
    cleanup_kernel(); 
    
}
