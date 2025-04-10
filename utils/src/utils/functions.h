#ifndef UTILS_H_
#define UTILS_H_
#ifndef CONFIG_GLOBAL_H
#define CONFIG_GLOBAL_H

#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
#include<unistd.h>
#include<commons/collections/list.h>
#include<assert.h>
#include<sys/socket.h>
#include<netdb.h>
#include<string.h>
#include<utils/log.h>
#include <utils/constants.h>
#include <commons/config.h>

#define PORT "4444"

//Utils of the Server

typedef enum
{
	MESSAGE,
	PACKAGE
}op_code;

extern t_log* logger;
extern t_config* config;

void* recive_buffer(int*, int);
int start_server(char *port, t_log *logger);
Handshake wait_client(int socket_servidor, t_log *logger);
t_list* recive_package(int);
void recive_message(int);
int recive_operation(int);

//Utils of the Client
typedef struct
{
	int size;
	void* stream;
} t_buffer;

typedef struct
{
	op_code code_operation;
	t_buffer* buffer;
} t_package;



int create_conexion(char* ip, char* port);
void send_message(char* message, int socket_client);
t_package* create_package(void);
void agregate_to_package(t_package* package, void* value, int tamanio);
void send_package(t_package* package, int socket_client);
void release_conexion(int socket_client);
void delete_package(t_package* package);
t_log *start_logger_kernel(char *path, char *process_name);
t_config *start_config(char *path);
int handshakeWITHconnection(char *ip, char *port, ID module, char *dest, t_log *logger);




#endif /* UTILS_H_ */
#endif /* CONFIG_GLOBAL_H_ */
