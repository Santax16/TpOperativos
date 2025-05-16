#include <utils/utilsServer.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

/*
typedef struct {
    int pid; 
    char **instructions; 
    int amount_instructions;
} t_process; 

typedef struct{
    void *memory;
} t_memory; 

*/



void wait_request_kernel(t_package *package);
//void wait_request_cpu(t_package *package);
void read_configs_memory(t_config * config);
int start_memoria_as_server(char *port);
void read_init_package_kernel(t_package *package);
void * handle_package_memory (void* socket);
