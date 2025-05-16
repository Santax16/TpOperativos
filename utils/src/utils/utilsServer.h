#ifndef UTILS_H_
#define UTILS_H_

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <commons/string.h>  
#include <commons/memory.h>  
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>
#include <pthread.h>
#include <netdb.h>
#include "serializacion.h"

#define PUERTO "4444"

typedef enum {

    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

int receive_operation(int client_socket);
void* receive_buffer(int* size, int client_socket);
void receive_message(int client_socket);
t_package *receive_package(int socket);

#endif /* UTILS_H_ */
