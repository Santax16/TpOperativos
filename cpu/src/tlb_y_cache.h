#include "utilsCpu.h"

#ifndef TLB_Y_CACHE_H
#define TLB_Y_CACHE_H

// Funciones TLB
int search_tlb(int PID, int page);
void add_to_tlb(int pid, int page, int frame);
void add_tlb_FIFO(int pid, int page, int frame);
void add_tlb_LRU(int pid, int page, int frame);

bool compareTimestamp(void* a, void* b);

void free_tlb();

// Funciones Cache
void init_cache_general(t_cache_general* cache, int num_entries, t_replacement_algorithm replacement_algorithm);
t_cache_entry *search_cache(int PID, int page);
void clean_cache_with_pid(int pid, int page,char* content);
void free_cache(t_cache_general* cache);
void replace_with_clock(t_entrada_cache* nueva, t_log* logger, int conexion_memoria, int pid);

// Función para traducir dirección virtual a física
u_int32_t translate_logical_to_physical_address(t_virtual_address* virtual_addr, t_cpu_context* context);

// Funciones de traducción de direcciones
int search_in_page_table (int pid, t_virtual_address *virtual_address);
int calculate_page_number(int virtual_address);
int calculate_level_entry(int page_number, int level);
int calculate_offset(int virtual_address);

int read_memory(int address, int* value);
int write_memory(int address, int value);

#endif // TLB_Y_CACHE_H