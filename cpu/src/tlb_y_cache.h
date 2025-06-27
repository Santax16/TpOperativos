#include "globalCpu.h"

#ifndef TLB_Y_CACHE_H
#define TLB_Y_CACHE_H

char* whatAlgorithmUse (int algorithm);

// Funciones TLB
int search_tlb(int PID, int page);
void add_to_tlb(int pid, int page, int frame);
void add_tlb_FIFO(int pid, int page, int frame);
void add_tlb_LRU(int pid, int page, int frame);

bool compareTimestamp(void* a, void* b);

void free_tlb();

// Funciones Cache
void init_cache_general(t_cache_general* cache, int num_entries, t_replacement_algorithm replacement_algorithm);
char* search_cache(t_cache_general* cache, int address_cache, int pid_cache_general);
void update_cache(t_cache_general* cache, int address_cache, char* data_cache, size_t data_size, int pid_cache_general);
void free_cache(t_cache_general* cache);

// Función para traducir dirección virtual a física
t_physical_address translate_address(int virtual_address, int pid); 

// Funciones de traducción de direcciones
int search_in_page_table (int pid, t_virtual_address *virtual_address);
int calculate_page_number(int virtual_address);
int calculate_level_entry(int page_number, int level);
int calculate_offset(int virtual_address);

int read_memory(int address, int* value);
int write_memory(int address, int value);

#endif // TLB_Y_CACHE_H