#include "planificacion.h"
#include "global.h"
#include <utils/semaforos.h>

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//----------------INICIO DE SEMAFOROS, VARIABLES, COLAS Y LISTAS------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

int global_pid = 1;

t_list * io_devices; 

//Semaforos 
sem_t large_term_semaphore;
sem_t sem_memory_ready;
sem_t connection_semaphore;
sem_t connections_ready_semaphore;
sem_t large_to_short_p_semaphore;
sem_t sem_new_list;
sem_t sem_susp_ready_list;
sem_t sem_exec_queue;
sem_t sem_block_queue;
sem_t sem_ready_list;
sem_t send_package_dispatch_semaphore;
pthread_mutex_t mutex_new_list;
pthread_mutex_t mutex_ready_list;
pthread_mutex_t mutex_exec_queue;
pthread_mutex_t mutex_pcb_exec;
pthread_mutex_t mutex_exit_queue;
pthread_mutex_t mutex_susp_ready_list;
pthread_mutex_t mutex_susp_block_queue;
pthread_mutex_t mutex_block_queue;
pthread_mutex_t io_blocked_mutex;
pthread_mutex_t send_package_dispatch_mutex;
pthread_mutex_t mutex_cpu_list;
pthread_mutex_t mutex_io;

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

t_list *new_list;
t_list *blocked_io_devices;
t_list *ready_list;
t_queue *exec_queue;
t_queue *block_queue;
t_queue *susp_block_queue;
t_list *susp_ready_list;
t_queue *exit_queue;

t_log *loggerKernel;
t_log *loggerKernelDebug;

//Inciamos las colas
void start_queues(){
    new_list = list_create();
    ready_list = list_create();
    exec_queue = queue_create();
    block_queue = queue_create();
    susp_block_queue = queue_create();
    susp_ready_list = queue_create();
    exit_queue = queue_create();
}

//Destruimos las colas
void destroy_queues(){
    list_destroy_and_destroy_elements(new_list, free);
    list_destroy_and_destroy_elements(ready_list, free);
    queue_destroy_and_destroy_elements(exec_queue, free);
    list_destroy_and_destroy_elements(block_queue, free);
    queue_destroy_and_destroy_elements(susp_block_queue, free);
    queue_destroy_and_destroy_elements(susp_ready_list, free);
    queue_destroy_and_destroy_elements(exit_queue, free);
}

//inicializamos los semaforos
void start_semaphores(){

   sem_init(&large_term_semaphore,0,0);
   sem_init(&sem_memory_ready,0,0);
   sem_init(&connection_semaphore,0,0);
   sem_init(&large_to_short_p_semaphore, 0, 0);
   sem_init(&sem_new_list, 0, 0);
   sem_init(&sem_susp_ready_list, 0, 0);
   sem_init(&sem_ready_list, 0, 0);
   sem_init(&sem_block_queue, 0, 0);
   sem_init(&sem_exec_queue, 0 ,0);
   sem_init(&sem_susp_ready_list, 0,0);
   sem_init(&connections_ready_semaphore, 0, 0);
   sem_init(&syscall_handler_semaphore, 0, 0);
   sem_init(&send_package_dispatch_semaphore,0,0);
   pthread_mutex_init(&mutex_new_list, NULL);
   pthread_mutex_init(&mutex_ready_list, NULL);
   pthread_mutex_init(&mutex_exec_queue,NULL);
   pthread_mutex_init(&mutex_exit_queue,NULL);
   pthread_mutex_init(&mutex_susp_ready_list,NULL);
   pthread_mutex_init(&mutex_susp_block_queue,NULL);
   pthread_mutex_init(&mutex_block_queue, NULL);
   pthread_mutex_init(&mutex_io,NULL);
   pthread_mutex_init(&io_blocked_mutex,NULL);
   pthread_mutex_init(&send_package_dispatch_mutex, NULL);
   pthread_mutex_init(&mutex_cpu_list, NULL);
}

//Destruimos los semaforos
void destroy_semaphores(){

    sem_destroy(&large_term_semaphore);
    sem_destroy(&sem_memory_ready);
    sem_destroy(&connection_semaphore);
    sem_destroy(&large_to_short_p_semaphore);
    sem_destroy(&sem_new_list);
    sem_destroy(&sem_susp_ready_list);
    sem_destroy(&sem_exec_queue);
    sem_destroy(&sem_block_queue);
    sem_destroy(&sem_ready_list);
    sem_destroy(&connections_ready_semaphore);
    sem_destroy(&syscall_handler_semaphore);
    sem_destroy(&send_package_dispatch_semaphore);
    pthread_mutex_destroy(&mutex_new_list);
    pthread_mutex_destroy(&mutex_ready_list);
    pthread_mutex_destroy(&mutex_exec_queue);
    pthread_mutex_destroy(&mutex_pcb_exec);
    pthread_mutex_destroy(&mutex_exit_queue);
    pthread_mutex_destroy(&mutex_susp_ready_list);
    pthread_mutex_destroy(&mutex_susp_block_queue);
    pthread_mutex_destroy(&mutex_block_queue);
    pthread_mutex_destroy(&io_blocked_mutex);
    pthread_mutex_destroy(&send_package_dispatch_mutex);
    pthread_mutex_destroy(&mutex_cpu_list);
    pthread_mutex_destroy(&mutex_io);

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
    newPCB->pseudocode_file = NULL;
    
    // Inicializar las metricas de estado y tiempos
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        newPCB->ME[i] = 0;
        newPCB->MT[i] = 0;
    }

    newPCB->ME[STOP]++;
    newPCB->chronometer = temporal_create();
    
    newPCB->burst_estimate = atoi(estimacion_inicial);
    newPCB->previous_actual_burst = 0;

    //config_destroy(config);

    return newPCB;
}

