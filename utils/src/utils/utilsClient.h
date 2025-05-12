#ifndef UTILS_H_
#define UTILS_H_

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <commons/string.h>    
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <semaphore.h>
#include <pthread.h>
#include <netdb.h>
#include "serializacion.h"


t_config *iniciar_config(char *path);
t_log* create_logger(char *path, char *process_name );
int create_conection(char* ip, char* port);
void create_buffer(t_package* package);
t_package* create_package(t_message_type message_type, t_op_code op_code);
void add_to_package(t_package* package, void* value, int size);
void send_package(t_package* package, int client_socket);
void delete_package(t_package* package);
void free_conection(int client_socket);

#endif /* UTILS_H_ */
