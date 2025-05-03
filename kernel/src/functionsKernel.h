#include <stdio.h>
#include <stdlib.h>
#include <commons/config.h>
#include <sys/socket.h>
#include <commons/config.h>
#include <utils/log.h>
#include <netdb.h>
#include <sys/types.h>
#include <utilsKernel/PCB.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

void read_configs_kernel(t_config * config);
int start_kernel_as_server(char * port);
int  connect_cpu_kernel(char *ip, char *port);
void connect_kernel_memory(char *ip, char *port);
int esperar_cliente(int socket_servidor);
t_status_process create_process(char pseudocode_file, int process_size);

