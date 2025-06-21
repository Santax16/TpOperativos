#ifndef CPU_H
#define CPU_H

#include "utilsMemoria.h"

char* get_instruction(int pid, int pc);
void* handle_package_cpu(void *socket);

#endif // CPU_H