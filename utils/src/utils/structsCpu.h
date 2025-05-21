#include <stdio.h>
#include <stdlib.h>

typedef enum {
    VERIFY_INTERRUPT,
    INTERRUPT_RECEIVED,
    INTERRUPT_RESPONSE,
    READ_MEMORY,
    WRITE_MEMORY,
    START_PROCESS,
    DUMP_MEMORY,
    EXIT_PROCESS
} t_cache_op_code;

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

//TLB
typedef struct {
    int frame_number;
    int offset;
} t_physical_address;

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
    t_log* logger
} t_tlb_general;

//CACHE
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
    t_log* logger;
    bool interrupted;
    cpu_cycle_state state;
    int quantum;
    t_instruction* current_instruction;
} cpu_context_t;