#include "functionsKernel.h"
#include "global.h"

t_config *configKernel;

sem_t syscall_handler_semaphore;

//Lectura configs Kernel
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

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//---------------------FUNCIONES KERNEL SERVER ----------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void wait_conections_kernel(int server_socket) {
    
    read_configs_kernel(configKernel);
    int client_socket;
    t_cpu *cpu = malloc(sizeof(t_cpu));
    cpu_list = list_create();

    while(1){
        
    client_socket = accept(server_socket, NULL, NULL);

    uint32_t handshake;
    uint32_t resultOk = 0;
    uint32_t resultError = -1;

    int length;
    recv(client_socket, &handshake, sizeof(uint32_t), MSG_WAITALL);
    recv(client_socket, &length, sizeof(int), MSG_WAITALL);
    char *cpu_name = malloc(length);
    recv(client_socket, cpu_name, length, MSG_WAITALL);

    
    if (handshake == HANDSHAKE_INTERRUPT) {
    
        log_debug(loggerKernel, "%s conectado a INTERRUPT a traves del puerto %s -- FD: %d \n", cpu_name,puerto_escucha_interrupt, client_socket);
        interrupt_socket = client_socket;
        
    } else if (handshake == HANDSHAKE_DISPATCH) {
        log_debug(loggerKernel, "%s conectado a DISPATCH a traves del puerto %s -- FD: %d \n", cpu_name ,puerto_escucha_dispatch, client_socket);
        dispatch_socket = client_socket;

        cpu->socket_interrupt = interrupt_socket;
        cpu->socket_dispatch = dispatch_socket;
        cpu->cpuName = cpu_name;
        cpu->isFree = 1;
        cpu->PID_in_exec = -1;

        // pthread_mutex_lock(&mutex_cpu_list);
        list_add(cpu_list, cpu);
        // pthread_mutex_unlock(&mutex_cpu_list);


        sem_post(&conections_ready_semaphore);
    
    } else if (handshake == HANDSHAKE_IO) {
        log_debug(loggerKernel, "Se conectó un IO!");
        kernel_io_socket = client_socket;
    
    } else {
        log_error(loggerKernel, "Se conectó un cliente desconocido");
    }

    send(client_socket, &resultOk, sizeof(uint32_t), 0);
    sem_post(&syscall_handler_semaphore);
}
}

