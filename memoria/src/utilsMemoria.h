#include <utils/utilsServer.h>
#include <utilsMemoria/globalMemoria.h>
#include <utils/structsCpu.h>

typedef struct{
    int client_socket;
    ID module;
} t_client_info;

//struct para recibir instruccion 
typedef struct{
    int pid; 
    int **instrucion;
    int cant_instrucion;
    t_dictionary* page_table;
} t_process;

typedef struct{
    t_process *process;
    int cant_process;
    void* space_memory; 
}t_memory;

void start_semaphores_memory();
void wait_request_kernel(t_package *package);
void read_configs_memory(t_config * config);
int start_memoria_as_server(char *port);
void handle_package_cpu(void *socket);
