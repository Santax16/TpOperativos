#include <utils/utilsServer.h>
#include "kernel.h"
#include <utilsMemoria/globalMemoria.h>

void init_memory_list();
void start_semaphores_memory();
void wait_request_kernel(t_package *package);
void read_configs_memory(t_config * config);
t_process* process_id_search(int pid);
char* get_instruction(int pid, int pc);
int start_memoria_as_server(char *port);
void handle_package_cpu(void *socket);
