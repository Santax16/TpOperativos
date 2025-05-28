#ifndef CPU_CYCLE_H
#define CPU_CYCLE_H

#include "instructions.h"

// Funciones del ciclo de instrucción
cpu_context_t* init_cpu_context(int pid, t_list* instructions, t_log* logger);
void fetch_instruction(cpu_context_t* context);
bool decode_instruction(cpu_context_t* context);
bool execute_instruction(cpu_context_t* context);
bool check_interrupt(cpu_context_t* context);
void handle_interrupt(cpu_context_t* context);
void run_cpu_cycle(cpu_context_t* context);

#endif // CPU_CYCLE_H 