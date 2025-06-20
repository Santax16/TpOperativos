#include "cpu.h"
#include <utils/utilsClient.h>
#include <utilsMemoria/globalMemoria.h>

sem_t sem1;

void* handle_package_cpu(void *socket){

    while(1){
        
        t_package *package = receive_package(cpu_socket);

        log_debug(loggerMemoria, "Recibido paquete de CPU");

        if (package == NULL) {
            log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
            close(cpu_socket);
            break;
        }
        
        if (package->buffer == NULL) {
            log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
            close(cpu_socket);
            break;
        }
        
        switch(package->op_code){
            case REQUEST_INSTRUCTION:
                usleep(atoi(retardo_memoria) *1000);
                t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
                int pid = data->PID;
                int pc = data->PC;
                
                log_debug(loggerMemoria, "Llego la data de CPU: PID: %d, PC: %d", pid, pc);

                char* instruction_received = get_instruction(pid, pc);

                if(instruction_received == NULL){
                    log_error(loggerMemoria, "Error al obtener la instrucción para PID: %d, PC: %d", pid, pc);
                    //ACA DEBERIAMOS ENVIARLE UN OP CODED A CPU DICIENDOLE QUE YA SE TERMINARON LAS INSTRUCCIONES !!!
                    break;
                }
                    
                t_package *package_response = create_package_to_send_instruction(PACKAGE, RESPONSE_INSTRUCTION);
                t_buffer_INSTRUCTION_to_CPU *buffer_response = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
                buffer_response->instruction = strdup(instruction_received);
                    
                int buffer_size;
                package_response->buffer = serialize_buffer_INSTRUCTION_to_CPU(buffer_response, &buffer_size);
                package_response->buffer_size = buffer_size;

                send_package_with_instruction(package_response, cpu_socket);

                free(package_response->buffer);
                free(package_response);
                
                break;
            
    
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



