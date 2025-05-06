#ifndef UTILS_H_
#define UTILS_H_

#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netdb.h>
#include<string.h>
#include<commons/log.h>
#include<commons/config.h>

typedef enum
{
	MENSAJE,
	PAQUETE
} op_code1;

typedef struct
{
	int size;
	void* stream;
} t_buffer;

typedef struct
{
	op_code1 codigo_operacion;
	t_buffer* buffer;
} t_package;


t_config *iniciar_config(char *path);
void read_configs_cpu(t_config * config);
void connect_cpu_kernel(void);
void connect_cpu_memory(void);
t_log* create_logger(char *path, char *process_name );
void *serialize_package(t_package *package, int bytes);
int create_conection(char* ip, char* puerto);
void enviar_mensaje(char* mensaje, int socket_cliente);
void crear_buffer(t_paquete *paquete);
t_package* crear_paquete(void);
void agregar_a_paquete(t_paquete* paquete, void* valor, int tamanio);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void eliminar_paquete(t_paquete* paquete);
void liberar_conexion(int socket_cliente);

#endif /* UTILS_H_ */
