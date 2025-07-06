#include "cpu.h"
#include <utilsMemoria/globalMemoria.h>

sem_t sem1;
pthread_mutex_t mutex_write_read_memory;

void* handle_package_cpu(int *cpu_socket){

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

                int frame_response = frame_request_to_logical_address(buffer_request); 

                t_package *package_frame = create_package_to_send_instruction(PACKAGE, REQUEST_FRAME);
                t_buffer_PID_FRAME_TO_MEMORY *buffer_frame = malloc(sizeof(t_buffer_PID_FRAME_TO_MEMORY));
                buffer_frame->pid = buffer_request->pid;
                buffer_frame->frame_number = frame_response;
                
                int size_buffer; 
                package_frame->buffer = serialize_buffer_PID_FRAME_TO_MEMORY(buffer_frame, &buffer_size);
                package_frame->buffer_size = size_buffer;
                send_package_with_instruction(package_frame, cpu_socket);
                break;
                
            case WRITE_MEMORY:
                usleep(atoi(retardo_memoria)*1000);
                t_buffer_CONTENT_SIZE_TO_CPU *buffer_write = deserialize_buffer_CONTENT_SIZE_TO_CPU(package->buffer);  
                u_int32_t address_write = buffer_write->size;
                char* content = buffer_write->content;
                int pid_write = buffer_write->pid; 

                t_package *package_write = create_package_to_send_instruction(PACKAGE, WRITE_OK);
                t_buffer_CONTENT_SIZE_TO_CPU* buffer_write_response = malloc(sizeof(t_buffer_CONTENT_SIZE_TO_CPU));
                buffer_write_response->content = write_memory_value(address_write, content, pid_write);
                buffer_write_response->size = address_write;    
                buffer_write_response->pid = pid_write;

                int size_buffer_write;
                package_write->buffer = serialize_buffer_CONTENT_SIZE_TO_CPU(buffer_write_response, &size_buffer_write);
                package_write->buffer_size = size_buffer_write;
                send_package_with_instruction(package_write, cpu_socket);
    
                log_info(loggerMemoria, "## PID: <%d> - <Escritura> - Dir.Fisica: <%d> - Tamaño: <%d>",pid_write, address_write,string_length(buffer_write_response->content));
                
                break;

            case READ_MEMORY:
                usleep(atoi(retardo_memoria)* 1000);
                t_buffer_ADDRESS_SIZE_TO_MEMORY *buffer_read = deserialize_buffer_ADDRESS_SIZE_TO_MEMORY(package->buffer);
                u_int32_t address_read = buffer_read->address;
                int tam_read = buffer_read->size;
                int pid_read = buffer_read->pid; 
          
                t_package *package_read = create_package_to_send_instruction(PACKAGE, READ_OK);
                t_buffer_CONTENT_SIZE_TO_CPU *buffer_content = malloc(sizeof(t_buffer_CONTENT_SIZE_TO_CPU));
                buffer_content->content = get_memory_value(address_read, pid_read, tam_read);
                buffer_content->size = address_read;
                buffer_content->pid = pid_read;

                int size_buffer_read;
                package_read->buffer = serialize_buffer_CONTENT_SIZE_TO_CPU(buffer_content, &size_buffer_read);
                package_read->buffer_size = size_buffer_read;
                send_package_with_instruction(package_frame, cpu_socket);
                break;
            default:
                log_error(loggerMemoria, "Operación no reconocida: %d", package->op_code);
                free(package->buffer);
                free(package);
                break;
            } 
    
        
    }
}

// int frame_request(t_buffer_PID_PAGE_ENTRIES* data){
//     t_process* process = process_id_search(data->pid);
    
//     t_page_table* page_request = process->page_table;

//     for(int level = 0; level < data->entries_cant; level++){
//         int aux = data->entries[level];
//         t_page_entry* entry = list_get(page_request->entries, aux);
//         usleep(atoi(retardo_memoria)*1000);
//         process->metrics->cant_access_page_table++;
//         if(process->page_table->is_final_level == 1){
//             t_page* page = (t_page*)entry->next_level;
//             return page->frame_assigned;
//         } else {
//             page_request = (t_page_table*)entry->next_level;
//         }
//     }   
// }

int frame_request_to_logical_address(t_buffer_PID_PAGE_ENTRIES *buffer) {

    t_process *process = process_id_search(buffer->pid);
    t_page_table *current_table = process->page_table;

    for (int i = 0; i < buffer->entries_cant; i++) {
        int to_get = buffer->entries[i];

        t_page_entry *entry = list_get(current_table->entries, to_get);

        if (entry->is_final_level == 1) {
            t_page *page = (t_page *)entry->next_level;
            if (page->page_number == buffer->page_number)
                return page->frame_assigned;
            else 
                return -1;
        } else {
            current_table = (t_page_table *)entry->next_level; //avanzo al siguiente nivel
        }
    }
}
    
char* get_instruction(int pid, int pc){
    t_process* process = process_id_search(pid);
    
    if(pc < 0 || process == NULL || pc >= process->cant_instructions){
        return NULL; 
     }
     
    log_info(loggerMemoria, "## PID: <%d> - Obtener instrucción: <%d> - Instrucción: <%s>", pid, pc, process->instructions[pc]);
    process->metrics->cant_request_instruction++;
    return process->instructions[pc];
}

void* get_memory_value(u_int32_t address, int pid, int size){
    t_process* process = process_id_search(pid);
    if(process == NULL){
        return NULL; 
    }

    void* value = malloc(size);
    pthread_mutex_lock(&mutex_write_read_memory);
    memcpy(value, memory->space_memory + address, size);
    pthread_mutex_unlock(&mutex_write_read_memory);
    process->metrics->cant_read_memory++;
    log_info(loggerMemoria, "## PID: <%d> - <Lectura> - Dir. Física: <%u> - Tamaño: <%d>", pid, address, size);
    return value;
} 

void* read_full_page(u_int32_t address, int pid, int size){
    t_process* process = process_id_search(pid);
    if(process == NULL){
        return NULL; 
    }

    void* value = malloc(size);
    pthread_mutex_lock(&mutex_write_read_memory);
    memcpy(value, memory->space_memory + address, atoi(tam_pagina));
    pthread_mutex_unlock(&mutex_write_read_memory);
    return value;
} 

void* write_memory_value(u_int32_t address, char* value, int pid){
    t_process* process = process_id_search(pid);
    if(process == NULL){
        return NULL; 
    }
    pthread_mutex_lock(&mutex_write_read_memory);
    memcpy(memory->space_memory + address, value, strlen(value));
    pthread_mutex_unlock(&mutex_write_read_memory);
    process->metrics->cant_write_memory++;
    log_info(loggerMemoria, "## PID: <%d> - <Escritura> - Dir. Física: <%u> - Valor: <%s>", pid, address, value);
    
    return NULL;
}

void write_full_page(u_int32_t address, void* src, size_t page_size, int pid){
    
    t_process* process = process_id_search(pid);
    if(process == NULL){
        return NULL; 
    }
    
    pthread_mutex_lock(&mutex_write_read_memory);
    memcpy(memory->space_memory + address,src, atoi(tam_pagina));
    pthread_mutex_unlock(&mutex_write_read_memory);
}
