#include <utils/utilsServer.h>
#include <utilsMemoria/globalMemoria.h>
#include <utils/structsCpu.h>

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket);
void *handle_package_memory (void * socket);
char* jump_line(char* line);
char** read_path(const char *path_file, int* num_lines)
void read_instrucion(char* path, int pid);