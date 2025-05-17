#include <stdlib.h>
#include <stdio.h>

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