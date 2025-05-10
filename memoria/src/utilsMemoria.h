#include <utils/utilsServer.h>
#include <utils/utilsClient.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

t_config* configMemoria;
t_logger* loggerMemoria;

void wait_request_kernel(t_package *package);
void wait_request_cpu(t_package *package);
void read_configs_memory(t_config * config);
int start_memoria_as_server(char *port);
t_package* receive_package_kernel(int client_socket);
