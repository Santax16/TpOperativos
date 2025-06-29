#ifndef CPU_H
#define CPU_H

#include "utilsMemoria.h"

char* get_instruction(int pid, int pc);
void* handle_package_cpu(int *cpu_socket);
int frame_request(t_buffer_PID_PAGE_ENTRIES* data);

#endif // CPU_H