//Creacion de un proceso
void* create_process(int process_size, int num_pid, char *pseudocode_file){

    log_info(loggerKernel, "## (%d) Se crea el proceso - Estado: NEW\n", num_pid);
    
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->size = process_size;
    newPCB->pseudocode_file = strdup(pseudocode_file);
    change_status(newPCB, NEW);
    pthread_mutex_lock(&mutex_new_list);
    list_add(new_list, newPCB);
    pthread_mutex_unlock(&mutex_new_list);
    global_pid++;
    sem_post(&sem_new_list); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
}

void* create_init_process(int process_size, int num_pid, char *pseudocode_file){
    
    log_debug(loggerKernel, "## (%d) Se crea el proceso inicial - Estado: STOP \n", num_pid);
    printf("-----------------------------------------------------------------------Conexiones Hechas------------------------------------------------------------------------\n\n");
    t_PCB *newPCB = createPCB(num_pid);
    newPCB->size = process_size;
    newPCB->pseudocode_file = strdup(pseudocode_file);
    newPCB->status = STOP;
    wait_large_term_init(&large_term_semaphore);
    change_status(newPCB, NEW);
    pthread_mutex_lock(&mutex_new_list);
    list_add(new_list, newPCB);
    pthread_mutex_unlock(&mutex_new_list);
    sem_post(&sem_new_list); // Semaforo para que el largo plazo sepa que hay procesos en la cola de NEW
    global_pid++;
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
        log_debug(loggerKernelDebug,"Presione ENTER para continuar...\n");
        if (fgets(line, sizeof(line), stdin)) {
           
            if (strcmp(line, "\n") == 0) {
                 log_debug(loggerKernelDebug,"¡Se presionó ENTER!\n");
                 printf("---------------------------------------------------------------Se inicia planificacion a Largo Plazo------------------------------------------------------------\n\n");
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
    pthread_join(large_term_wait_thread, NULL);
    sem_wait(&large_term_semaphore); 
    }

//PLANIFICACION A LARGO PLAZO
void* long_term_planning(void *arg) {

    t_config *config = config_create("kernel.config");
    read_configs_kernel(config);

    while(1){
            
        if(global_pid == 1){
                
            t_long_term_args *args = (t_long_term_args *) arg;

            create_init_process(args->size, global_pid, args->pseudocode_file);

            if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
                    ltp_new_ready_FIFO();

            else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
                    ltp_new_ready_PMCP();

            free(args->pseudocode_file);
            free(args);
        }

        else{
                pthread_mutex_lock(susp_ready_list);
                if(list_size(susp_ready_list) != 0)
                {
                    pthread_mutex_unlock(susp_ready_list);

                    if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
                            mtp_susp_ready_ready_FIFO();

                    else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
                            mtp_susp_ready_ready_PMCP();
                }
                pthread_mutex_unlock(susp_ready_list);

                pthread_mutex_lock(&mutex_new_list);
                if(list_size(new_list) == 0){
                    pthread_mutex_unlock(&mutex_new_list);
                    log_debug(loggerKernelDebug, "No hay procesos en la cola de NEW\n");
                    continue;
                }
                pthread_mutex_unlock(&mutex_new_list);
        
                if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
                            ltp_new_ready_FIFO();

                else if(strcmp(algoritmo_ingreso_a_ready, "PMCP") == 0)
                            ltp_new_ready_PMCP();
            }
        }

    return;
}

//PLANIFICACION A MEDIANO PLAZO
void *mid_term_planning(){
    
    if(strcmp(algoritmo_ingreso_a_ready, "FIFO") == 0) 
        mtp_susp_ready_ready_FIFO();

    else if(strcmp(algoritmo_ingreso_a_ready, "PCMP") == 0)
        mtp_susp_ready_ready_PMCP();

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

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------ALGORITMOS DE PLANIFICACION DE LARGO PLAZO---------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//ALGORITMOS DE LA COLA DE NEW ---> READY
void* ltp_new_ready_FIFO(){

    while(1) {

        sem_wait(&sem_new_list);

        pthread_mutex_lock(&mutex_new_list);
        t_PCB *pcb = list_remove(new_list, 0);
        pthread_mutex_unlock(&mutex_new_list);

        connectTwoModules(ip_memoria, HANDSHAKE_KERNEL, puerto_memoria, "memoria");

        t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);
        send_package(package, memory_socket);

        char response[5];
        recv(memory_socket, &response, sizeof(response), 0);

        if (strcmp(response, "OK") == 0) {
            
            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_list);
            list_add(ready_list, pcb);
            pthread_mutex_unlock(&mutex_ready_list);

            sem_post(&sem_ready_list);

            log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY\n", pcb->PID);
        }

        else{
            pthread_mutex_lock(&mutex_new_list);
            list_add(new_list, pcb);
            pthread_mutex_unlock(&mutex_new_list);
            sem_post(&sem_new_list); 
            log_error(loggerKernel, "Proceso %d no pudo ser alojado en memoria\n", pcb->PID);
            continue;
        }
    }
    return NULL;
}

void* ltp_new_ready_PMCP(){

    while(1){
        
        sem_wait(&sem_new_list);

        pthread_mutex_lock(&mutex_new_list);
        list_sort(new_list, compare_process_size);

        t_PCB *pcb = list_remove(new_list, 0);
        pthread_mutex_unlock(&mutex_new_list);

        connectTwoModules(ip_memoria, HANDSHAKE_KERNEL, puerto_memoria, "memoria");

        t_package *package = init_package_to_send_MEMORY(pcb->PID, pcb->size, pcb->pseudocode_file);
        send_package(package, memory_socket);

        char response[5];
        recv(memory_socket, &response, sizeof(response), 0);

        if (strcmp(response, "OK") == 0) {
            
            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_list);
            list_add(ready_list, pcb);
            pthread_mutex_unlock(&mutex_ready_list);

            sem_post(&sem_susp_ready_list);

            log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY\n", pcb->PID);
        }

        else{
            pthread_mutex_lock(&mutex_new_list);
            list_add(new_list, pcb);
            pthread_mutex_unlock(&mutex_new_list);
            sem_post(&sem_ready_list);
            log_error(loggerKernel, "Proceso %d no pudo ser alojado en memoria\n", pcb->PID);
            continue;
        }
    }
    return NULL;
}
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//---------------ALGORITMOS DE PLANIFICACION DE MEDIANO PLAZO---------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//ALGORITMOS DE LA COLA DE SUSP.READY ---> READY
void* mtp_susp_ready_ready_FIFO(){

    while(1) {
        
        sem_wait(&sem_susp_ready_list); 

        pthread_mutex_lock(&mutex_susp_ready_list);
        
        if(list_size(susp_ready_list) != 0)
        {
            t_PCB *pcb = list_remove(susp_ready_list, 0);
            pthread_mutex_unlock(&mutex_susp_ready_list);

            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_list);
            list_add(ready_list, pcb);
            pthread_mutex_unlock(&mutex_ready_list);

            sem_post(&sem_ready_list);

            log_info(loggerKernel, "## (%d) Pasa del estado SUSP.READY al estado READY \n", pcb->PID);
        }
        
    }

    return NULL;
}

