#include "utilsMemoria.h"
#include <utils/globalUtils.h>

sem_t sem_memory_ready;
t_memory *memory;

ID handshake;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
   return;
}

void init_memory_list(){
    memory = malloc(sizeof(t_memory));
    memory->process = list_create();    
    memory->cant_process = 0;         
    memory->space_memory = NULL; // 
    // memory->cant_frames = atoi(tam_memoria) / atoi(tam_frame);
    return;    
}




// ------------------------------------------------------------------
// ------------------------------------------------------------------
// ------------------------PARTES CPU--------------------------------
// ------------------------------------------------------------------
// ------------------------------------------------------------------

t_process* process_id_search(int pid) {
    for (int i = 0; i < memory->cant_process; i++) {
        t_process* process = list_get(memory->process, i);
        if (process->pid == pid) {
            return process;
        }
    }
    return NULL;
}