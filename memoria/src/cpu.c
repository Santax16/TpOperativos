#include "cpu.h"
#include <utilsMemoria/globalMemoria.h>

sem_t sem1;

void* handle_package_cpu(){

    while(1){
        
        t_package *package = receive_package(cpu_socket);

        if (package == NULL) {
            log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
            break;
        }
        
        if (package->buffer == NULL) {
            log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
            break;
        }
        
        switch(package->op_code){
            case REQUEST_INSTRUCTION:
                usleep(atoi(retardo_memoria)*1000);
                t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
                int pid = data->PID;
                int pc = data->PC;

                char* instruction_received = get_instruction(pid, pc);

                log_debug(loggerMemoria, "instruccion: %s \n", instruction_received);
            
                if(instruction_received == NULL){
                    log_debug(loggerMemoria, "Fin del archivo \n");
                    t_package *package_end = create_package_to_send_instruction(MESSAGE, END_OF_INSTRUCTIONS); 
                    send_package_with_instruction(package_end, cpu_socket);
                    break;
                }
                    
                t_package *package_response = create_package_to_send_instruction(PACKAGE, RESPONSE_INSTRUCTION);
                t_buffer_INSTRUCTION_to_CPU *buffer_response = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
                buffer_response->instruction = strdup(instruction_received);
                    
                int buffer_size;
                package_response->buffer = serialize_buffer_INSTRUCTION_to_CPU(buffer_response, &buffer_size);
                package_response->buffer_size = buffer_size;

                send_package_with_instruction(package_response, cpu_socket);
                
                break;

            case REQUEST_FRAME:
                usleep(atoi(retardo_memoria));
                t_buffer_PID_PAGE_ENTRIES *buffer_request = deserialize_buffer_PID_PAGE_ENTRIES(package->buffer);
                

            default:
                log_error(loggerMemoria, "Operación no reconocida: %d", package->op_code);
                free(package->buffer);
                free(package);
                break;
            } 
    
        
    }
}

    
char* get_instruction(int pid, int pc){
    t_process* process = process_id_search(pid);
    
    if(pc < 0 || process == NULL || pc >= process->cant_instructions){
        log_error(loggerMemoria, "El proceso no tiene instrucciones");
        return NULL; 
     }
     
    log_info(loggerMemoria, "## PID: <%d> - Obtener instrucción: <%d> - Instrucción: <%s>", pid, pc, process->instructions[pc]);

    return process->instructions[pc];
}



