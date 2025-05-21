#include <utils/utilsServer.h>
#include <utils/semaforos.h>
#include <utilsMemoria/globalMemoria.h>

typedef struct{
    int client_socket;
    ID module;
} t_client_info;

typdef struct{
    
}t


void start_semaphores_memory();
void wait_request_kernel(t_package *package);
//void wait_request_cpu(t_package *package);
void read_configs_memory(t_config * config);
int start_memoria_as_server(char *port);
void read_init_package_kernel(t_package *package,int socket);
void * handle_package_memory (void* socket);
