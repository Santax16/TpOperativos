#include "utilsClient.h"
#include <utils/functions.h>

//CONFIG_CPU
char * ip_memoria; 
char * puerto_memoria;
char * ip_kernel;
char * puerto_kernel_dispatch;
char * puerto_kernel_interrupt;
char * entradas_TLB;
char * reemplazo_TLB;
char * entradas_cache;
char * reemplazo_cache;
char * retardo_cache;
char * log_level;

t_config *iniciar_config(char *path)
{
    t_config *nuevo_config = config_create(path);
    if (nuevo_config == NULL)
    {
        perror("Hubo error a intentar inciar la configuracion");
        exit(EXIT_FAILURE);
    }
    return nuevo_config;
}

void read_configs_cpu(t_config * config){

ip_memoria = config_get_string_value(config, "IP_MEMORIA");
puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
ip_kernel = config_get_string_value(config, "IP_KERNEL");
puerto_kernel_dispatch = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
puerto_kernel_interrupt = config_get_string_value(config, "PUERTO_KERNEL_INTERRUPT");
entradas_TLB = config_get_string_value(config, "ENTRADAS_TLB");
reemplazo_TLB = config_get_string_value(config, "REEMPLAZO_TLB");
entradas_cache = config_get_string_value(config, "ENTRADAS_CACHE");
reemplazo_cache = config_get_string_value(config, "REEMPLAZO_CACHE");
retardo_cache = config_get_string_value(config, "RETARDO_CACHE");
log_level = config_get_string_value(config, "LOG_LEVEL");
}

t_log* create_logger(char *path, char *process_name ){

  t_log *nuevo_logger = log_create(path, process_name, false, LOG_LEVEL_INFO);
    
	if (nuevo_logger == NULL)
    {
        perror("Hubo error a intentar inciar el logger");
        exit(EXIT_FAILURE);
    }
    return nuevo_logger;
}


void connect_cpu_memory(void){

t_log * logger = create_logger("memoria.log", "memoria");
t_config * config = iniciar_config("cpu.config");
    read_configs_cpu(config);

    int socket_memoria = crear_conexion(ip_memoria , "8003");

    if (socket_memoria == -1) {
       log_info(logger, "No se pudo conectar a Memoria\n");
        return 1;
    }
    op_code1 handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(op_code1), 0);

    log_info(logger, "Handshake CPU enviado a Memoria\n");

    close(socket_memoria);
    return 0;
}

void connect_cpu_kernel(void){

t_log * logger = create_logger("kernel.log", "Kernel");
t_config * config = iniciar_config("cpu.config");
    read_configs_cpu(config);

    int socket_kernel = crear_conexion(ip_kernel , "8002");

    if (socket_kernel == -1) {
       log_info(logger, "No se pudo conectar al Kernel\n");
        return 1;
    }

    op_code1 handshake = HANDSHAKE_CPU;
    send(socket_kernel, &handshake, sizeof(op_code1), 0);

    log_info(logger, "Handshake CPU enviado al Kernel\n");

    close(socket_kernel);
    return 0;

}

void *serializar_paquete(t_paquete *paquete, int bytes)
{
	void *magic = malloc(bytes);
	int desplazamiento = 0;

	memcpy(magic + desplazamiento, &(paquete->codigo_operacion), sizeof(int));
	desplazamiento += sizeof(int);
	memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(int));
	desplazamiento += sizeof(int);
	memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
	desplazamiento += paquete->buffer->size;

	return magic;
}

int crear_conexion(char *ip, char *puerto)
{
	struct addrinfo hints;
	struct addrinfo *server_info;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	getaddrinfo(ip, puerto, &hints, &server_info);

	// Ahora vamos a crear el socket.
	int fd_conexion = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

	// Ahora que tenemos el socket, vamos a conectarlo
	connect(fd_conexion, server_info->ai_addr, server_info->ai_addrlen);


	return fd_conexion;
}

void enviar_mensaje(char *mensaje, int socket_cliente)
{
	t_paquete *paquete = malloc(sizeof(t_paquete));

	paquete->codigo_operacion = MENSAJE;
	paquete->buffer = malloc(sizeof(t_buffer));
	paquete->buffer->size = strlen(mensaje) + 1;
	paquete->buffer->stream = malloc(paquete->buffer->size);
	memcpy(paquete->buffer->stream, mensaje, paquete->buffer->size);

	int bytes = paquete->buffer->size + 2 * sizeof(int);

	void *a_enviar = serializar_paquete(paquete, bytes);

	send(socket_cliente, a_enviar, bytes, 0);

	free(a_enviar);
	eliminar_paquete(paquete);
}

void crear_buffer(t_paquete *paquete)
{
	paquete->buffer = malloc(sizeof(t_buffer));
	paquete->buffer->size = 0;
	paquete->buffer->stream = NULL;
}

t_paquete *crear_paquete(void)
{
	t_paquete *paquete = malloc(sizeof(t_paquete));
	paquete->codigo_operacion = PAQUETE;
	crear_buffer(paquete);
	return paquete;
}

void agregar_a_paquete(t_paquete *paquete, void *valor, int tamanio)
{
	paquete->buffer->stream = realloc(paquete->buffer->stream, paquete->buffer->size + tamanio + sizeof(int));

	memcpy(paquete->buffer->stream + paquete->buffer->size, &tamanio, sizeof(int));
	memcpy(paquete->buffer->stream + paquete->buffer->size + sizeof(int), valor, tamanio);

	paquete->buffer->size += tamanio + sizeof(int);
}

void enviar_paquete(t_paquete *paquete, int socket_cliente)
{
	int bytes = paquete->buffer->size + 2 * sizeof(int);
	void *a_enviar = serializar_paquete(paquete, bytes);

	send(socket_cliente, a_enviar, bytes, 0);

	free(a_enviar);
}

void eliminar_paquete(t_paquete *paquete)
{
	free(paquete->buffer->stream);
	free(paquete->buffer);
	free(paquete);
}

void liberar_conexion(int socket_cliente)
{
	close(socket_cliente);
}
