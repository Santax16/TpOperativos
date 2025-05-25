#ifndef UTILS_H_
#define UTILS_H_

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <commons/collections/dictionary.h>
#include <commons/string.h>
#include <commons/memory.h>  
#include <commons/log.h>
#include <sys/socket.h>
#include <unistd.h>
#include <semaphore.h>
#include <assert.h>
#include <pthread.h>
#include <netdb.h>
#include <netinet/in.h>
#include "serializacion.h"
#include "structsKernel.h"

// int receive_operation(int client_socket);
// void* receive_buffer(int* size, int client_socket);
// void receive_message(int client_socket);
t_package *receive_package(int socket);

#endif /* UTILS_H_ */