int start_io_server(void *args)
{
	server_args_t* server_args = (server_args_t*)args;
    char* port = server_args->port;

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_debug(loggerKernelDebug,"Servidor para IO esperando conexiones en puerto %s...\n",  port);
    
    return server_socket;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//---------------------FUNCIONES PARA ENVIAR A CPU-------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

int start_dispatch_server(void *args)
{
	server_args_t* server_args = (server_args_t*)args;
    char* port = server_args->port;
    char* type = server_args->type;

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_debug(loggerKernelDebug,"Servidor para DISPATCH esperando conexiones en puerto %s...\n", port);
    
    return server_socket;
    
}

int start_interrupt_server(void *args)
{
	server_args_t* server_args = (server_args_t*)args;
    char* port = server_args->port;

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_debug(loggerKernelDebug,"Servidor para INTERRUPT esperando conexiones en puerto %s...\n", port);

    return server_socket;
}

t_package* init_package_to_send_CPU(int pid, int pc){
    
    t_package* package = create_package(PACKAGE, EXEC_PROC);
    
    t_buffer_PID_PC_to_CPU * buffer = malloc(sizeof(t_buffer_PID_PC_to_CPU));
    buffer->PID = pid;
    buffer->PC = pc;
    
    int buffer_size;
    package->buffer = serialize_buffer_PID_PC_to_CPU(buffer, &buffer_size);
    package->buffer_size = buffer_size;

    free(buffer);
    return package;
}

t_cpu * search_for_frees_cpu(t_list *cpus){

    // pthread_mutex_lock(&mutex_cpu_list);
    for (int i = 0; i < list_size(cpus); i++) {
        t_cpu* cpu = list_get(cpus, i);
        if (cpu->isFree) {
            return cpu;
        }
    }
    // pthread_mutex_unlock(&mutex_cpu_list);
    return NULL;
}

t_cpu * search_for_pid(t_list *cpus, int PID){

    // pthread_mutex_lock(&mutex_cpu_list);
    for (int i = 0; i < list_size(cpus); i++) {
        t_cpu* cpu = list_get(cpus, i);
        if (cpu->PID_in_exec == PID) {
            return cpu;
        }
    }
    // pthread_mutex_unlock(&mutex_cpu_list);
    return NULL;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------FUNCIONES DE KERNEL CON MEMORIA-----------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------


void connectTwoModules(char *ip, ID module, char *port, char *destiny) {
    log_debug(loggerKernel, "CONNECT & HANDSHAKE EN PUERTO %s \n", port);
    int conection = create_connection(ip, port);

    if (conection < 0) {
        log_error(loggerKernel, "No se pudo conectar a %s!", destiny);
        return -1;
    }

    uint32_t handshake = module;
    uint32_t result;
    send(conection, &handshake, sizeof(uint32_t), 0);
    recv(conection, &result, sizeof(uint32_t), MSG_WAITALL);
    
    if (result == -1) {
        log_error(loggerKernel, "No se pudo conectar a %s! \n", destiny);
        return -1;
        
    } else {
        log_debug(loggerKernel, "Conectado a %s cuya IP es %s a traves del puerto %s -- FD: %d \n", destiny, ip, port, conection);
    }

    memory_socket = conection;
}

t_package* init_package_to_send_MEMORY(int pid, int size, char* path_file){
    t_package* package = create_package(PACKAGE, INIT_PROCESS);
    
    t_buffer_PID_SIZE_to_MEMORY * buffer = malloc(sizeof(t_buffer_PID_SIZE_to_MEMORY));
    buffer->PID = pid;
    buffer->size = size;
    buffer->path_file = strdup(path_file);

    int size_buffer;
    package->buffer = serialize_buffer_PID_SIZE_to_MEMORY(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    free(buffer);
    return package;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//--------------------FUNCIONES PARA METRICAS DEL PCB----------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

//Cambiamos el estado del PCB y actualizamos las metricas
void change_status(t_PCB* pcb, t_status_process status){
    
    if(status == EXEC){
        pcb->chronometer_burst = temporal_create();
    }

    //Terminamos  el cronometro del estado anterior
    int time_in_status = temporal_gettime(pcb->chronometer);
    pcb->MT[pcb->status] += time_in_status;
    
    //Cambiamos el estado
    pcb->status = status;
    pcb->ME[status]++;

    //Reseteamos el cronometro
    temporal_destroy(pcb->chronometer);
    pcb->chronometer = temporal_create();
}

//Logueamos las metricas de estado
void log_metrics(t_PCB* pcb){
    
    char *log_text = string_from_format("## (%d) - Métricas de estado:\n", pcb->PID);
  
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        string_append_with_format(&log_text, "   %s: %d veces, %lu ms\n",
            name_status(i), pcb->ME[i], pcb->MT[i]);
    }

    log_info(loggerKernel, "%s", log_text);
    free(log_text);
}

char *name_status(t_status_process status){
    switch (status) {
        case STOP: return "STOP";
        case NEW: return "NEW";
        case READY: return "READY";
        case BLOCKED: return "BLOCKED";
        case EXEC: return "EXEC";
        case SUSP_READY: return "SUSP_READY";
        case SUSP_BLOCK: return "SUSP_BLOCK";
        case EXIT: return "EXIT";
    }
}

//Funcion para comparar por tamaño los proceso de la cola de NEW
bool compare_process_size(void *p1, void *p2){
    t_PCB *pcb1 = (t_PCB *)p1;
    t_PCB *pcb2 = (t_PCB *)p2;
   
   return pcb1->size <= pcb2->size;
}

//Funcion para comparar estimacion de los procesos
bool compare_burst_estimate(void *burst1, void *burst2){
    t_PCB *pcb1 = (t_PCB *)burst1;
    t_PCB *pcb2 = (t_PCB *)burst2;

   return pcb1->burst_estimate < pcb2->burst_estimate;
}

t_PCB *update_burst_estimate(t_PCB *pcb){
    // burst_estimate (Est(n))
    // previous_actual_burst (R(n))
    double atoi_alfa = atof(alfa);
    double execute_time = (double) temporal_gettime(pcb->chronometer_burst);

    log_debug(loggerKernel, "%d", execute_time);
    pcb->previous_actual_burst = execute_time;
    pcb->burst_estimate = (atoi_alfa * execute_time + (1 - atoi_alfa) * pcb->burst_estimate) - execute_time;

    temporal_destroy(pcb->chronometer_burst);

    log_debug(loggerKernel, "Nueva rafaga: %d:", pcb->burst_estimate);
    
    pcb->chronometer_burst = temporal_create();
    
    return pcb;
}

// int64_t calcularEstimacionRestante(t_proceso* proceso) { // Calcula lo que le quedaría por ejecutar al proceso. NO TIENE EFECTO
//     int64_t tiempoEjecutado = temporal_gettime(proceso->temporizador);
//     return proceso->estimacion - tiempoEjecutado;
// }

// void actualizarEstimacion(t_proceso* proceso) {
//     if(proceso->tiempos[EXEC] == 0) { // Si es la primera vez que entra a EXEC -> no tengo estimacion previa
//         proceso->estimacion = configKernel->estimacionInicial; // Le asigno la estimacion inicial
//     }
//     else { // Actualizo la estimacion con la formula de SJF
//         proceso->estimacion = (configKernel->alfa * temporal_gettime(proceso->temporizador)) + ((1 - configKernel->alfa) * proceso->estimacion);
//         // TODO: Este temporizador deberia reiniciarse, pero no si se hace acá. Hay q decidir.
//     }
// }

// void update_burst_estimate(t_PCB *pcb) {
//     // 1. Parar el cronómetro y sumar el tiempo ejecutado en esta instrucción
//     temporal_stop(pcb->chronometer);
//     double tiempo_instruccion = (double) temporal_gettime(pcb->chronometer);
//     pcb->ejecutado_en_rafaga += tiempo_instruccion;

//     // 2. Calcular el tiempo restante estimado
//     double tiempo_restante = pcb->burst_estimate - pcb->ejecutado_en_rafaga;
//     if (tiempo_restante < 0) tiempo_restante = 0;

//     log_debug(loggerKernel, "PID %d ejecutó %f ms, le quedan %f ms (estimado)", pcb->PID, pcb->ejecutado_en_rafaga, tiempo_restante);

//     // 3. Decidir si hay que desalojar (esto depende de tu lógica de planificador SRT)
//     // Por ejemplo, si hay un proceso en READY con menor burst_estimate, lo desalojás

//     // 4. Reanudar el cronómetro para la próxima instrucción
//     temporal_destroy(pcb->chronometer);
//     pcb->chronometer = temporal_create();
// }

t_package *receive_package_with_interrupt_reason(int socket)
{ 
  t_package* package = malloc(sizeof(t_package));

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);

  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  if(package->buffer_size > 0){
    package->buffer = malloc(package->buffer_size);
    recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL);
  }
  
  return package;
}

void send_interrupt(t_PCB * pcb) {

    t_cpu * cpu = search_for_pid(cpu_list, pcb->PID);

    t_package *package = create_package(PACKAGE, INTERRUPT_PROCESS);

    t_buffer_PID_to_CPU_INTERRUPT_PROC *buffer = malloc(sizeof(t_buffer_PID_to_CPU_INTERRUPT_PROC));
    buffer->PID = pcb->PID;

    int buffer_size;
    package->buffer = serialize_buffer_PID_to_CPU_INTERRUPT_PROC(buffer, &buffer_size);
    package->buffer_size = buffer_size;

    send_package(package, cpu->socket_interrupt);
    free(buffer);

    t_package *package_response = receive_package_with_interrupt_reason(cpu->socket_interrupt);

    t_buffer_PID_PC_to_CPU *buffer_response = deserialize_buffer_PID_PC_to_CPU(package_response->buffer);

    pcb->PID = buffer_response->PID;
    pcb->PC = buffer_response->PC;
    
    change_status(pcb, READY);

    pthread_mutex_lock(&mutex_ready_list);
    list_add(ready_list, pcb);
    pthread_mutex_unlock(&mutex_ready_list);
    
    sem_post(&ready_list);

    return;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//--------------------FUNCIONES PARA SUSPENSION DE PROCESOS----------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

bool queue_contains(t_queue* queue, t_PCB* pcb) {
    int size = list_size(queue->elements);
    for (int i = 0; i < size; i++) {
        if (list_get(queue->elements, i) == pcb)
            return true;
    }
    return false;
}

bool _pcb_pointer_equals(void* element, void* pcb_ptr) {
    return element == pcb_ptr;
}

void queue_remove(t_queue* queue, t_PCB* pcb) {
    int size = list_size(queue->elements);
    for (int i = 0; i < size; i++) {
        if (list_get(queue->elements, i) == pcb) {
            list_remove(queue->elements, i);
            break;
        }
    }
}

t_cpu * search_cpu_with_socket(t_list *cpu_avaiables, int socket){

    // pthread_mutex_lock(&mutex_cpu_list);
    int size = list_size(cpu_list);
    
    for(int i = 0; i< size; i++){

        t_cpu *cpu = (t_cpu*)list_get(cpu_avaiables, i);
        if(cpu->socket_dispatch == socket){
            return cpu;
        }

    }
//    pthread_mutex_unlock(&mutex_cpu_list);
   return NULL;
}

t_PCB* queue_find_and_remove_by_pid(t_queue* queue, int pid) {

    if(queue == block_queue){
      pthread_mutex_lock(&mutex_block_queue);
    }else{
    //   pthread_mutex_lock(&mutex_exec_queue);
    } 
    
    int size = list_size(queue->elements);
    for (int i = 0; i < size; i++) {
        t_PCB* pcb = (t_PCB*)list_get(queue->elements, i);
        if (pcb->PID == pid) {
          list_remove(queue->elements, i);
            
          if(queue == block_queue){
              pthread_mutex_lock(&mutex_block_queue);
            }else{
            //   pthread_mutex_lock(&mutex_exec_queue);
            }
          return pcb;
        }
    }

    if(queue == block_queue){
      pthread_mutex_unlock(&mutex_block_queue);
    }else{
       pthread_mutex_unlock(&mutex_exec_queue);
    }
    return NULL;
}

t_PCB* search_pcb_from_pid(t_queue* queue, int pid) {
    pthread_mutex_lock(&mutex_exec_queue);
    int size = list_size(queue->elements);
    for (int i = 0; i < size; i++) {
        t_PCB* pcb = (t_PCB*)list_get(queue->elements, i);
        if (pcb->PID == pid) {
        pthread_mutex_unlock(&mutex_exec_queue);
            return pcb;
        }
    }
pthread_mutex_unlock(&mutex_exec_queue);
    return NULL;
}