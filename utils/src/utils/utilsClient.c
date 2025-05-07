#include "utilsClient.h"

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

//Creamos el logger para usar en los log_level_info
t_log* create_logger(char *path, char *process_name ){

  t_log *nuevo_logger = log_create(path, process_name, false, LOG_LEVEL_INFO);
    
	if (nuevo_logger == NULL)
    {
        perror("Hubo error a intentar inciar el logger");
        exit(EXIT_FAILURE);
    }
    return nuevo_logger;
}

//Serializamos el paquete [message_type][op_code][buffer_size][buffer_stream]
void *serialize_package(t_package *package, int bytes)
{
	int total_size = sizeof(message_type) + sizeof(op_code) + sizeof(int);
	if(package->message_type == PACKAGE)
		total_size += package->buffer->size;

	void *serialized_buffer = malloc(total_size);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(package->message_type), sizeof(message_type));
	offset += sizeof(message_type);

	memcpy(serialized_buffer + offset, &(package->op_code), sizeof(op_code));
	offset += sizeof(op_code);

	if(package->message_type == PACKAGE)
	{
		memcpy(serialized_buffer + offset, &(package->buffer->size), sizeof(int));
		offset += sizeof(int);
		memcpy(serialized_buffer + offset, package->buffer->stream, package->buffer->size);
	}
	
	else
	{
		int altBuffer = 0;
		memcpy(serialized_buffer + offset, &altBuffer, sizeof(int));
	}

	bytes = total_size;
	return serialized_buffer;
}

//Creo la conexion entre un servidor y un cliente
int create_conection(char* ip, char* port) {
    struct addrinfo hints, *servinfo;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    getaddrinfo(ip, port, &hints, &servinfo);

    int socket_cliente = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    if (socket_cliente == -1) return -1;

    if (connect(socket_cliente, servinfo->ai_addr, servinfo->ai_addrlen) == -1) return -1;

    freeaddrinfo(servinfo);
    return socket_cliente;
}
//Creamos el buffer y lo inicializamos
void create_buffer(t_package *package)
{
	package->buffer = malloc(sizeof(t_buffer));
	package->buffer->size = 0;
	package->buffer->stream = NULL;
}

//Creamos el paquete y lo inicializamos
t_package *create_package(message_type type, op_code op_code)
{
	t_package *package = malloc(sizeof(t_package));
	package->message_type = type;
	package->op_code = op_code;

	if(type == PACKAGE)
		create_buffer(package);
	else
		package->buffer = NULL;
	
	return package;
}

//Agregamos un valor al paquete
void add_to_package(t_package *package, void *value, int size)
{
	if (package->message_type != PACKAGE || package->buffer == NULL)
		return;
	
	package->buffer->stream = realloc(package->buffer->stream, package->buffer->size + size);
	memcpy(package->buffer->stream + package->buffer->size , value, size);
	package->buffer->size += size;
}

//Enviamos el paquete
void send_package(t_package *package, int client_socket)
{
	int bytes;
	void *to_send = serialize_package(package, &bytes);
	send(client_socket, to_send, bytes, 0);
	free(to_send);
}

//Eliminamos el paquete
void delete_package(t_package *package)
{
	if(package->message_type == PACKAGE && package->buffer != NULL)
	{
		free(package->buffer->stream);
		free(package->buffer);
	}
	free(package);
	return;
}

//Liberamos la conexion
void free_conection(int client_socket)
{
	close(client_socket);
}
