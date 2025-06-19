#include "globalCpu.h"

void read_configs_cpu (t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    ip_kernel = config_get_string_value(config, "IP_KERNEL");
    puerto_kernel_dispatch = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
    puerto_kernel_interrupt = config_get_string_value(config, "PUERTO_KERNEL_INTERRUPT");
    entradas_TLB = config_get_string_value(config, "ENTRADAS_TLB");
    reemplazo_TLB = config_get_string_value(config, "REEMPLAZO_TLB");
    entradas_cache = config_get_string_value(config, "ENTRADAS_CACHE");
    reemplazo_cache = config_get_string_value(config, "REEMPLAZO_CACHE");
    retardo_cache = config_get_string_value(config, "RETARDO_CACHE");
    log_level = config_get_string_value(config, "LOG_LEVEL");

}

void* connect_cpu_memory(void *args){
    
    t_cpu_memory_args* cpu_args = (t_cpu_memory_args*)args;
    
    char* ip = cpu_args->ip;
    char* port = cpu_args->port;
    
    memory_cpu_socket = create_connection(ip ,port);

    if (memory_cpu_socket == -1){
       log_error(loggerCPU,"No se pudo conectar a Memoria\n");
       return;
    }

    log_debug(loggerCPU, "Se envio el handshake a memoria");
}

void send_pic_pc_to_memory(int pid,int pc)
{

    ID handshake = HANDSHAKE_CPU;
    ID response;
    send(memory_cpu_socket, &handshake, sizeof(ID),0);
    recv(memory_cpu_socket, &response, sizeof(ID),0);

    if (response == HANDSHAKE_CPU){
   
    t_buffer_PID_PC_to_CPU * buffer = malloc(sizeof(t_buffer_PID_PC_to_CPU));
    buffer->PID = pid;
    buffer->PC = pc; 

    int bytes;
    void * serialized_buffer = serialize_buffer_PID_PC_to_CPU(buffer, &bytes);
    
    t_package * package = malloc(sizeof(t_package));
    package->message_type = PACKAGE;
    package->op_code = INIT_PROCESS;
    package->buffer_size=bytes;
    package->buffer = serialized_buffer;

    send_package(package, memory_cpu_socket);
    // void * serialized_package = serialize_package(package);
    // send(memory_socket,serialized_package,sizeof(t_message_type)+sizeof(t_op_code)+sizeof(int)+bytes,0);
    
    free(buffer);
    free(package);
    }
    
    else
        log_error(loggerCPU, "No se pudo identificar el handshake con Memoria");

    return NULL;
}

void * get_process_from_kernel(int socket){
    
    t_package *package = receive_package_CPU(socket);

    t_buffer_PID_PC_to_CPU* data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
    log_debug(loggerCPU,"Recibido proceso - PID: %d, PC: %d\n", data->PID, data->PC);

     if (package == NULL) {
        log_error(loggerCPU, "Error: package es NULL");
        return NULL;
    }

    if (package->buffer == NULL) {
        log_error(loggerCPU, "Error: package->buffer es NULL");
        free(package);
        return NULL;
    }
    
    if(package->op_code == EXEC_PROC)
    {
        int offset = 0;
        int pid = data->PID;
        int pc = data->PC;
        // Llamar a funcion que conecta memoria(le envia pid y pc no la de paginacion)
        send_pic_pc_to_memory(pid,pc);
        // liberar memoria 
        free(package->buffer);
        free(package);
        return;
    }

     // t_buffer_PID_PC_to_CPU* data = deserialize_buffer_PID_PC_to_CPU(package->buffer);

    

    free(package->buffer);
    free(package);
    free(data);
    close(socket);
}

int connect_cpu_as_client_kernel(char *ip, ID module, char *port, char *destiny, char *identifier) {
    
    log_debug(loggerCPU, "CONNECT & HANDSHAKE EN PUERTO %s", port);
    int conection = create_connection(ip, port);

    if (conection < 0) {
        log_error(loggerCPU, "No se pudo conectar a %s!", destiny);
        return -1;
    }
    int length = strlen(identifier) + 1;
    uint32_t handshake = module;
    uint32_t result;
    send(conection, &handshake, sizeof(uint32_t), 0);
    send(conection, &length, sizeof(int), 0);
    send(conection, identifier, length, 0);
    recv(conection, &result, sizeof(uint32_t), MSG_WAITALL);
    
    if (result == -1) {
        log_error(loggerCPU, "No se pudo conectar a %s!", destiny);
        return -1;
        
    } else {
        log_debug(loggerCPU, "%s conectado a %s cuya IP es %s a traves del puerto %s -- FD: %d", identifier,destiny, ip, port, conection);
    }

    return conection;
}

int connect_cpu_as_client_memory(char *ip, ID module, char *port, char *destiny, char *identifier) {
    
    log_debug(loggerCPU, "CONNECT & HANDSHAKE EN PUERTO %s", port);
    int conection = create_connection(ip, port);

    if (conection < 0) {
        log_error(loggerCPU, "No se pudo conectar a %s!", destiny);
        return -1;
    }

    uint32_t handshake = module;
    uint32_t result;
    send(conection, &handshake, sizeof(uint32_t), 0);
    recv(conection, &result, sizeof(uint32_t), MSG_WAITALL);
    
    if (result == -1) {
        log_error(loggerCPU, "No se pudo conectar a %s!", destiny);
        return -1;
        
    } else {
        log_debug(loggerCPU, "%s conectado a %s cuya IP es %s a traves del puerto %s -- FD: %d", identifier,destiny, ip, port, conection);
    }

    return conection;
}

