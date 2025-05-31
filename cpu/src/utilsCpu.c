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

void send_pic_pc_to_memory(int pid,int pc)
{
    int socket_memoria = create_connection(ip_memoria, puerto_memoria);

    // Enviar handshake 
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID),0);
    // Recibir Respuesta del handshake
    ID response;
    recv(socket_memoria, &response, sizeof(ID),0);
    //Podriamos poner un if para verificar que la respuesta sea HANDSHAKE_CPU
    // Crear buffer con PID y PC
    t_buffer_PID_PC_to_CPU * buffer = malloc(sizeof(t_buffer_PID_PC_to_CPU));
    buffer->PID = pid;
    buffer->PC = pc; // estos son los que recibimos del kernel en get_proccess_from_kernel

    // Serializar el buffer
    int bytes;
    void * serialized_buffer = serialize_buffer_PID_PC_to_CPU(buffer, &bytes);
    
    // Crear y configurar el paquete
    t_package * package = malloc(sizeof(t_package));
    package->message_type = PACKAGE;
    package->op_code = INIT_PROCESS;
    package->buffer_size=bytes;
    package->buffer = serialized_buffer;
    // serializar y enviar el paquete
    void * serialized_package = serialize_package(package);
    send(socket_memoria,serialized_package,sizeof(t_message_type)+sizeof(t_op_code)+sizeof(int)+bytes,0);
    // liberar memoria
    free(buffer);
    free(package);
    free(serialized_package);
    close(socket_memoria);

}

void * get_process_from_kernel(int socket){
    t_package *package = receive_package_CPU(socket);
    if(package->op_code == EXEC_PROC)
    {
        int offset = 0; // usamos el offset para leer el buffer y poder ir desplazandonos por este
        int pid = 0;
        int pc;
        // leer pid y pc del buffer del kernel
        memcpy(&pid, package->buffer + offset,sizeof(int));
        offset += sizeof(int); 
        memcpy(&pc, package->buffer + offset,sizeof(int));
        log_info(loggerCPU,"Recibido el proceso - PID: %d, PC: %d", pid, pc);
        // Llamar a funcion que conecta memoria(le envia pid y pc no la de paginacion)

        send_pic_pc_to_memory(pid,pc);

        
        // liberar memoria 
        free(package->buffer);
        free(package);
        return;
    }

    t_buffer_PID_PC_to_CPU* data = deserialize_buffer_PID_PC_to_CPU(package->buffer);

    log_info(loggerCPU,"Recibido proceso - PID: %d, PC: %d\n", data->PID, data->PC);

    free(package->buffer);
    free(package);
    free(data);
    close(socket);
}



int connect_dispatch_kernel(char * ip_kernel, char *dispatch_port, char* identifier){
    
    int socket_dispatch = create_connection(ip_kernel, dispatch_port);
    
    if (socket_dispatch == -1) {
        log_error(loggerCPU, "No se pudo conectar al Kernel desde Dispatch");
        return;
    }

    // Enviar handshake
    ID handshakeDispatch = HANDSHAKE_CPU;
    send(socket_dispatch, &handshakeDispatch, sizeof(ID), 0);
    
    // Enviar identificador
    uint32_t length = strlen(identifier) + 1;
    send(socket_dispatch, &length, sizeof(uint32_t), 0);
    send(socket_dispatch, identifier, length, 0);
    
    log_info(loggerCPU, "Dispatch conectado al Kernel con identificador %s", identifier);
    
    return socket_dispatch;
}



int  connect_interrupt_kernel(char * ip_kernel, char *interrupt_port, char* identifier){
    int socket_interrupt = create_connection(ip_kernel, interrupt_port);
    
    if (socket_interrupt == -1) {
        log_error(loggerCPU, "No se pudo conectar al Kernel desde Interrupt");
        return;
    }

    // Enviar handshake
    ID handshakeInterrupt = HANDSHAKE_CPU;
    send(socket_interrupt, &handshakeInterrupt, sizeof(ID), 0);
    
    // Enviar identificador
    uint32_t length = strlen(identifier) + 1;
    send(socket_interrupt, &length, sizeof(uint32_t), 0);
    send(socket_interrupt, identifier, length, 0);
    
    log_info(loggerCPU, "Interrupt conectado al Kernel con identificador %s", identifier);

    return socket_interrupt;
}

