#ifndef CPU_CYCLE_H
#define CPU_CYCLE_H

#include "instructions.h"  // Primero incluimos instructions.h para tener la definición de t_instruction
#include <commons/log.h>
#include <commons/collections/list.h>
#include <stdbool.h>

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

// Funciones del ciclo de instrucción
cpu_context_t* init_cpu_context(int pid, t_list* instructions, t_log* logger);
bool fetch_instruction(cpu_context_t* context);
bool decode_instruction(cpu_context_t* context);
bool execute_instruction(cpu_context_t* context);
bool check_interrupt(cpu_context_t* context);
void handle_interrupt(cpu_context_t* context);
void run_cpu_cycle(cpu_context_t* context);

#endif // CPU_CYCLE_H 