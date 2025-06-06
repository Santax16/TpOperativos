#include "globalCpu.h"

#ifndef TLB_Y_CACHE_H
#define TLB_Y_CACHE_H

// Funciones TLB
void init_tlb_general(t_tlb_general* tlb, int num_entries, int replacement_algorithm, t_log* logger);
int search_tlb(t_tlb_general* tlb, int page_number_tlb, int pid_tlb_general, t_log* logger);
void update_tlb(t_tlb_general* tlb, int page_number_tlb, int frame_number_tlb, int pid_tlb_general, t_log* logger);
void free_tlb(t_tlb_general* tlb, t_log* logger);

// Funciones Cache
void init_cache_general(t_cache_general* cache, int num_entries, int replacement_algorithm, t_log* logger);
char* search_cache(t_cache_general* cache, int address_cache, int pid_cache_general, t_log* logger);
void update_cache(t_cache_general* cache, int address_cache, char* data_cache, size_t data_size, int pid_cache_general, t_log* logger);
void free_cache(t_cache_general* cache, t_log* logger);

// Función para traducir dirección virtual a física
t_physical_address translate_address(t_tlb_general* tlb, int virtual_address, int pid, t_log* logger); // esta funcion no se donde tendria que  estar si en structcpu.h o en globalcpu.h


// Funciones de traducción de direcciones
int calculate_page_number(int virtual_address);
int calculate_level_entry(int page_number, int level);
int calculate_offset(int virtual_address);

#endif // TLB_Y_CACHE_H