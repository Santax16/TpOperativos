#include "planificacion.h"
#include "global.h"
#include <utils/semaforos.h>

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//----------------INICIO DE SEMAFOROS, VARIABLES, COLAS Y LISTAS------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

int global_pid = 1;
t_PCB *pcb_global = NULL;

t_list * io_devices; 

//Semaforos 
sem_t large_term_semaphore;
sem_t sem_memory_ready;
sem_t connection_semaphore;
pthread_mutex_t mutex_new_queue;
pthread_mutex_t mutex_ready_queue;
pthread_mutex_t mutex_exec_queue;
pthread_mutex_t mutex_pcb_exec;
pthread_mutex_t mutex_exit_queue;
pthread_mutex_t mutex_susp_ready_queue;
pthread_mutex_t mutex_susp_block_queue;
pthread_mutex_t mutex_block_queue;
pthread_mutex_t io_blocked_mutex;

sem_t sem_new_queue;
sem_t sem_ready_queue;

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
t_list *blocked_io_devices;
t_queue *ready_queue;
t_queue *exec_queue;
t_queue *block_queue;
t_queue *susp_block_queue;
t_queue *susp_ready_queue;
t_queue *exit_queue;

t_log *loggerKernel;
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
   pthread_mutex_init(&mutex_exit_queue,NULL);
   pthread_mutex_init(&mutex_susp_ready_queue,NULL);
   pthread_mutex_init(&mutex_susp_block_queue,NULL);
   pthread_mutex_init(&mutex_block_queue, NULL);
   pthread_mutex_init(&mutex_io,NULL);
   pthread_mutex_init(&io_blocked_mutex,NULL);

   sem_init(&sem_new_queue, 0, 0);
   sem_init(&sem_ready_queue, 0, 0);
}

//Destruimos los semaforos
void destroy_semaphores(){

    sem_destroy(&large_term_semaphore);
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-------------------------CREACIONES DE PROCESOS---------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//Creamos el PCB
t_PCB *createPCB (int pid){

    t_config * config = config_create("kernel.config");
    read_configs_kernel(config);

    t_PCB *newPCB = malloc(sizeof(t_PCB));
    newPCB->PID = pid;
    newPCB->PC = 0;
    newPCB->status = STOP;
    newPCB->instructions = NULL;
    newPCB->pseudocode_file = NULL;
    
    // Inicializar las metricas de estado y tiempos
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        newPCB->ME[i] = 0;
        newPCB->MT[i] = 0;
    }

    newPCB->ME[STOP]++;
    newPCB->chronometer = temporal_create();
    
    newPCB->burst_estimate = estimacion_inicial;
    newPCB->previous_actual_burst = NULL;

    return newPCB;
}

