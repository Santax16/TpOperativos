#include "cpu.h"
#include <utilsMemoria/globalMemoria.h>

sem_t sem1;

void* handle_package_cpu(){
   
    while(1){

    t_package *package = receive_package(cpu_socket);

    log_debug(loggerMemoria, "Recibido paquete de CPU");

    if (package == NULL) {
        log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
        close(socket);
        break;
    }
    
    if (package->buffer == NULL) {
        log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
        close(socket);
        break;
    }
    
    switch(package->op_code){
        case REQUEST_INSTRUCTION:
            t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
            int pid = data->PID;
            int pc = data->PC;
            
            log_debug(loggerMemoria, "Llego la data de CPU: PID: %d, PC: %d", pid, pc);

            char* instruction = get_instruction(pid, pc);

            if(instruction == NULL){
                log_error(loggerMemoria, "Error al obtener la instrucción para PID: %d, PC: %d", pid, pc);
                break;
            }
            t_package *package = create_package(PACKAGE, RESPONSE_INSTRUCTION);
            t_buffer_INSTRUCTION_to_CPU* buffer = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
            buffer->instruction = strdup(instruction);
            
            int size_buffer;
            package->buffer = serialize_buffer_INSTRUCTION_to_CPU(buffer, &size_buffer);
            package->buffer_size = size_buffer;

            send_package(package, socket);
    }
    }
}


char* get_instruction(int pid, int pc){
    t_process* process = process_id_search(pid);
    if(pc < 0 || process == NULL || pc >= process->cant_instrucion){
        return NULL; 
    }
    return process->instrucion[pc]; 
}