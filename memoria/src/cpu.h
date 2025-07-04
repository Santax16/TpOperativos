#ifndef CPU_H
#define CPU_H

#include "utilsMemoria.h"

char* get_instruction(int pid, int pc);
void* handle_package_cpu(int *cpu_socket);
int frame_request_to_logical_address(t_buffer_PID_PAGE_ENTRIES * buffer);
void* get_memory_value(u_int32_t address, int pid, int size);

#endif // CPU_H