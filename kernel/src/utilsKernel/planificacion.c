#include <utilsKernel/planificacion.h>

t_log * logger1;

//Semaforos 
sem_t large_term_semaphore;

//Colas que vamos a usar

t_list *new_queue;
t_queue *ready_queue;
t_queue *exec_queue;
t_queue *block_queue;
t_queue *susp_block_queue;
t_queue *susp_ready_queue;
t_queue *exit_queue;

//Inciamos las colas
void start_queues(){
    new_queue = list_create();
    ready_queue = queue_create();
    exec_queue = queue_create();
    block_queue = queue_create();
    susp_block_queue = queue_create();
    susp_ready_queue = queue_create();
    exit_queue = queue_create();
}

//Destruimos las colas
void destroy_queues(){
    list_destroy_and_destroy_elements(new_queue, free);
    queue_destroy_and_destroy_elements(ready_queue, free);
    queue_destroy_and_destroy_elements(exec_queue, free);
    queue_destroy_and_destroy_elements(block_queue, free);
    queue_destroy_and_destroy_elements(susp_block_queue, free);
    queue_destroy_and_destroy_elements(susp_ready_queue, free);
    queue_destroy_and_destroy_elements(exit_queue, free);
}

//inicializamos los semaforos
void start_semaphores(){

   sem_init (&large_term_semaphore,0,0);

}

//Destruimos los semaforos
void destroy_semaphores(){

    sem_destroy(&large_term_semaphore);

}

//Creacion de un proceso
void create_process(char *pseudocode_file, int process_size, int num_pid){

    // 1.Crear PCB
    log_info(logger1, "(%d) Se crea el proceso - Estado: NEW", num_pid);
    t_PCB *PCBNuevo = createPCB();
    
    // 2.Verificar si existe el archivo de pseucodigo para ese PCB -> llamar a la memoria
    
    //Llama a memoria y le pregunta si tiene el archivo de pseudocodigo, le pasa el PID y si existe se lo asocia a ese PID
    
    // 3.PSB new
    // 4. crear pcb 
    //Despues uso un hilo para el plani a largo plazo, el cual monitorea la cola de NEW para la llegada de un proceso y verificar si se puede ingresar
    //en el corto plazo. 
}


//Espera del ENTER
void wait_enter(){

    char line[100];

    while (1) {
        printf("Presione ENTER para continuar...\n");

        if (fgets(line, sizeof(line), stdin)) {
            // Si la línea es solo un salto de línea
            if (strcmp(line, "\n") == 0) {
                printf("¡Se presionó ENTER!\n");
                sem_post(&large_term_semaphore);
            } else {
                printf("No se presionó ENTER. Inténtelo nuevamente.\n");
            }
        }
    }
}
     


//Esperamos el enter y comenzamos con la planificacion
void wait_large_term_init(sem_t *large_term_semaphore) {
   
    pthread_t large_term_wait_thread;
    pthread_create(&large_term_wait_thread, NULL, wait_enter, NULL); 
    pthread_detach(large_term_wait_thread);
    sem_wait(large_term_semaphore); 
    //sem_wait(&large_term_semaphore); 
    while(1) {
      
    printf("Llegamos");

    } 
}

