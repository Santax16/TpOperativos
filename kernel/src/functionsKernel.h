#include <utilsKernel/PCB.h>
#include <utils/utilsClient.h>

void read_configs_kernel(t_config * config);
void *start_kernel_as_server(void *args);
int connect_cpu_kernel(char *ip, char *port);
void connect_kernel_memory(char *ip, char *port, t_package* package);
t_package * init_package_to_send(int pid, int size);

