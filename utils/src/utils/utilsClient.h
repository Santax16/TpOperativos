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
#include <pthread.h>
#include <netdb.h>

typedef enum
{
	MESSAGE,
	PACKAGE
} message_type;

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

typedef struct{

int size;
int PID;

}t_buffer_init_process;

typedef struct
{
	message_type message_type;
	op_code op_code;
	t_buffer* buffer;
} t_package;


t_config *iniciar_config(char *path);
t_log* create_logger(char *path, char *process_name );
int create_conection(char* ip, char* port);
void create_buffer(t_package* package);
t_package* create_package(message_type message_type, op_code op_code);
void add_to_package(t_package* package, void* value, int size);
void send_package(t_package* package, int client_socket);
void delete_package(t_package* package);
void free_conection(int client_socket);

#endif /* UTILS_H_ */
