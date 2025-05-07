#include <utils/utilsServer.h>
#include <utils/utilsClient.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

t_log *logger;
t_config *config;
void wait_request_kernel();
void wait_request_cpu();
void read_configs_memory(t_config * config);
int start_memoria_as_server(char *port);
t_package* receive_package_kernel(int client_socket);
