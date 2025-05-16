#include "main.h"

int global_pid = 1;
extern t_log * logger1;

pthread_t long_term_thread;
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
    t_PCB *newProcess = create_process(pseudocode_file, process_size, global_pid);
    
    log_info(logger1, "Creando el proceso %d con el pseudocodigo %s y tamanio %d", global_pid, pseudocode_file, process_size);

    if(wait_large_term_init())
    {
       int err = pthread_create(&long_term_thread , NULL , long_term_planning , NULL);
       pthread_detach(long_term_thread);

       if(err != 0)
        log_error (logger1,"No se puede crear el hilo, intentalo devuelta");

    } 
    else
    {
        printf("No se puede iniciar la planificacion");
        return -1;
    }



         

    }

    //Asocio los respectivos argumentos al dispatch
    server_args_t *dispatch_args = malloc(sizeof(server_args_t));
    dispatch_args->port = puerto_escucha_dispatch;
    dispatch_args->type = "DISPATCH";

    //Asocio los respectivos argumentos al interrupt
    server_args_t *interrupt_args = malloc(sizeof(server_args_t));
    interrupt_args->port = puerto_escucha_interrupt;
    interrupt_args->type = "INTERRUPT";
    

    wait_large_term_init(&large_term_semaphore);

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

