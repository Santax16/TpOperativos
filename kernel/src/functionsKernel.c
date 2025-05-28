#include "functionsKernel.h"
#include "global.h"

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
//---------------------FUNCIONES PARA ENVIAR A CPU-------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void start_dispatch_server(void *args)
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

    log_info(logger1,"Servidor %s esperando conexiones en puerto %s...\n", type, port);

    while (1) {
        dispatch_socket = accept(server_socket, NULL, NULL);
        return;
    }
}

void start_interrupt_server(void *args)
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

    log_info(logger1,"Servidor %s esperando conexiones en puerto %s...\n", type, port);

    while (1) {
        interrupt_socket = accept(server_socket, NULL, NULL);
        return;
    }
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

void *send_CPU_process_dispatch(t_PCB *pcb) {
    t_package *package = init_package_to_send_CPU(pcb->PID, pcb->PC);
    send_package(package, dispatch_socket);
    }

// void *syscall_handler(int socket){
    
//     while (1) {
        
//         t_package *package = receive_package(dispatch_socket);
        
//         if (package == NULL) {
//             log_error(logger1, "Error al recibir paquete de CPU");
//             continue;
//         }

//         switch (package->op_code) {
//             case SYSCALL_IO:
//                 // manage_syscall_io();
//                 break;
//             case SYSCALL_INIT_PROC:
//                 // manage_syscall_init_proc();
//                 break;
//             case SYSCALL_EXIT:
//                 // manage_syscall_exit();
//                 break;
//             case SYSCALL_DUMP_MEMORY:
//                 // manage_syscall_dump_memory();
//                 break;
//             default:
//                 log_error(logger1, "Operación desconocida recibida de CPU: %d", package->op_code);
//                 break;
//         }
        
//         free(package->buffer);
//         free(package);
//     }
// }

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------FUNCIONES DE KERNEL CON MEMORIA-----------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

int connect_kernel_memory(char *ip, char *port){
    
    int memory_socket = create_connection(ip , port);

    if (memory_socket == -1) {
       log_error(logger1,"No se pudo conectar a Memoria\n");
        return 1;
    }
    else{
        return memory_socket;
    }
}

void * handshakeResultProcess(char *ip, char * port, t_package * package, int memory_socket){

    ID handshake = HANDSHAKE_KERNEL;
    ID response;
    send(memory_socket, &handshake, sizeof(ID), 0);
    recv(memory_socket, &response, sizeof(ID), 0);
   
    if (response != HANDSHAKE_KERNEL) {
        log_error(logger1,"Handshake inválido con Memoria\n");
        close(memory_socket);
        return false;
    }
    // Enviar el paquete
    send_package(package, memory_socket);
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

    log_info(logger1, "%s", log_text);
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
