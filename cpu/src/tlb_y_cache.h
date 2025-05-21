#include <stdio.h>      
#include <stdlib.h>     
#include <stdbool.h>    
#include <time.h>       // Para time() en los timestamps
#include <string.h>
#include <commons/log.h>
#include <stdint.h>
#include <limits.h>
#include <math.h>

#ifndef TLB_Y_CACHE_H
#define TLB_Y_CACHE_H

// Definiciones de políticas
#define WRITE_THROUGH 0
#define WRITE_BACK 1
#define READ_THROUGH 0
#define READ_BACK 1

// Definiciones de algoritmos
#define FIFO 0
#define LRU 1

typedef struct {
    int frame_number;
    int offset;
} t_physical_address;
 
typedef enum {
    VERIFY_INTERRUPT,
    INTERRUPT_RECEIVED,
    INTERRUPT_RESPONSE,
    READ_MEMORY,
    WRITE_MEMORY,
    INIT_PROCESS,
    DUMP_MEMORY,
    EXIT_PROCESS
} t_op_code;

typedef struct {
    int page_number;
    int frame_number;
    int pid;
    time_t timestamp;
} t_tlb_entry;

typedef struct {
    t_tlb_entry* entries;
    int entries_count;
    int replacement_algorithm;
    int fifo_position;
    t_log* logger;
} t_tlb_general;

typedef struct {
    int address;
    char* data;
    size_t data_size;
    int pid;
    time_t timestamp;
} t_cache_entry;

typedef struct {
    t_cache_entry* entries;
    int entries_count;
    int replacement_algorithm;
    int write_policy;
    int read_policy;
    int delay;
    t_log* logger;
} t_cache_general;

// Estructura para manejar la traducción de direcciones multi-nivel
typedef struct {
    int page_number;
    int* level_entries;  // Array con las entradas de cada nivel
    int offset;
} t_virtual_address;

// Variables globales para configuración de paginación
int page_size;
int entries_per_table;
int page_levels;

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
t_physical_address translate_address(t_tlb_general* tlb, int virtual_address, int pid, t_log* logger);

// Funciones de traducción de direcciones
int calculate_page_number(int virtual_address);
int calculate_level_entry(int page_number, int level);
int calculate_offset(int virtual_address);

#endif // TLB_Y_CACHE_H