#include <stdio.h>
#include <stdlib.h>
#include <commons/config.h>
#include <sys/socket.h>
#include <utils/log.h>
#include <netdb.h>
#include <sys/types.h>
#include <utilsKernel/PCB.h>
#include <utilsKernel/planificacion.h>
#include <utils/utilsClient.h>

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
int start_kernel_as_server(server_args_t *args);
int  connect_cpu_kernel(char *ip, char *port);
void connect_kernel_memory(char *ip, char *port, int pid, int size, t_package* package);
int esperar_cliente(int socket_servidor);
t_package * package_to_send(int pid, int size);

