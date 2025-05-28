#include "planificacion.h"
#include "global.h"
#include <utils/semaforos.h>

int global_pid = 1;
t_PCB *pcb_global = NULL;

//Semaforos 
sem_t large_term_semaphore;
sem_t sem_memory_ready;
sem_t connection_semaphore;
pthread_mutex_t mutex_new_queue;
pthread_mutex_t mutex_ready_queue;
pthread_mutex_t mutex_exec_queue;
pthread_mutex_t mutex_pcb_exec;
pthread_mutex_t mutex_exit_queue;

char *ip_memoria;
char *puerto_memoria;
char *puerto_escucha_dispatch;
char *puerto_escucha_interrupt;
char *puerto_escucha_io;
char *algoritmo_ingreso_a_ready;
char *algoritmo_corto_plazo;
char *alfa;
char *estimacion_inicial;
char *tiempo_suspension;
char *log_level;

t_list *new_queue;
t_queue *ready_queue;
t_queue *exec_queue;
t_queue *block_queue;
t_queue *susp_block_queue;
t_queue *susp_ready_queue;
t_queue *exit_queue;

t_log *logger1;
int memory_socket;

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

   sem_init(&large_term_semaphore,0,0);
   sem_init(&sem_memory_ready,0,0);
   sem_init(&connection_semaphore,0,0);
   pthread_mutex_init(&mutex_new_queue, NULL);
   pthread_mutex_init(&mutex_ready_queue, NULL);
   pthread_mutex_init(&mutex_exec_queue,NULL);
   pthread_mutex_init(&mutex_pcb_exec,NULL);
}

//Destruimos los semaforos
void destroy_semaphores(){

    sem_destroy(&large_term_semaphore);
}

//Creamos el PCB
t_PCB *createPCB (int pid){

    t_PCB *newPCB = malloc(sizeof(t_PCB));
    newPCB->PID = pid;
    newPCB->PC = 0;
    newPCB->status = STOP;
    newPCB->instructions = NULL;
    
    // Inicializar las metricas de estado y tiempos
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        newPCB->ME[i] = 0;
        newPCB->MT[i] = 0;
    }

    newPCB->ME[STOP]++;
    newPCB->chronometer = temporal_create();
    
    return newPCB;
}

//Leemos el archivo de pseudocodigo y lo guardamos en una lista
// t_list* read_instructions(char* pseudocode_file) {
    
//     FILE* f = fopen(pseudocode_file, "r");
//     if (f == NULL) {
//         printf("Error al abrir el archivo de pseudocódigo");
//         return NULL;
//     }
//     t_list* instructions = list_create();
//     char* line = NULL;
//     long length = 0;

//     while (getline(&line, &length, f) != -1) {
//         line[strcspn(line, "\r\n")] = '\0';
//         list_add(instructions, strdup(line));
//     }

//     free(line);
//     fclose(f);
//     return instructions;
// }

//Creacion de un proceso
void* create_process(int process_size, int num_pid){

    logger1 = log_create("kernel.log", "Kernel", 1, LOG_LEVEL_INFO);
    log_info(logger1, "## (%d) Se crea el proceso - Estado: NEW", num_pid);
    
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->instructions = NULL;
    newPCB->size = process_size;
    change_status(newPCB, NEW);
    list_add(new_queue, newPCB);
    global_pid++;
    return newPCB;
}

void* create_init_process(int process_size, int num_pid){
    
    log_info(logger1, "## (%d) Se crea el proceso inicial - Estado: STOP", num_pid);
    
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->instructions = NULL;
    newPCB->size = process_size;
    newPCB->status = STOP;
    wait_large_term_init(&large_term_semaphore);
    change_status(newPCB, NEW);
    pthread_mutex_lock(&mutex_new_queue);
    list_add(new_queue, newPCB);
    pthread_mutex_unlock(&mutex_new_queue);
    global_pid++;
    return newPCB;
}

