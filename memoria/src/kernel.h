#ifndef KERNEL_H
#define KERNEL_H

#include <utils/utilsServer.h>
#include <utils/structsCpu.h>
#include <utilsMemoria/globalMemoria.h>

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket);
void *handle_package_kernel ();
char* jump_line(char* line);
char** read_path(const char* path_file, int* num_lines);
void finalize_process(t_process* process);
void read_instruction(char* path, int pid);

#endif // KERNEL_H