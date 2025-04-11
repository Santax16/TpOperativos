#include <stdio.h>
#include <stdlib.h>
#include <utils/log.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#ifndef PROTOCOLO_H
#define PROTOCOLO_H

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} op_code;

#endif