void* mtp_susp_ready_ready_PMCP(){

    while(1){
        
        sem_wait(&sem_susp_ready_list);

        pthread_mutex_lock(&mutex_susp_ready_list);

        if(list_size(susp_ready_list) != 0)
        {
            list_sort(susp_ready_list, compare_process_size);

            t_PCB *pcb = list_remove(susp_ready_list, 0);
            pthread_mutex_unlock(&mutex_susp_ready_list);

            change_status(pcb, READY);

            pthread_mutex_lock(&mutex_ready_list);
            list_add(ready_list, pcb);
            pthread_mutex_unlock(&mutex_ready_list);

            sem_post(&sem_ready_list);

            log_info(loggerKernel, "## (%d) Pasa del estado SUSP.READY al estado READY \n", pcb->PID);
        }
    }

    return;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//-----------------ALGORITMOS DE PLANIFICACION DE CORTO PLAZO---------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

//ALGORITMOS DE LA COLA DE READY ---> EXEC
void *stp_ready_exec_FIFO(){

    while(1) {

        log_debug(loggerKernel, "llega al fifo \n");
        sem_wait(&sem_ready_list);
        log_debug(loggerKernel, "pasa al fifo \n");

        pthread_mutex_lock(&mutex_ready_list);
        if(list_is_empty(ready_list)){
            pthread_mutex_unlock(&mutex_ready_list);
            log_debug(loggerKernel, "No hay procesos en la cola de READY \n");
            continue;
        }

        t_PCB *pcb = list_remove(ready_list, 0);
        pthread_mutex_unlock(&mutex_ready_list);

        t_cpu *free_cpu = search_for_frees_cpu(cpu_list);

        if(free_cpu->isFree = 1){
            
        if(free_cpu == NULL)
            break;

        change_status(pcb, EXEC);

        pthread_mutex_lock(&mutex_exec_queue);
        queue_push(exec_queue, pcb);
        pthread_mutex_unlock(&mutex_exec_queue);

        log_info(loggerKernel, "## (%d) Pasa del estado READY al estado EXEC \n", pcb->PID);

        send_CPU_process_dispatch(pcb, free_cpu);
    }
        return NULL;
    }

void* stp_ready_exec_SJF(){
    
    while(1) {

        sem_wait(&sem_ready_list);

        pthread_mutex_lock(&mutex_ready_list);
        if(list_is_empty(ready_list)){
            pthread_mutex_unlock(&mutex_ready_list);
            log_debug(loggerKernel, "No hay procesos en la cola de READY\n");
            continue;
        }

        list_sort(ready_list, compare_burst_estimate);

        t_PCB *pcb = list_remove(ready_list, 0);
        pthread_mutex_unlock(&mutex_ready_list);
        
        t_cpu *free_cpu = search_for_frees_cpu(cpu_list);

        if(free_cpu == NULL)
            break;

        change_status(pcb, EXEC);

        pthread_mutex_lock(&mutex_exec_queue);
        queue_push(exec_queue, pcb);
        pthread_mutex_unlock(&mutex_exec_queue);

        log_info(loggerKernel, "## (%d) Pasa del estado READY al estado EXEC \n", pcb->PID);

        send_CPU_process_dispatch(pcb, free_cpu);

        
    }
        return NULL;
} 

// void* stp_ready_exec_SRT(){ //FALTA TODA LA LOGICA DEL SRT
    
//     while(1) {
        
//         sem_wait(&sem_ready_list);

//         pthread_mutex_lock(&mutex_ready_list);
//         if(list_size(ready_list) == 0){
//             pthread_mutex_unlock(&mutex_ready_list);
//             log_debug(loggerKernel, "No hay procesos en la cola de READY");
//             continue;
//         }

//         list_sort(ready_list, compare_burst_estimate);
//         t_PCB *pcb = list_get(ready_list, 0);
//         pthread_mutex_unlock(&mutex_ready_list);
        
//         // pthread_mutex_lock(&mutex_cpu_list);
//         for(int i = 0; i < list_size(cpu_list); i++){

//             t_cpu *cpu = list_get(cpu_list, i);
//             // pthread_mutex_unlock(&mutex_cpu_list);

//             if(cpu->isFree == 0){

//               t_PCB* pcb_exec = search_pcb_from_pid(exec_queue, cpu->PID_in_exec);
              
//               if(pcb_exec != NULL){

//                 if(pcb->burst_estimate < pcb_exec->burst_estimate){
//                    log_info(loggerKernel,  "## (%d) - Desalojado por algoritmo SJF/SRT\n", pcb_exec->PID);

//                    pthread_mutex_lock(&mutex_exec_queue);
//                    pcb_exec = queue_find_and_remove_by_pid(exec_queue, pcb_exec->PID);
//                    pthread_mutex_unlock(&mutex_exec_queue);
               
//                    pthread_mutex_lock(&mutex_ready_list);
//                    pcb = list_remove(ready_list, 0);
//                    pthread_mutex_unlock(&mutex_ready_list);

//                    change_status(pcb, EXEC);

//                    pthread_mutex_lock(&mutex_exec_queue);
//                    queue_push(exec_queue, pcb);
//                    pthread_mutex_unlock(&mutex_exec_queue);
                            
//                    send_interrupt(pcb_exec);
//                    send_CPU_process_dispatch(pcb);
//             }
//         }

//             else{
//                 pthread_mutex_lock(&mutex_ready_list);
//                 pcb = list_remove(ready_list, 0);
//                 pthread_mutex_unlock(&mutex_ready_list);

//                 change_status(pcb, EXEC);

//                 pthread_mutex_lock(&mutex_exec_queue);
//                 queue_push(exec_queue, pcb);
//                 pthread_mutex_unlock(&mutex_exec_queue);
//             }

//                 log_info(loggerKernel, "## (%d) Pasa del estado READY al estado EXEC\n", pcb->PID);

//                 send_CPU_process_dispatch(pcb);
//         }
//     }

//     }
 
//         return;
// }

void* stp_ready_exec_SRT() {

    while(1) {

        sem_wait(&sem_ready_list);

        pthread_mutex_lock(&mutex_ready_list);
        if(list_size(ready_list) == 0) {
            pthread_mutex_unlock(&mutex_ready_list);
            log_debug(loggerKernel, "No hay procesos en la cola de READY");
            continue;
        }

        list_sort(ready_list, compare_burst_estimate);
        t_PCB *pcb_candidate = list_get(ready_list, 0);
        pthread_mutex_unlock(&mutex_ready_list);

        t_cpu *free_cpu = search_for_frees_cpu(cpu_list);
        
        if (free_cpu != NULL) {
            
            pthread_mutex_lock(&mutex_ready_list);
            t_PCB *pcb = list_remove(ready_list, 0);
            pthread_mutex_unlock(&mutex_ready_list);

            change_status(pcb, EXEC);

            pthread_mutex_lock(&mutex_exec_queue);
            queue_push(exec_queue, pcb);
            pthread_mutex_unlock(&mutex_exec_queue);

            send_CPU_process_dispatch(pcb, free_cpu);
            
        } 
        
        else {

            for(int i = 0; i < list_size(cpu_list); i++) {

                t_cpu *cpu = list_get(cpu_list, i);
                
                if(cpu->isFree == 0) {

                    t_PCB* pcb_exec = search_pcb_from_pid(exec_queue, cpu->PID_in_exec);
                    
                    if(pcb_exec != NULL) {
                        
                        double remaining_time = calculate_remaining_time(pcb_exec);
                
                        if(pcb_candidate->burst_estimate < remaining_time) {
                           
                            log_info(loggerKernel,  "## (%d) - Desalojado por algoritmo SJF/SRT\n", pcb_exec->PID);

                            pthread_mutex_lock(&mutex_exec_queue);
                            pcb_exec = queue_find_and_remove_by_pid(exec_queue, pcb_exec->PID);
                            pthread_mutex_unlock(&mutex_exec_queue);
                          
                            pthread_mutex_lock(&mutex_ready_list);
                            list_add(ready_list, pcb_exec);
                            pthread_mutex_unlock(&mutex_ready_list);
                            
                            pthread_mutex_lock(&mutex_ready_list);
                            pcb_candidate = list_remove(ready_list, 0);
                            pthread_mutex_unlock(&mutex_ready_list);

                            change_status(pcb_candidate, EXEC);

                            pthread_mutex_lock(&mutex_exec_queue);
                            queue_push(exec_queue, pcb_candidate);
                            pthread_mutex_unlock(&mutex_exec_queue);
                                            
                            send_interrupt(pcb_exec);
                            send_CPU_process_dispatch(pcb_candidate, free_cpu);
                        }
                    }
                }
            }
            
        }
                
        
    }
    
    return;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//----------------------FUNCIONES PARA LAS SYSCALLS------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------



void *syscall_interrupt_handler(int socket) {

    //busque la cpu por el socket
        t_cpu * cpu = search_cpu_with_socket(cpu_list, socket);
        
        if (cpu == NULL) {
            log_error(loggerKernel, "No se encontró la CPU para el SOCKET.");
            return;
        }

        //buscar el pcb segun el pid
        t_PCB *pcb = search_pcb_from_pid(exec_queue, cpu->PID_in_exec);
        
        if (pcb == NULL) {
            log_error(loggerKernel, "No se encontró el PCB para el PID %d", cpu->PID_in_exec);
            return;
        }

    while (1) {

        t_package *package = receive_package_with_interrupt_reason(socket);

        if (package == NULL) {
            log_error(loggerKernel, "Error al recibir paquete de CPU \n");
            continue;
        }
        
        switch (package->op_code) {
            case SYSCALL_IO:
                t_buffer_DEVICE_TIME_kernel *bufferIO = deserialize_buffer_DEVICE_TIME_kernel(package->buffer);
                
                pthread_mutex_lock(&mutex_exec_queue);
                pcb = queue_find_and_remove_by_pid(exec_queue, cpu->PID_in_exec);
                pthread_mutex_unlock(&mutex_exec_queue);

                pcb = update_burst_estimate(pcb);

                pthread_mutex_lock(&mutex_exec_queue);
                queue_push(exec_queue, pcb);
                pthread_mutex_unlock(&mutex_exec_queue);
                
                manage_syscall_io(bufferIO, pcb);
                // free(package->buffer);
                break;
            case SYSCALL_INIT_PROC:
                t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *bufferINITPROC = deserialize_buffer_SIZE_PATH_to_KERNEL_INIT_PROC(package->buffer);
                pthread_mutex_lock(&mutex_exec_queue);
                pcb = queue_find_and_remove_by_pid(exec_queue,cpu->PID_in_exec);
                pthread_mutex_unlock(&mutex_exec_queue);

                pcb = update_burst_estimate(pcb);

                pthread_mutex_lock(&mutex_exec_queue);
                queue_push(exec_queue, pcb);
                pthread_mutex_unlock(&mutex_exec_queue);

                manage_syscall_init_proc(bufferINITPROC, pcb);
                // free(package->buffer);
                break;
            case SYSCALL_EXIT:
                
                pthread_mutex_lock(&mutex_exec_queue);
                pcb = queue_find_and_remove_by_pid(exec_queue,cpu->PID_in_exec);
                pthread_mutex_unlock(&mutex_exec_queue);
            
                pcb = update_burst_estimate(pcb);

                pthread_mutex_lock(&mutex_exec_queue);
                queue_push(exec_queue, pcb);
                pthread_mutex_unlock(&mutex_exec_queue);
                
                manage_syscall_exit(pcb);
                // free(package->buffer);
                break;
            case SYSCALL_DUMP_MEMORY:
                t_buffer_PID_to_MEMORY_DUMP_MEMORY *bufferDUMPMEMORY = deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(package->buffer);
                
                pthread_mutex_lock(&mutex_exec_queue);
                pcb = queue_find_and_remove_by_pid(exec_queue,cpu->PID_in_exec);
                pthread_mutex_unlock(&mutex_exec_queue);

                pcb = update_burst_estimate(pcb);

                pthread_mutex_lock(&mutex_exec_queue);
                queue_push(exec_queue, pcb);
                pthread_mutex_unlock(&mutex_exec_queue);

                manage_syscall_dump_memory(bufferDUMPMEMORY, pcb);
                // free(package->buffer);
                break;
            case UPDATE_BURST_ESTIMATE:
                pthread_mutex_lock(&mutex_exec_queue);
                pcb = queue_find_and_remove_by_pid(exec_queue,cpu->PID_in_exec);
                pthread_mutex_unlock(&mutex_exec_queue);
                
                pcb = update_burst_estimate(pcb);

                pthread_mutex_lock(&mutex_exec_queue);
                queue_push(exec_queue, pcb);
                pthread_mutex_unlock(&mutex_exec_queue);
                break;    
            default:
                log_error(loggerKernel, "Operación desconocida recibida de CPU\n: %d", package->op_code);
                break;
        }
        
        free(package);
    }
    return NULL;
}

//SYSCALL_EXIT
void manage_syscall_exit(t_PCB *pcb_exec){

    log_info(loggerKernel, "## <%d> - Solicitó syscall: <SYSCALL_EXIT>”", pcb_exec->PID);

        if(pcb_exec == NULL){
        log_error(loggerKernel, "Error: Syscall EXIT recibida pero no hay procesos en ejecucion\n");
        return;
    }

    pthread_mutex_lock(&mutex_exec_queue);
    pcb_exec = queue_pop(exec_queue);
    pthread_mutex_unlock(&mutex_exec_queue);

    //update_burst_estimate();
    
    pthread_mutex_lock(&mutex_exit_queue);
    queue_push(exit_queue, pcb_exec);
    pthread_mutex_unlock(&mutex_exit_queue);

    change_status(pcb_exec, EXIT);

    log_info(loggerKernel, "## (%d) Pasa del estado EXEC al estado EXIT\n", pcb_exec->PID);

    t_PCB* finalized_pcb = pcb_exec;
    
    t_cpu *cpu = malloc(sizeof(t_cpu)); 
    cpu = search_cpu_for_pid(cpu_list, finalized_pcb->PID);
    cpu->isFree = 1;
    cpu->PID_in_exec = NULL;
    list_add(cpu_list, cpu);

    t_package *package = create_package(PACKAGE, FINALIZE_PROCESS);

    t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
    buffer->PID = finalized_pcb->PID;

    int size_buffer;
    package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    connectTwoModules(ip_memoria, HANDSHAKE_KERNEL, puerto_memoria, "memoria");

    send_package(package, memory_socket);

    int response;
    recv(memory_socket, &response, sizeof(response), MSG_WAITALL);

    if (response == 1) {
        log_info(loggerKernel, "## (%d) Finalización confirmada por Memoria\n", finalized_pcb->PID);
    } 
    else {
        log_error(loggerKernel, "## (%d) Error al finalizar proceso en Memoria\n", finalized_pcb->PID);
    }

    log_metrics(finalized_pcb);
    free(cpu);
    free(finalized_pcb);

    // sem_post(&sem_ready_list);

    // pthread_mutex_lock(&mutex_susp_ready_list);
    // if(!queue_is_empty(susp_ready_list)){

    //     while(!queue_is_empty(susp_ready_list)){
            
    //         t_PCB *pcb = queue_pop(susp_ready_list);
    //         pthread_mutex_unlock(&mutex_susp_ready_list);

    //         change_status(pcb, READY);

    //         pthread_mutex_lock(&mutex_ready_list);
    //         list_add(ready_list, pcb);
    //         pthread_mutex_unlock(&mutex_ready_list);

    //         sem_post(&sem_susp_ready_list); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY

    //         log_info(loggerKernel, "## (%d) Pasa del estado SUSP_READY al estado READY\n", pcb->PID);
    //     }
    // }

    // else{

    //     pthread_mutex_lock(&mutex_new_list);
    //     if(!list_is_empty(new_list)){

    //         while(!list_is_empty(new_list)){

    //             t_PCB *pcb = list_remove(new_list, 0);
    //             pthread_mutex_lock(&mutex_new_list);
                
    //             change_status(pcb, READY);

    //             pthread_mutex_lock(&mutex_ready_list);
    //             list_add(ready_list, pcb);
    //             pthread_mutex_unlock(&mutex_ready_list);

    //             sem_post(&sem_susp_ready_list); 

    //             log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY\n", pcb->PID);
    //         }
    // }
    // }
    
    return NULL;
}

//SYSCALL_INIT_PROC -- FUNCION TERMINADA
void manage_syscall_init_proc(t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *buffer, t_PCB *pcb_exec){
     
    if(buffer == NULL){
        log_error(loggerKernel, "Buffer recibido en INIT_PROC es NULL\n");
        return;
    }

    int process_size = buffer->size;
    char *pseudocode_file = strdup(buffer->path_file);
    
    log_info(loggerKernel, "## <%d> - Solicitó syscall: <SYSCALL_INIT_PROC>", pcb_exec->PID);

    create_process(process_size, global_pid, pseudocode_file);

    return;
}

//SYSCALL_IO
void manage_syscall_io(t_buffer_DEVICE_TIME_kernel *buffer, t_PCB *pcb_exec){

    char normalized_io_name[23];
    char normalized_buffer_io_name[23];

    log_info(loggerKernel, "## <%d> - Solicitó syscall: <SYSCALL_IO>”", pcb_exec->PID);
    t_io_devices *searched_io = NULL;

    pthread_mutex_lock(&mutex_io);

    for (int i = 0; i < list_size(devices_list); i++){
        
        t_io_devices *device = list_get(devices_list, i);

        normalize_string(normalized_io_name, device->io_name);
        normalize_string(normalized_buffer_io_name, buffer->io_name);
        
        if(strcmp(normalized_io_name, normalized_buffer_io_name) == 0){
            log_debug(loggerKernel, "encontre la IO %s", normalized_io_name);
            searched_io = device;
            break;
       }
    }
    pthread_mutex_unlock(&mutex_io);

    if (searched_io == NULL) {
        log_error (loggerKernel, "No se encontro el dispositivo %s \n", buffer->io_name); 
        //update_burst_estimate();
        change_status(pcb_exec, EXIT);
        pthread_mutex_lock(&mutex_exit_queue);
        queue_push(exit_queue, pcb_exec);
        pthread_mutex_unlock(&mutex_exit_queue);
        free(buffer);
        return;
    }

    else{
        //update_burst_estimate();
        change_status(pcb_exec, BLOCKED);

        pthread_mutex_lock(&mutex_block_queue);
        queue_push(block_queue, pcb_exec);
        pthread_mutex_unlock(&mutex_block_queue);

        t_io_blocked *blocked_io = malloc(sizeof(t_io_blocked));
        blocked_io->time = buffer->time_ms;
        blocked_io->pid = pcb_exec->PID;

        pthread_mutex_lock(&io_blocked_mutex);
        queue_push(searched_io->blocked_process, blocked_io);
        pthread_mutex_unlock(&io_blocked_mutex);

        if (searched_io->free) {

            pthread_mutex_lock(&io_blocked_mutex);
            t_io_blocked *next = queue_pop(searched_io->blocked_process);
            pthread_mutex_unlock(&io_blocked_mutex);

            if(next != NULL){

             searched_io->free = false;

             t_package *package = create_package(PACKAGE, SYSCALL_IO);

             t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *buffer_response = malloc(sizeof(t_buffer_IO_NAME_TIME_MS_SYSCALL_IO));
             buffer_response->PID = pcb_exec->PID;
             buffer_response->time_ms = buffer->time_ms;

             int size_buffer;
             package->buffer = serialize_buffer_IO_NAME_TIME_MS_SYSCALL_IO(buffer_response, &size_buffer);
             package->buffer_size = size_buffer;
            
             send_package(package, searched_io->io_socket);

             free(buffer_response);
             free(next);

            }
        }
    }

    free(buffer);
    return;
}

//SYSCALL_DUMP_MEMORY
void manage_syscall_dump_memory(t_buffer_PID_to_MEMORY_DUMP_MEMORY *bufferFromCPU, t_PCB *pcb_exec){
    
    log_info(loggerKernel, "## <%d> - Solicitó syscall: <SYSCALL_DUMP_MEMORY>", pcb_exec->PID);

    int pid = bufferFromCPU->PID;
    t_package *package = create_package(PACKAGE, DUMP_MEMORY);

    t_buffer_PID_to_MEMORY_DUMP_MEMORY *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_DUMP_MEMORY));
    buffer->PID = pid;

    int size_buffer;
    package->buffer = serialize_buffer_PID_to_MEMORY_DUMP_MEMORY(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    connectTwoModules(ip_memoria, HANDSHAKE_KERNEL, puerto_memoria, "memoria");

    send_package(package, memory_socket);

    pthread_mutex_lock(&mutex_exec_queue);
    t_PCB *pcb = queue_pop(exec_queue);
    pthread_mutex_unlock(&mutex_exec_queue);

    // pthread_mutex_lock(&mutex_pcb_exec);
    // pcb_global = NULL;
    // pthread_mutex_unlock(&mutex_pcb_exec);

    change_status(pcb, BLOCKED);

    pthread_mutex_lock(&mutex_block_queue);
    pcb = queue_pop(block_queue);
    pthread_mutex_unlock(&mutex_block_queue);

    pthread_t timer_blocked_thread;
    pthread_create(&timer_blocked_thread, NULL, suspension_timer, pcb);
    pthread_detach(timer_blocked_thread);

    char response[5];
    recv(memory_socket, &response, sizeof(response), 0);

    if (strcmp(response, "OK") == 0) {

        pthread_mutex_lock(&mutex_block_queue);
        t_PCB *pcb = queue_pop(block_queue);
        pthread_mutex_unlock(&mutex_block_queue);

        change_status(pcb, READY);

        pthread_mutex_lock(&mutex_ready_list);
        list_add(ready_list, pcb);
        pthread_mutex_unlock(&mutex_ready_list);

        sem_post(&sem_susp_ready_list); // Semaforo para que el corto plazo sepa que hay procesos en la cola de READY
        
        log_info(loggerKernel, "## (%d) DUMP_MEMORY exitoso, vuelve a READY\n", pcb->PID);
    } 

    else {

        pthread_mutex_lock(&mutex_block_queue);
        t_PCB *pcb = queue_pop(block_queue);
        pthread_mutex_unlock(&mutex_block_queue);

        change_status(pcb, EXIT);

        pthread_mutex_lock(&mutex_exit_queue);
        queue_push(exit_queue, pcb);
        pthread_mutex_unlock(&mutex_exit_queue);

        log_error(loggerKernel, "## (%d) DUMP_MEMORY falló, proceso a EXIT\n", pcb->PID);

        t_package *package = create_package(PACKAGE, FINALIZE_PROCESS);
        t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
        buffer->PID = pcb->PID;

        int size_buffer;
        package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
        package->buffer_size = size_buffer;

        send_package(package, memory_socket);

        char response[5];
        recv(memory_socket, &response, sizeof(response), 0);

       if (strcmp(response, "OK") == 0)
        log_info(loggerKernel, "## (%d) Finalización confirmada por Memoria\n", pcb->PID);
    
        else 
            log_error(loggerKernel, "## (%d) Error al finalizar proceso en Memoria\n", pcb->PID);

        log_metrics(pcb);
        free(pcb);

        //ACA TENEMOS UN QUILOMBO GORDO XQ TENEMOS QUE VER COMO HACEMOS CON EL PLANIFICADOR DE MEDIANO PLAZO Y SUS ALGORITMOS

    //     pthread_mutex_lock(&mutex_susp_ready_list);
    //     if(!queue_is_empty(susp_ready_list)){

    //         while(!queue_is_empty(susp_ready_list)){
                
    //             t_PCB *pcb = queue_pop(susp_ready_list);
    //             pthread_mutex_unlock(&mutex_susp_ready_list);

    //             change_status(pcb, READY);

    //             pthread_mutex_lock(&mutex_ready_list);
    //             queue_push(ready_list, pcb);
    //             pthread_mutex_unlock(&mutex_ready_list);

    //             sem_post(&sem_susp_ready_list);

    //             log_info(loggerKernel, "## (%d) Pasa del estado SUSP_READY al estado READY", pcb->PID);
    //         }
    //     }

    //     else{

    //         pthread_mutex_lock(&mutex_new_list);
    //         if(!list_is_empty(new_list)){

    //             while(!list_is_empty(new_list)){

    //                 t_PCB *pcb = list_remove(new_list, 0);
    //                 pthread_mutex_lock(&mutex_new_list);
                    
    //                 change_status(pcb, READY);

    //                 pthread_mutex_lock(&mutex_ready_list);
    //                 queue_push(ready_list, pcb);
    //                 pthread_mutex_unlock(&mutex_ready_list);

    //                 sem_post(&sem_susp_ready_list);

    //                 log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY", pcb->PID);
    //             }
        
    //     }
    // }
    // }
    }
    
    free(buffer);
    free(pcb);
    free(package);

    return NULL;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//----------------------FUNCIONES AUXILIARES-------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

//FUNCIONES PARA SUSPENSION DE PROCESOS
void *suspension_timer(t_PCB *pcb){
    sleep(tiempo_suspension);

    pthread_mutex_lock(&mutex_block_queue);
    bool is_in_block_queue = queue_contains(block_queue, pcb);

    if(is_in_block_queue){
        queue_remove(block_queue, pcb); 
        pthread_mutex_unlock(&mutex_block_queue);

        change_status(pcb, SUSP_BLOCK);

        pthread_mutex_lock(&mutex_susp_block_queue);
        queue_push(susp_block_queue, pcb);
        pthread_mutex_unlock(&mutex_susp_block_queue);

        //Avisamos a Memoria que tiene que pasar a SUSP_BLOCK el proceso
        t_package *package = create_package(PACKAGE, SUSPEND_PROCESS);
        t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
        buffer->PID = pcb->PID;

        int size_buffer;
        package->buffer = serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(buffer, &size_buffer);
        package->buffer_size = size_buffer;

        send_package(package, memory_socket);

        pthread_mutex_lock(&mutex_susp_ready_list);
        if(!queue_is_empty(susp_ready_list)){

            while(!queue_is_empty(susp_ready_list)){
                
                t_PCB *pcb = queue_pop(susp_ready_list);
                pthread_mutex_unlock(&mutex_susp_ready_list);

                change_status(pcb, READY);

                pthread_mutex_lock(&mutex_ready_list);
                list_add(ready_list, pcb);
                pthread_mutex_unlock(&mutex_ready_list);

                sem_post(&sem_ready_list);

                log_info(loggerKernel, "## (%d) Pasa del estado SUSP_READY al estado READY\n", pcb->PID);
            }
    }

        else{

            pthread_mutex_lock(&mutex_new_list);
            if(!list_is_empty(new_list)){

                while(!list_is_empty(new_list)){

                    t_PCB *pcb = list_remove(new_list, 0);
                    pthread_mutex_lock(&mutex_new_list);
                    
                    change_status(pcb, READY);

                    pthread_mutex_lock(&mutex_ready_list);
                    list_add(ready_list, pcb);
                    pthread_mutex_unlock(&mutex_ready_list);

                    sem_post(&sem_ready_list);

                    log_info(loggerKernel, "## (%d) Pasa del estado NEW al estado READY\n", pcb->PID);
                }
        }
    }

    }

    else{
        pthread_mutex_unlock(&mutex_block_queue);
    }
    return NULL;
}

void *send_CPU_process_dispatch(t_PCB *pcb, t_cpu *cpu) {

    t_cpu *cpu_to_use = cpu;
    
    // pthread_mutex_lock(&mutex_cpu_list);
    list_remove(cpu_list, cpu_to_use);
    // pthread_mutex_unlock(&mutex_cpu_list);

    cpu_to_use->PID_in_exec = pcb->PID;
    cpu_to_use->isFree = 0;
   
    // pthread_mutex_lock(&mutex_cpu_list);
    list_add(cpu_list, cpu_to_use);
    // pthread_mutex_unlock(&mutex_cpu_list);

    t_package *package = init_package_to_send_CPU(pcb->PID, pcb->PC);
    send_package(package, cpu_to_use->socket_dispatch);
    
    int err_syscall = pthread_create(&syscall_receiver_thread, NULL, syscall_interrupt_handler, cpu_to_use->socket_dispatch);
    pthread_detach(syscall_receiver_thread);

        if (err_syscall != 0) {
         log_error(loggerKernel, "Error al crear el hilo de Syscalls");
        }    
    }


void normalize_string(char* normalized, char* to_normalize) {
    int i;
    for (i = 0; to_normalize[i] != '\0'; i++) {
        normalized[i] = tolower(to_normalize[i]);
    }
    normalized[i] = '\0'; 
}