void connect_cpu_memory(char *ip, char *port){
    int socket_memoria = create_connection(ip , port);

    if (socket_memoria == -1) {
        log_error(loggerCPU, "No se pudo conectar a Memoria");
        return;
    }

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);

    // Recibir configuración de paginación
    recv(socket_memoria, &page_size, sizeof(int), 0);
    recv(socket_memoria, &entries_per_table, sizeof(int), 0);
    recv(socket_memoria, &page_levels, sizeof(int), 0);

    log_info(loggerCPU, "Configuración de paginación recibida - Tamaño página: %d, Entradas por tabla: %d, Niveles: %d", page_size, entries_per_table, page_levels);

    close(socket_memoria);
}

t_package *receive_package_CPU(int socket)
{ 
  loggerCPU = log_create("cpu.log", "cpu", 1, LOG_LEVEL_INFO);
  t_package* package = malloc(sizeof(t_package));

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  log_info(loggerCPU,"Recibido paquete de KERNEL - messagetype: %d\n", package->message_type);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL);

  return package;
}

int read_memory(int address, int* value) {
    // Traducir dirección virtual a física
    t_physical_address *physical_address;
    physical_address = translate_address(tlb, address, current_pid, loggerCPU); // translate address no esta definida
    
    // Calcular dirección física final usando page_size
    int physical_address_int = (physical_address->frame_number * page_size) + physical_address->offset;
    
    int socket_memoria = create_connection(ip_memoria, puerto_memoria);
    if (socket_memoria == -1) {
        log_error(loggerCPU, "Error al conectar con memoria para la lectura");
        return -1;
    }

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);

    // Enviar operación de lectura
    ID operation = READ_MEMORY;
    send(socket_memoria, &operation, sizeof(ID), 0);

    // Enviar dirección física
    send(socket_memoria, &physical_address_int, sizeof(int), 0);

    // Recibir valor
    recv(socket_memoria, value, sizeof(int), 0);

    close(socket_memoria);
    return 0;
}

int write_memory(int address, int value) {
    // Traducir dirección virtual a física
    t_physical_address *physical_address = translate_address(tlb, address, current_pid, loggerCPU);
    
    // Calcular dirección física final usando page_size
    int physical_address_int = (physical_address->frame_number * page_size) + physical_address->offset;
    
    int socket_memoria = create_connection(ip_memoria, puerto_memoria);
    if (socket_memoria == -1) {
        log_error(loggerCPU, "Error al conectar con memoria para la escritura");
        return -1;
    }
    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);
    // Enviar operación de escritura
    ID operacion = WRITE_MEMORY;
    send(socket_memoria, &operacion, sizeof(ID), 0);

    // Enviar dirección física y valor
    send(socket_memoria, &physical_address_int, sizeof(int), 0);
    send(socket_memoria, &value, sizeof(int), 0);
    close(socket_memoria);
    return 0;
}

char* request_instruction(t_buffer_PID_PC_to_CPU* buffer) {
    int socket_memoria = create_connection(ip_memoria, puerto_memoria);

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);
    //
     Serializar el buffer con Pid y pclose
     int bytes;
     void* serialized_buffer = serialize_buffer_PID_PC_to_CPU(buffer, &bytes);
     // crear paquete para pedir la instruccion
     t_package * package = malloc(sizeof(t_package));
     package->message_type = PACKAGE;
     package->op_code = REQUEST_INSTRUCTION; // le decimos a memoria que queremos una instruccion
     package->buffer_size = bytes;
     package->buffer = serialized_buffer; // le enviamos el pid y pc
     // serializar y enviar el paquete a memoria
     void* serialized_package = serialize_package(package);
     send(socket_memoria, serialized_package, sizeof(t_message_type)+sizeof(t_op_code)+sizeof(int)+bytes, 0);

     // recibir la instruccion de memoria
     t_package* responses = receive_package_CPU(socket_memoria);
     char* instruction = NULL;
     if (responses->op_code == EXEC_OK)
     {
        instruction = strdup(responses->buffer); // esta es la instruccion que pedimos
     }

     free(package->buffer);
     free(package);
     free(serialized_package);
     free(responses->buffer);
     free(responses);
     close(socket_memoria);
     return instruction;
}