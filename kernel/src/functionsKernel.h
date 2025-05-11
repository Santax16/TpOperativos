
#include <utilsKernel/PCB.h>
#include <utils/utilsClient.h>

extern sem_t large_term_semaphore;

typedef enum {

    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

typedef struct {

    char* port;
    char* type; // "DISPATCH" o "INTERRUPT"
} server_args_t;

void read_configs_kernel(t_config * config);
//int start_kernel_as_server(server_args_t *args);
void *start_kernel_as_server(void *args);
int connect_cpu_kernel(char *ip, char *port);
void connect_kernel_memory(char *ip, char *port, t_package* package);
t_package * init_package_to_send(int pid, int size);

