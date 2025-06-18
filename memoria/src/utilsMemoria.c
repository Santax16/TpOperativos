#include "utilsMemoria.h"
#include <utils/globalUtils.h>

sem_t sem_memory_ready;
t_memory *memory;
extern char* tam_memoria;
extern char* tam_pagina; 


ID handshake;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
   return;
}

void init_memory_list(){
    memory = malloc(sizeof(t_memory));
    memory->process = list_create();    
    memory->cant_process = 0;         
    memory->space_memory = malloc(atoi(tam_memoria)); // 
    memory->cant_frames = atoi(tam_memoria) / atoi(tam_pagina);
    memory->frames = bitarray_create_with_mode(calloc(memory->cant_frames/8, sizeof(char)), memory->cant_frames/8, LSB_FIRST);
    return;    
}

void page_table_add(t_process* process){
    process->page_table = dictionary_create();
    
}

//asignar marco libre a un proceso
int free_frame(){
    for (int i = 0; i < memory->cant_frames; i++){
        if(!bitarray_test_bit(memory->frames, i)){
            bitarray_set_bit(memory->frames, i);
            return i;
        }
    }
    return -1; 
}

// void page_table_level(t_dictionary* page_table)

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