#ifndef STRUCTS_CPU_H
#define STRUCTS_CPU_H

#include <stdio.h>
#include <stdlib.h>

// typedef enum {
//     VERIFY_INTERRUPT,
//     INTERRUPT_RECEIVED,
//     INTERRUPT_RESPONSE,
//     READ_MEMORY,
//     WRITE_MEMORY,
//     START_PROCESS,
//     DUMP_MEMORY,
//     EXIT_PROCESS
// } t_cache_op_code;

typedef struct{

  u_int32_t pagetam;
  u_int32_t socket;
  
}handshakeMemory;
typedef struct{
    int pcb;
    int PID;
} t_cpu_pcb;

// Estructura para almacenar una instrucción parseada
typedef struct {
    char* name;
    char*(*parameters);
    int cant_parameters;
} t_instruction; 

// Estructura para direcciones físicas
typedef struct {
    int frame_number;
    int offset;
} t_physical_address;

//TLB
typedef struct {
    int page_number;
    int frame_number;
    int pid;
    time_t timestamp;
} t_tlb_entry;

//CACHE
typedef struct {
    int address;        // Dirección física
    uint8_t* data;      // Creamos un array de bytes
    size_t data_size;
    int pid;
    time_t timestamp;
    bool modified;   // Flag de modificación
    bool referenced; // Flag de referencia para CLOCK
} t_cache_entry;

typedef struct {
    t_cache_entry* entries;
    int entries_count;
    t_replacement_algorithm replacement_algorithm;
    int clock_hand; // Puntero para algoritmo CLOCK
    int cache_hits; // Contador de hits
    int cache_misses; // Contador de misses
    int delay;
} t_cache_general;

// Algoritmos de reemplazo
typedef enum {
    FIFO,
    LRU,
    CLOCK,
    CLOCK_M
} t_replacement_algorithm;

// Estructura para manejar la traducción de direcciones multi-nivel
typedef struct {
    int page_number;
    int* level_entries;  // Array con las entradas de cada nivel
    int offset;
} t_virtual_address;

// Estructura para solicitud de instrucción
typedef struct {
    int pid;
    int pc;
} t_instruction_request;

// Estados del ciclo de instrucción
typedef enum {
    FETCH,
    DECODE,
    EXECUTE,
    CHECK_INTERRUPT,
    INTERRUPTED
} cpu_cycle_state;

// Estructura para el contexto de ejecución
typedef struct {
    int pid;
    int pc;
    t_list* instructions;
    bool interrupted;
    cpu_cycle_state state;
    t_instruction* current_instruction;
} cpu_context_t;

typedef struct{
  char *ip;
  char *port;
  char *identifier;
}t_cpu_kernel_args;

typedef struct{
  char *ip;
  char *port;
}t_cpu_memory_args;

#endif /* STRUCTS_CPU_H */