// void* connect_dispatch_kernel(void *args){
    
//     t_cpu_kernel_args* cpu_args = (t_cpu_kernel_args*)args;
//     char* ip = cpu_args->ip;
//     char* port = cpu_args->port;
//     char *identifier = cpu_args->identifier;

//     socket_dispatch = create_connection(ip,port);
    
//     if (socket_dispatch == -1) {
//         log_error(loggerCPU, "No se pudo conectar al Kernel desde Dispatch");
//         return;
//     }

//     // Enviar handshake
//     ID handshakeDispatch = HANDSHAKE_CPU;
//     send(socket_dispatch, &handshakeDispatch, sizeof(ID), 0);
    
//     // Enviar identificador
//     uint32_t length = strlen(identifier) + 1;
//     send(socket_dispatch, &length, sizeof(uint32_t), 0);
//     send(socket_dispatch, identifier, length, 0);
    
//     log_debug(loggerCPU, "Dispatch conectado al Kernel con identificador %s", identifier);
    
//     return NULL;
// }

// void* connect_interrupt_kernel(void *args){
    
//     t_cpu_kernel_args* cpu_args = (t_cpu_kernel_args*)args;
//     char* ip = cpu_args->ip;
//     char* port = cpu_args->port;
//     char *identifier = cpu_args->identifier;

//     socket_interrupt = create_connection(ip, port);
    
//     if (socket_interrupt == -1) {
//         log_error(loggerCPU, "No se pudo conectar al Kernel desde Interrupt");
//         return;
//     }

//     // Enviar handshake
//     ID handshakeInterrupt = HANDSHAKE_CPU;
//     send(socket_interrupt, &handshakeInterrupt, sizeof(ID), 0);
    
//     // Enviar identificador
//     uint32_t length = strlen(identifier) + 1;
//     send(socket_interrupt, &length, sizeof(uint32_t), 0);
//     send(socket_interrupt, identifier, length, 0);
    
//     log_debug(loggerCPU, "Interrupt conectado al Kernel con identificador %s", identifier);

//     return NULL;
// }

void get_definitions_of_memory(){

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(memory_cpu_socket, &handshake, sizeof(ID), 0);

    // Recibir configuración de paginación
    recv(memory_cpu_socket, &page_size, sizeof(int), 0);
    recv(memory_cpu_socket, &entries_per_table, sizeof(int), 0);
    recv(memory_cpu_socket, &page_levels, sizeof(int), 0);

    log_debug(loggerCPU, "Configuración de paginación recibida - Tamaño página: %d, Entradas por tabla: %d, Niveles: %d", page_size, entries_per_table, page_levels);

    return NULL;
}

t_package *receive_package_CPU(int socket)
{ 
  t_package* package = malloc(sizeof(t_package));

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  log_debug(loggerCPU,"Recibido paquete de KERNEL - messagetype: %d\n", package->message_type);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL);

  return package;
}

int read_memory(int address, int* value) {
    // Traducir dirección logica a física
    t_physical_address *physical_address;
    physical_address = translate_address(tlb, address, current_pid, loggerCPU); // translate address no esta definida
    
    // Calcular dirección física final usando page_size
    int physical_address_int = (physical_address->frame_number * page_size) + physical_address->offset;

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(memory_cpu_socket, &handshake, sizeof(ID), 0);

    // Enviar operación de lectura
    ID operation = READ_MEMORY;
    send(memory_cpu_socket, &operation, sizeof(ID), 0);

    // Enviar dirección física
    send(memory_cpu_socket, &physical_address_int, sizeof(int), 0);

    // Recibir valor
    recv(memory_cpu_socket, value, sizeof(int), 0);

    return 0;
}

int write_memory(int address, int value) {
    // Traducir dirección logica a física
    t_physical_address *physical_address = translate_address(tlb, address, current_pid, loggerCPU);
    
    // Calcular dirección física final usando page_size
    int physical_address_int = (physical_address->frame_number * page_size) + physical_address->offset;
    
    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(memory_cpu_socket, &handshake, sizeof(ID), 0);
    // Enviar operación de escritura
    ID operacion = WRITE_MEMORY;
    send(memory_cpu_socket, &operacion, sizeof(ID), 0);

    // Enviar dirección física y valor
    send(memory_cpu_socket, &physical_address_int, sizeof(int), 0);
    send(memory_cpu_socket, &value, sizeof(int), 0);
    return 0;
}

char* request_instruction(cpu_context_t *context) {
     
    t_package *package = create_package(PACKAGE, REQUEST_INSTRUCTION);
    
    t_buffer_PID_PC_to_CPU * buffer = malloc(sizeof(serialize_buffer_PID_PC_to_CPU));
    buffer->PID = context->pid;
    buffer->PC = context->pc;

    int size_buffer;
    package->buffer = serialize_buffer_PID_PC_to_CPU(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package, memory_cpu_socket);

    t_package* response = receive_package_CPU(memory_cpu_socket);
    
    if (response->op_code == RESPONSE_INSTRUCTION)
    {
        t_buffer_INSTRUCTION_to_CPU *buffer_instruction_to_cpu = deserialize_buffer_INSTRUCTION_to_CPU(response->buffer);
        char* instruction = strdup(buffer_instruction_to_cpu->instruction);
        return instruction;
    }

    log_debug(loggerCPU, "Se recibio la respuesta con el codigo de operacion: %d", response->op_code);

    free(buffer);
    free(package);
}