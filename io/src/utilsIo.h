#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "utils/sockets.h"
#include <commons/log.h>
#include <commons/config.h>
#include <commons/string.h>
#include <commons/temporal.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

void read_configs_io(t_config * config);
void connect_io_kernel(char * ip, char *port);