//Creacion de un proceso
void* create_process(int process_size, int num_pid, char *pseudocode_file){

    log_info(loggerKernel, "## (%d) Se crea el proceso - Estado: NEW", num_pid);
    
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->instructions = NULL;
    newPCB->size = process_size;
    newPCB->pseudocode_file = strdup(pseudocode_file);
    change_status(newPCB, NEW);
    pthread_mutex_lock(&mutex_new_queue);
    list_add(new_queue, newPCB);
    pthread_mutex_unlock(&mutex_new_queue);
    sem_post(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
    global_pid++;
    return newPCB;
}

void* create_init_process(int process_size, int num_pid, char *pseudocode_file){
    
    log_info(loggerKernel, "## (%d) Se crea el proceso inicial - Estado: STOP", num_pid);
    
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->instructions = NULL;
    newPCB->size = process_size;
    newPCB->pseudocode_file = strdup(pseudocode_file);
    newPCB->status = STOP;
    wait_large_term_init(&large_term_semaphore);
    change_status(newPCB, NEW);
    pthread_mutex_lock(&mutex_new_queue);
    list_add(new_queue, newPCB);
    pthread_mutex_unlock(&mutex_new_queue);
    sem_post(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
    global_pid++;
    return newPCB;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------------------PLANIFICACION--------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//Espera del ENTER
void wait_enter(){

    char line[100];

    while (1) {
        log_info(loggerKernel,"Presione ENTER para continuar...\n");
        if (fgets(line, sizeof(line), stdin)) {
           
            if (strcmp(line, "\n") == 0) {
                log_info(loggerKernel,"¡Se presionó ENTER!\n");
                sem_post(&large_term_semaphore);
                return;
            } else {
                log_error(loggerKernel,"No se presionó ENTER. Inténtelo nuevamente.\n");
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

    if(global_pid == 1){
            
        t_long_term_args *args = (t_long_term_args *) arg;

        t_PCB *pcb = create_init_process(args->size, global_pid, args->pseudocode_file);

        // t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);

        // handshakeResultProcess(ip_memoria, puerto_memoria, package ,memory_socket);

        // char response[5];
        // recv(memory_socket, &response, sizeof(response), 0);
        
        // if (strcmp(response, "OK") == 0) {

        //     log_info(loggerKernel, "Proceso %d enviado a memoria y encolado en NEW", pcb->PID);

        //     if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
        //         ltp_new_ready_FIFO();

        //     else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
        //         ltp_new_ready_PMCP();

        // } else {
        //     log_info(loggerKernel, "Proceso %d no pudo ser alojado en memoria", pcb->PID);
        // }

        if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
                ltp_new_ready_FIFO();

        else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
                ltp_new_ready_PMCP();


        free(args->pseudocode_file);
        free(args);
        
    }
    
    while(1){
        sem_wait(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW

        pthread_mutex_lock(&mutex_new_queue);
        if(list_size(new_queue) == 0){
            pthread_mutex_unlock(&mutex_new_queue);
            log_info(loggerKernel, "No hay procesos en la cola de NEW");
            continue;
        }
        pthread_mutex_unlock(&mutex_new_queue);
    //     t_PCB *pcb = list_get(new_queue, 0);
    //     pthread_mutex_unlock(&mutex_new_queue);

    //     t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);

    //     handshakeResultProcess(ip_memoria, puerto_memoria, package ,memory_socket);

    //     char response[5];
    //     recv(memory_socket, &response, sizeof(response), 0);
        
    //     if (strcmp(response, "OK") == 0) {

    //         log_info(loggerKernel, "Proceso %d enviado a memoria y encolado en NEW", pcb->PID);

    //         if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
    //             ltp_new_ready_FIFO();

    //         else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
    //             ltp_new_ready_PMCP();

    //     } else {
    //         log_info(loggerKernel, "Proceso %d no pudo ser alojado en memoria", pcb->PID);
    //     }

    //     free(pcb->pseudocode_file);
    //     free(pcb);
    // }

    if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
                ltp_new_ready_FIFO();

    else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
                ltp_new_ready_PMCP();

    return NULL;
    }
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

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------ALGORITMOS DE PLANIFICACION DE LARGO PLAZO---------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//ALGORITMOS DE LA COLA DE NEW ---> READY
void* ltp_new_ready_FIFO(){

    while(1) {

        // sem_wait(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW

        // pthread_mutex_lock(&mutex_new_queue);
        // if(list_size(new_queue) == 0){
        //     pthread_mutex_unlock(&mutex_new_queue);
        //     // sleep(1); //Reemplazar por semaforos
        //     log_info(loggerKernel, "No hay procesos en la cola de NEW");
        //     continue;
        // }
        
        t_PCB *pcb = list_remove(new_queue, 0);
        pthread_mutex_unlock(&mutex_new_queue);

        t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);
        handshakeResultProcess(ip_memoria, puerto_memoria, package, memory_socket);

        char response[5];
        recv(memory_socket, &response, sizeof(response), 0);

        if (strcmp(response, "OK") == 0) {
            
            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_queue);
            queue_push(ready_queue, pcb);
            pthread_mutex_unlock(&mutex_ready_queue);

            sem_post(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

            log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);
        }

        else{
            pthread_mutex_lock(&mutex_new_queue);
            list_add(new_queue, pcb);
            pthread_mutex_unlock(&mutex_new_queue);
            // sem_post(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
            log_info(loggerKernel, "Proceso %d no pudo ser alojado en memoria", pcb->PID);
        }
    }
    return NULL;
}

void* ltp_new_ready_PMCP(){

    while(1){

        // sem_wait(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW

        // pthread_mutex_lock(&mutex_new_queue);
        // if(list_size(new_queue) == 0){
        //     pthread_mutex_unlock(&mutex_new_queue);
        //     // sleep(1); //Reemplazar por semaforos
        //     log_info(loggerKernel, "No hay procesos en la cola de NEW");
        //     continue;
        // }
        
        list_sort(new_queue, compare_process_size);

        t_PCB *pcb = list_remove(new_queue, 0);
        pthread_mutex_unlock(&mutex_new_queue);

        t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);
        handshakeResultProcess(ip_memoria, puerto_memoria, package, memory_socket);

        char response[5];
        recv(memory_socket, &response, sizeof(response), 0);

        if (strcmp(response, "OK") == 0) {
            
            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_queue);
            queue_push(ready_queue, pcb);
            pthread_mutex_unlock(&mutex_ready_queue);

            sem_post(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

            log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);
        }

        else{
            pthread_mutex_lock(&mutex_new_queue);
            list_add(new_queue, pcb);
            pthread_mutex_unlock(&mutex_new_queue);
            // sem_post(&sem_new_queue); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
            log_info(loggerKernel, "Proceso %d no pudo ser alojado en memoria", pcb->PID);
        }
    }
    return NULL;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------ALGORITMOS DE PLANIFICACION DE CORTO PLAZO---------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//ALGORITMOS DE LA COLA DE READY ---> EXEC
void *stp_ready_exec_FIFO(){

    while(1) {

        sem_wait(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

        pthread_mutex_lock(&mutex_ready_queue);
        if(queue_is_empty(ready_queue)){
            pthread_mutex_unlock(&mutex_ready_queue);
            // sleep(1); //Reemplazar por semaforos
            log_info(loggerKernel, "No hay procesos en la cola de READY");
            continue;
        }
        t_PCB *pcb = queue_pop(ready_queue);
        pthread_mutex_unlock(&mutex_ready_queue);

        change_status(pcb, EXEC);

        pthread_mutex_lock(&mutex_exec_queue);
        queue_push(exec_queue, pcb);
        pthread_mutex_unlock(&mutex_exec_queue);

        pthread_mutex_lock(&mutex_pcb_exec);
        pcb_global = pcb;
        pthread_mutex_unlock(&mutex_pcb_exec);

        log_info(loggerKernel, "## (%d) Pasa del estado READY al estado EXEC", pcb->PID);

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

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//----------------------FUNCIONES PARA LAS SYSCALLS------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void *syscall_handler(int socket){
    t_PCB *pcb;
    while (1) {
        
        t_package *package = receive_package(dispatch_socket);
        //Termina de ejecutar y le hace un signal a CPU para que mande otro paquete
        
        if (package == NULL) {
            log_error(loggerKernel, "Error al recibir paquete de CPU");
            continue;
        }

        switch (package->op_code) {
            case SYSCALL_IO:
                t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *bufferIO = deserialize_buffer_IO_NAME_TIME_MS_SYSCALL_IO(package->buffer);
                manage_syscall_io(bufferIO);
                break;
            case SYSCALL_INIT_PROC:
                t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *bufferINITPROC = deserialize_buffer_SIZE_PATH_to_KERNEL_INIT_PROC(package->buffer);
                manage_syscall_init_proc(bufferINITPROC);
                break;
            case SYSCALL_EXIT:
                manage_syscall_exit();
                break;
            case SYSCALL_DUMP_MEMORY:
                t_buffer_PID_to_MEMORY_DUMP_MEMORY *bufferDUMPMEMORY = deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(package->buffer);
                manage_syscall_dump_memory(bufferDUMPMEMORY);
                break;
            default:
                log_error(loggerKernel, "Operación desconocida recibida de CPU: %d", package->op_code);
                break;
        }
        
        free(package->buffer);
        free(package);
    }
    return NULL;
}

//SYSCALL_EXIT
void manage_syscall_exit(){

    pthread_mutex_lock(&mutex_pcb_exec);

     if(pcb_global == NULL){
     pthread_mutex_unlock(&mutex_pcb_exec);
     log_error(loggerKernel, "Error: Syscall EXIT recibida pero no hay procesos en ejecucion");
     return;
    }

    pthread_mutex_lock(&mutex_exec_queue);
    pcb_global = queue_pop(exec_queue);
    pthread_mutex_unlock(&mutex_exec_queue);

    pthread_mutex_lock(&mutex_exit_queue);
    queue_push(exit_queue, pcb_global);
    pthread_mutex_unlock(&mutex_exit_queue);

    change_status(pcb_global, EXIT);

    log_info(loggerKernel, "## (%d) Pasa del estado EXEC al estado EXIT", pcb_global->PID);

    t_PCB* finalized_pcb = pcb_global;
    pcb_global = NULL;
    pthread_mutex_unlock(&mutex_pcb_exec);
    
    t_package *package = create_package(PACKAGE, FINALIZE_PROCESS);

    t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
    buffer->PID = finalized_pcb->PID;

    int size_buffer;
    package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package, memory_socket);

    char response[5];
    recv(memory_socket, &response, sizeof(response), 0);

    if (strcmp(response, "OK") == 0) {
        log_info(loggerKernel, "## (%d) Finalización confirmada por Memoria", finalized_pcb->PID);
    } 
    else {
        log_error(loggerKernel, "## (%d) Error al finalizar proceso en Memoria", finalized_pcb->PID);
    }

    log_metrics(finalized_pcb);
    free(finalized_pcb);

    pthread_mutex_lock(&mutex_susp_ready_queue);
    if(!queue_is_empty(susp_ready_queue)){

        while(!queue_is_empty(susp_ready_queue)){
            
            t_PCB *pcb = queue_pop(susp_ready_queue);
            pthread_mutex_unlock(&mutex_susp_ready_queue);

            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_queue);
            queue_push(ready_queue, pcb);
            pthread_mutex_unlock(&mutex_ready_queue);

            sem_post(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

            log_info(loggerKernel, "## (%d) Pasa del estado SUSP_READY al estado READY", pcb->PID);
        }
    }

    else{

        pthread_mutex_lock(&mutex_new_queue);
        if(!list_is_empty(new_queue)){

            while(!list_is_empty(new_queue)){

                t_PCB *pcb = list_remove(new_queue, 0);
                pthread_mutex_lock(&mutex_new_queue);
                
                change_status(pcb, READY);

                pthread_mutex_lock(&mutex_ready_queue);
                queue_push(ready_queue, pcb);
                pthread_mutex_unlock(&mutex_ready_queue);

                sem_post(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

                log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);
            }
    }
    }
    
    return NULL;
}

//SYSCALL_INIT_PROC -- FUNCION TERMINADA
void manage_syscall_init_proc(t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *buffer){
     
    if(buffer == NULL){
        log_error(loggerKernel, "Buffer recibido en INIT_PROC es NULL");
        return;
    }

    int process_size = buffer->size;
    char *pseudocode_file = buffer->path_file;

    log_info(loggerKernel, "SYSCALL_INIT_PROC recibido con size: %d y path: %s", process_size, pseudocode_file);

    create_process(process_size, global_pid, pseudocode_file);

    //Aca no hace falta el semaforo porque el create process ya lo hace

    return NULL;
}

//SYSCALL_IO
void manage_syscall_io(t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *buffer){

    t_io_devices * searched_io = NULL;

    for (int i = 0; i < list_size(devices_list); i++){

       t_io_devices *device = list_get(devices_list,i);
       
       if(strcmp(device->io_name, buffer->io_name) == 0){  //Fran, fijate despues lo del casteo que no entiendo muy bien como hacerlo
        searched_io = device;
        return;
       }
    }

    if (searched_io == NULL) {

     log_error (loggerKernel, "No se pudo encontrar el dispositivo %d", buffer->io_name); //En esta funcion, si no encuentra el dispositivo, hace EXIT del PCB
     change_status(pcb_global, EXIT); //Fijate si esta bien, porque en esto sos crack vos ajaja
     pthread_mutex_lock(&mutex_exit_queue);
     queue_push(exit_queue, pcb_global);
     pthread_mutex_unlock(&mutex_exit_queue);
     //funcion para matar el proceso
     return;
    }
    else{
     change_status(pcb_global, BLOCKED);
     t_io_blocked * blocked_io = malloc(sizeof(t_io_blocked));
     blocked_io->time = buffer->time_ms;
     blocked_io->pid = pcb_global->PID;

     pthread_mutex_lock(&io_blocked_mutex);
     queue_push(searched_io->blocked_process, blocked_io);
     pthread_mutex_unlock(&io_blocked_mutex);

     if(searched_io->free == true && list_size (searched_io->blocked_process) > 0)
     {
        t_io_blocked * to_send = queue_pop(searched_io->blocked_process); 
        searched_io->free = false;

        send(io_socket, &to_send->time, sizeof(uint32_t), 0); //Esto habria que mandarlo como un paquete
        send(io_socket, &to_send->pid, sizeof(uint32_t), 0);

        free(to_send);

     }

     return;
    }

    return NULL;
}

//SYSCALL_DUMP_MEMORY
void manage_syscall_dump_memory(t_buffer_PID_to_MEMORY_DUMP_MEMORY *bufferFromCPU){
    
    int pid = bufferFromCPU->PID;
    t_package *package = create_package(PACKAGE, DUMP_MEMORY);

    t_buffer_PID_to_MEMORY_DUMP_MEMORY *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_DUMP_MEMORY));
    buffer->PID = pid;

    int size_buffer;
    package->buffer = serialize_buffer_PID_to_MEMORY_DUMP_MEMORY(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package, memory_socket);

    pthread_mutex_lock(&mutex_exec_queue);
    t_PCB *pcb = queue_pop(exec_queue);
    pthread_mutex_unlock(&mutex_exec_queue);

    pthread_mutex_lock(&mutex_pcb_exec);
    pcb_global = NULL;
    pthread_mutex_unlock(&mutex_pcb_exec);

    change_status(pcb, BLOCKED);

    pthread_mutex_lock(&mutex_block_queue);
    queue_push(block_queue, pcb);
    pthread_mutex_unlock(&mutex_block_queue);

    char response[5];
    recv(memory_socket, &response, sizeof(response), 0);

    if (strcmp(response, "OK") == 0) {

        pthread_mutex_lock(&mutex_block_queue);
        t_PCB *pcb = queue_pop(block_queue);
        pthread_mutex_unlock(&mutex_block_queue);

        change_status(pcb, READY);

        pthread_mutex_lock(&mutex_ready_queue);
        queue_push(ready_queue, pcb);
        pthread_mutex_unlock(&mutex_ready_queue);

        sem_post(&sem_ready_queue); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY
        
        log_info(loggerKernel, "## (%d) DUMP_MEMORY exitoso, vuelve a READY", pcb->PID);
    } 

    // else {

    //     pthread_mutex_lock(&mutex_block_queue);
    //     t_PCB *pcb = queue_pop(block_queue);
    //     pthread_mutex_unlock(&mutex_block_queue);

    //     change_status(pcb, EXIT);

    //     pthread_mutex_lock(&mutex_exit_queue);
    //     queue_push(exit_queue, pcb);
    //     pthread_mutex_unlock(&mutex_exit_queue);

    //     log_error(loggerKernel, "## (%d) DUMP_MEMORY falló, proceso a EXIT", pcb->PID);

    //     t_package *package = create_package(PACKAGE, FINALIZE_PROCESS);
    //     t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
    //     buffer->PID = pcb->PID;

    //     int size_buffer;
    //     package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
    //     package->buffer_size = size_buffer;

    //     send_package(package, memory_socket);

    //     char response[5];
    //     recv(memory_socket, &response, sizeof(response), 0);

    //    if (strcmp(response, "OK") == 0)
    //     log_info(loggerKernel, "## (%d) Finalización confirmada por Memoria", pcb->PID);
    
    //     else 
    //         log_error(loggerKernel, "## (%d) Error al finalizar proceso en Memoria", pcb->PID);

    //     log_metrics(pcb);
    //     free(pcb);

    //     pthread_mutex_lock(&mutex_susp_ready_queue);
    //     if(!queue_is_empty(susp_ready_queue)){

    //         while(!queue_is_empty(susp_ready_queue)){
                
    //             t_PCB *pcb = queue_pop(susp_ready_queue);
    //             pthread_mutex_unlock(&mutex_susp_ready_queue);

    //             change_status(pcb, READY);

    //             pthread_mutex_lock(&mutex_ready_queue);
    //             queue_push(ready_queue, pcb);
    //             pthread_mutex_unlock(&mutex_ready_queue);

    //             log_info(loggerKernel, "## (%d) Pasa del estado SUSP_READY al estado READY", pcb->PID);
    //         }
    //     }

    //     else{

    //         pthread_mutex_lock(&mutex_new_queue);
    //         if(!list_is_empty(new_queue)){

    //             while(!list_is_empty(new_queue)){

    //                 t_PCB *pcb = list_remove(new_queue, 0);
    //                 pthread_mutex_lock(&mutex_new_queue);
                    
    //                 change_status(pcb, READY);

    //                 pthread_mutex_lock(&mutex_ready_queue);
    //                 queue_push(ready_queue, pcb);
    //                 pthread_mutex_unlock(&mutex_ready_queue);

    //                 log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);
    //             }
        
    //     }
    // }
    // }

    // free(buffer);
    // free(pcb);
    // free(package);
    return NULL;
}