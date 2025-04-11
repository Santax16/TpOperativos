#ifndef UTILS_H_
#define UTILS_H_

#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<commons/log.h>
#include<commons/collections/list.h>
#include<assert.h>
#include<string.h>
#include <commons/config.h>

#define PUERTO "4444"

typedef enum
{
	MENSAJE,
	PAQUETE
}op_code1;

extern t_log* logger;

void read_configs_kernel(t_config * config);
t_log* create_logger(char *path, char *process_name );
int start_kernel_as_server(char * port);
int start_memoria_as_server(void);
int esperar_cliente(int socket_servidor);
int recibir_operacion(int);
void* recibir_buffer(int*, int);
void recibir_mensaje(int);
t_list* recibir_paquete(int);



#endif /* UTILS_H_ */
