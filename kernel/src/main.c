#include <utils/semaforos.h>
#include <utilsKernel/planificacion.h>
#include "functionsKernel.h"
#include "global.h"
#include "io.h"

int dispatch_socket;
int interrupt_socket;

pthread_t long_term_thread;
pthread_t short_term_thread;
pthread_t dispatch_thread;
pthread_t interrupt_thread;
pthread_t syscall_receiver_thread;
pthread_t listen_io_thread;
pthread_t memory_thread;

void cleanup_kernel() {
    
    pthread_exit(long_term_thread);
    pthread_exit(short_term_thread);
    pthread_exit(dispatch_thread);
    pthread_exit(interrupt_thread);
    pthread_exit(listen_io_thread);
    pthread_exit(syscall_receiver_thread);
    pthread_exit(memory_thread);

    destroy_queues();
    destroy_semaphores();
    log_destroy(loggerKernel);
}


int main(int argc, char *argv[]) {

    if (argc < 3) {
        log_error(loggerKernel, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------LECTURA DE CONFIGS,CREACION DE LOGGERS Y COLAS-----------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

    t_config * configKernel = config_create("kernel.config");
    read_configs_kernel(configKernel);

    loggerKernel = log_create("kernel.log","kernel",1,LOG_LEVEL_INFO);

    char * pseudocode_file = argv[1];
    int process_size = atoi(argv[2]);

    start_queues();
    start_semaphores();
    start_lists();
    
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-------------------------------CONEXIONES---------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

    t_memory_args *memory_args = malloc(sizeof(t_memory_args));
    memory_args->ip = ip_memoria;
    memory_args->port = puerto_memoria; 
    
    //Creamos el hilo para conectarnos a la memoria
    // int err_memory = pthread_create(&memory_thread, NULL, connect_kernel_memory, memory_args);
    // pthread_detach(memory_thread);

    // if (err_memory != 0) {
    //    log_error(loggerKernel, "Error al crear el hilo de conexion con memoria");
    // }

    connect_kernel_memory(memory_args);

    //Asocio los respectivos argumentos al dispatch
    server_args_t *dispatch_args = malloc(sizeof(server_args_t));
    dispatch_args->port = puerto_escucha_dispatch;
    dispatch_args->type = "DISPATCH";

    //Asocio los respectivos argumentos al interrupt
    server_args_t *interrupt_args = malloc(sizeof(server_args_t));
    interrupt_args->port = puerto_escucha_interrupt;
    interrupt_args->type = "INTERRUPT";
    
    //Creamos los hilos para levantar a la vez el dispatch y el interrupt
    int err_dispatch = pthread_create(&dispatch_thread, NULL, start_dispatch_server, dispatch_args);
    int err_interrupt = pthread_create(&interrupt_thread, NULL, start_interrupt_server, interrupt_args);
    pthread_detach(dispatch_thread);
    pthread_detach(interrupt_thread);

    if (err_dispatch != 0) {
       log_error(loggerKernel, "Error al crear el hilo de Dispatch");
    }

    if (err_interrupt != 0) {
       log_error(loggerKernel, "Error al crear el hilo de Interrupt");
    }

    //Creamos el hilo de IOs
    // int err_io = pthread_create(&listen_io_thread, NULL, init_listen_io, puerto_escucha_io);
    // pthread_detach(listen_io_thread);

    // if (err_io != 0) {
    //    log_error(loggerKernel, "Error al crear el hilo de IOs");
    // }

    //Creamos los hilos para las syscalls
    //int err_syscall = pthread_create(&syscall_receiver_thread, NULL, syscall_handler, dispatch_socket);
    //pthread_detach(syscall_receiver_thread);

    //if (err_syscall != 0) {
    // log_error(loggerKernel, "Error al crear el hilo de Syscalls");
    //}
    
    t_long_term_args* args = malloc(sizeof(t_long_term_args));
    args->size = process_size;
    args->pseudocode_file = strdup(pseudocode_file);

    //Creamos el hilo de largo plazo
    int err_long = pthread_create(&long_term_thread, NULL, long_term_planning, args);
    pthread_detach(long_term_thread);

    if(err_long != 0){
        log_error(loggerKernel, "Error al crear el hilo de largo plazo");
    }

    //Creamos el hilo de corto plazo
    // int err_short = pthread_create(&short_term_thread, NULL, short_term_planning, NULL);
    // pthread_detach(short_term_thread);

    // if(err_short != 0){
    //     log_error(loggerKernel, "Error al crear el hilo de corto plazo");
    // }


    free(dispatch_args);
    free(interrupt_args);
    free(memory_args);

    int err_short = pthread_create(&short_term_thread, NULL, short_term_planning, NULL);
    pthread_join(short_term_thread, NULL);

    if(err_short != 0){
        log_error(loggerKernel, "Error al crear el hilo de corto plazo");
    }

    
    // cleanup_kernel(); 
    
}


