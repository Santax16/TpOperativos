#ifndef CPU_H
#define CPU_H

#include "utilsMemoria.h"

char* get_instruction(int pid, int pc);
void* handle_package_cpu();

#endif // CPU_H