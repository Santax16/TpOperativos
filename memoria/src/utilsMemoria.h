#include <stdio.h>
#include <stdlib.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <commons/string.h>    
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include "utils/sockets.h"  
#include <netdb.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

typedef struct {
    
} 

int start_memoria_as_server(char *port);
void read_configs_memory(t_config * config);

