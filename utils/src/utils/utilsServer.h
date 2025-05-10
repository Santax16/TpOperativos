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
#include <assert.h>
#include <pthread.h>
#include <netdb.h>

#define PUERTO "4444"

typedef enum
{
	INIT_PROCESS,
	INIT_OK,
	INIT_FAIL,
	SUSPEND_PROCESS,
	FINALIZE_PROCESS
} op_code;

typedef struct
{
	int size;
	void* stream;
} t_buffer;

typedef enum
{
	MESSAGE,
	PACKAGE
} message_type;

typedef struct
{
	message_type message_type;
	op_code op_code;
	t_buffer* buffer;
} t_package;

typedef struct
{
	int PID
	int size;
} t_buffer_init_process;

int receive_operation(int client_socket);
void* receive_buffer(int* size, int client_socket);
void receive_message(int client_socket);
t_list* receive_package(int socket_cliente);
t_package* deserialize_package(void* stream);

#endif /* UTILS_H_ */
