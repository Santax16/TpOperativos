#include <stdio.h>
#include <stdlib.h>
#include <commons/config.h>
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include "../../utils/src/utils/sockets.h"        // tu función crear_conexion

#ifndef PROTOCOLO_H
#define PROTOCOLO_H

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    // HANDSHAKE_CONSOLA,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

typedef struct {
    int pid;
    int programcounter;
}pcb_t;

void execute_cycle(pcb_t* pcb, char ** instructions);

void read_configs_cpu (t_config * config);
void connect_cpu_memory(char *ip, char *port);
void connect_cpu_kernel(char *ip, char *port);

#endif