//Espera del ENTER
void wait_enter(){

    char line[100];

    while (1) {
        log_info(logger1,"Presione ENTER para continuar...\n");
        if (fgets(line, sizeof(line), stdin)) {
            // Si la línea es solo un salto de línea
            if (strcmp(line, "\n") == 0) {
                log_info(logger1,"¡Se presionó ENTER!\n");
                sem_post(&large_term_semaphore);
                return;
            } else {
                log_error(logger1,"No se presionó ENTER. Inténtelo nuevamente.\n");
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
    }

//PLANIFICACION A LARGO PLAZO
void* long_term_planning(void *arg) {

    t_config *config = config_create("kernel.config");
    read_configs_kernel(config);

    memory_socket = connect_kernel_memory(ip_memoria, puerto_memoria);

    if(list_size(new_queue) == 0){

    t_long_term_args *args = (t_long_term_args *) arg;

    t_PCB *pcb = create_init_process(args->size, global_pid);

    t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, args->pseudocode_file);

    handshakeResultProcess(ip_memoria, puerto_memoria, package ,memory_socket);

    char response[5];
    recv(memory_socket, &response, sizeof(response), 0);
    
    if (strcmp(response, "OK") == 0) {

        log_info(logger1, "Proceso %d enviado a memoria y encolado en NEW", pcb->PID);

        if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
            ltp_new_ready_FIFO();

        else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
            ltp_new_ready_PMCP();

    } else {
        log_info(logger1, "Proceso %d no pudo ser alojado en memoria", pcb->PID);
    }
    free(args->pseudocode_file);
    free(args);
}
    close(memory_socket);
    return NULL;
}


//PLANIFICACION A CORTO PLAZO
void *short_term_planning(){
    
    if(strcmp(algoritmo_corto_plazo, "FIFO") == 0) 
        stp_ready_exec_FIFO();

    else if(strcmp(algoritmo_corto_plazo, "SJF") == 0)
        stp_ready_exec_SJF();

    else if(strcmp(algoritmo_corto_plazo, "SRT") == 0) 
        stp_ready_exec_SRT();

    return NULL;
}

//ALGORITMOS DE LA COLA DE NEW ---> READY
void* ltp_new_ready_FIFO(){

    while(1) {

        if(list_size(new_queue) == 0){
            sleep(1);
            continue;
            log_info(logger1, "No hay procesos en la cola de NEW");
            return NULL;
        }
        pthread_mutex_lock(&mutex_new_queue);
        t_PCB *pcb = list_remove(new_queue, 0);
        pthread_mutex_unlock(&mutex_new_queue);

        change_status(pcb, READY);
        
        pthread_mutex_lock(&mutex_ready_queue);
        queue_push(ready_queue, pcb);
        pthread_mutex_unlock(&mutex_ready_queue);
        
        log_info(logger1, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);

    }
    return NULL;
}

void* ltp_new_ready_PMCP(){

    return NULL;
}

//ALGORITMOS DE LA COLA DE READY ---> EXEC
void *stp_ready_exec_FIFO(){

    while(1) {
        if(queue_is_empty(ready_queue)){
            sleep(1);
            continue;
            log_info(logger1, "No hay procesos en la cola de READY");
            return NULL;
        }

        pthread_mutex_unlock(&mutex_ready_queue);
        t_PCB *pcb = queue_pop(ready_queue);
        pthread_mutex_unlock(&mutex_ready_queue);

        change_status(pcb, EXEC);

        pthread_mutex_lock(&mutex_exec_queue);
        queue_push(exec_queue, pcb);
        pthread_mutex_unlock(&mutex_exec_queue);

        pthread_mutex_lock(&mutex_pcb_exec);
        pcb_global = pcb;
        pthread_mutex_unlock(&mutex_pcb_exec);

        log_info(logger1, "## (%d) Pasa del estado READY al estado EXEC", pcb->PID);

        send_CPU_process_dispatch(pcb);
    }
        return NULL;
    }



void* stp_ready_exec_SJF(){
    
    return NULL;
} 

void* stp_ready_exec_SRT(){
    
    return NULL;
}

//Pasar de EXEC a EXIT
// void* stp_exec_exit(){

//     while(1) {
//         if(queue_is_empty(exec_queue)){
//             sleep(1);
//             continue;
//             log_info(logger1, "No hay procesos en la cola de EXEC");
//             return NULL;
//         }

//         pthread_mutex_lock(&mutex_exec_queue);
//         t_PCB *pcb = queue_pop(exec_queue);
//         pthread_mutex_unlock(&mutex_exec_queue);

//         change_status(pcb, EXIT);

//         pthread_mutex_lock(&mutex_exit_queue);
//         queue_push(exit_queue, pcb);
//         pthread_mutex_unlock(&mutex_exit_queue);

//         log_info(logger1, "## (%d) Pasa del estado EXEC al estado EXIT", pcb->PID);
//     }
//     return NULL;
// }

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//--------------------FUNCIONES PARA SOBRE LAS SYSCALLS--------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void manage_syscall_exit(){

    pthread_mutex_lock(&mutex_pcb_exec);

     if(pcb_global == NULL){
     pthread_mutex_unlock(&mutex_pcb_exec);
     log_error(logger1, "Error: Syscall EXIT recibida pero no hay procesos en ejecucion");
     return;
    }

    pthread_mutex_unlock(&mutex_exec_queue);
    pcb_global = queue_pop(exec_queue);
    pthread_mutex_unlock(&mutex_exec_queue);

    pthread_mutex_lock(&mutex_exit_queue);
    queue_push(exit_queue, pcb_global);
    pthread_mutex_unlock(&mutex_exit_queue);

    change_status(pcb_global, EXIT);

    t_PCB* finalized_pcb = pcb_global;
    pcb_global = NULL;
    pthread_mutex_unlock(&mutex_pcb_exec);
    
    //Creo el paquete para avisarle a memoria que finaliza ese proceso
    t_package *package = create_package(PACKAGE, FINALIZE_PROCESS);

    t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
    buffer->PID = finalized_pcb->PID;

    int size_buffer;
    package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    char response[5];
    recv(memory_socket, &response, sizeof(response), 0);

    if (strcmp(response, "OK") == 0) {
        log_info(logger1, "## (%d) Finalización confirmada por Memoria", finalized_pcb->PID);
    } else {
        log_error(logger1, "## (%d) Error al finalizar proceso en Memoria", finalized_pcb->PID);
    }

    log_metrics(finalized_pcb);
    free(finalized_pcb);

    //ACA DSP HABRIA QUE VER LA PARTE DE QUE CUANDO TERMINA UN PROCESO INTENTA PLANIFICAR OTRO NUEVO
    //VERIFICAR LOS PROCESOS DE SUSP.READY Y LOS DE NEW
}