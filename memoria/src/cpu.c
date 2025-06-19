#include "cpu.h"
#include <utils/utilsClient.h>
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

            for(int i = 0; i < list_size(process_id_search(pid)->instructions); i++) {
           
                char* instruction_received = strdup(get_instruction(pid));

                if(instruction_received == NULL){
                    log_error(loggerMemoria, "Error al obtener la instrucción para PID: %d, PC: %d", pid, pc);
                    break;
                }
                
                t_package *package_response = create_package_to_send_instruction(PACKAGE, RESPONSE_INSTRUCTION);
                t_buffer_INSTRUCTION_to_CPU* buffer_response = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
                buffer_response->instruction = strdup(instruction_received);
                
                int buffer_size;
                package_response->buffer = serialize_buffer_INSTRUCTION_to_CPU(buffer_response, &buffer_size);
                package_response->buffer_size = buffer_size;

                send_package_with_instruction(package_response, cpu_socket);
            }
    }
    }
}


// t_package* init_package_to_send_MEMORY(int pid, int size, char* path_file){
//     t_package* package = create_package(PACKAGE, INIT_PROCESS);
    
//     t_buffer_PID_SIZE_to_MEMORY * buffer = malloc(sizeof(t_buffer_PID_SIZE_to_MEMORY));
//     buffer->PID = pid;
//     buffer->size = size;
//     buffer->path_file = strdup(path_file);

//     int size_buffer;
//     package->buffer = serialize_buffer_PID_SIZE_to_MEMORY(buffer, &size_buffer);
//     package->buffer_size = size_buffer;

//     free(buffer);
//     return package;
// }

char* get_instruction(int pid){
    t_process* process = process_id_search(pid);
     if(process == NULL){
        log_error(loggerMemoria, "El proceso no tiene instrucciones");
        return; 
     }
    char *instruction_to_send = list_get(process->instructions, 0);
     //char *instruction_to_send = strdup(list_get(process->instructions, 0));
    list_remove(process->instructions, 0);
    log_debug(loggerMemoria, "Mando la instruccion %s ", instruction_to_send);
    return instruction_to_send; 
}

// char* instr_original = get_instruction(pid);
// if(instr_original == NULL){
//     log_error(loggerMemoria, "Error al obtener la instrucción para PID: %d, PC: %d", pid, pc);
//     break;
// }

// char* instruction_received = strdup(instr_original); // seguro ahora
// log_debug(loggerMemoria, "Agarre %s", instruction_received);