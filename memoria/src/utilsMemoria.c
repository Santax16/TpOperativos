#include "utilsMemoria.h"
#include <utils/globalUtils.h>

sem_t sem_memory_ready;
t_memory *memory;

ID handshake;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
   return NULL;
}

void init_memory_list(){
    memory = malloc(sizeof(t_memory));
    memory->process = list_create();    
    memory->cant_process = 0;         
    memory->space_memory = NULL;     
}


// ------------------------------------------------------------------
// ------------------------------------------------------------------
// ------------------------PARTES CPU--------------------------------
// ------------------------------------------------------------------
// ------------------------------------------------------------------

//Esperar peticion de CPU 
void handle_package_cpu(void * socket){
    
    while(1){
    t_package *package = receive_package(socket);
    if (package == NULL) {
        log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
        close((int)socket);
        break;
    }
    if (package->buffer == NULL) {
        log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
        close((int)socket);
        break;
    }
    
    switch(package->op_code){
        case REQUEST_INSTRUCTION:
            t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
            int pid = data->PID;
            int pc = data->PC;
            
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

t_process* process_id_search(int pid) {
    for (int i = 0; i < memory->cant_process; i++) {
        t_process* process = list_get(memory->process, i);
        if (process->pid == pid) {
            return process;
        }
    }
    return NULL;
}

char* get_instruction(int pid, int pc){
    t_process* process = process_id_search(pid);
    if(pc < 0 || process == NULL || pc >= process->cant_instrucion){
        return NULL; 
    }
    return process->instrucion[pc]; 
}
