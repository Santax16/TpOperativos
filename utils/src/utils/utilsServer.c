#include "utilsServer.h"
#include "globalUtils.h"

t_log * loggerUtils;
// int receive_operation(int client_socket)
// {
// 	int code_op;
// 	if(recv(client_socket, &code_op, sizeof(int), MSG_WAITALL) > 0)
// 		return code_op;
// 	else
// 	{
// 		close(client_socket);
// 		return -1;
// 	}
// }

// void* receive_buffer(int* size, int client_socket)
// {
// 	void * buffer;
// 	recv(client_socket, size, sizeof(int), MSG_WAITALL);
// 	buffer = malloc(*size);
// 	recv(client_socket, buffer, *size, MSG_WAITALL);

// 	return buffer;
// }

// void receive_message(int client_socket)
// {
// 	int size;
// 	char* buffer = receive_buffer(&size, client_socket);
// 	log_info(loggerUtils, "Me llego el mensaje %s", buffer);
// 	free(buffer);
// }

int start_server(char *port, t_log *logger) {
    int memory_socket;

    struct addrinfo hints, *servinfo;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &servinfo);

    // Creamos el socket de escucha del servidor
    memory_socket = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);

    // Asociamos el socket a un puerto
    bind(memory_socket, servinfo->ai_addr, servinfo->ai_addrlen);

    // Escuchamos las conexiones entrantes
    int ret = listen(memory_socket, SOMAXCONN);
    if (ret == -1) {
        log_error(logger, "Error al escuchar las conexiones entrantes");
    }

    freeaddrinfo(servinfo);

    return memory_socket;
}

t_package *receive_package(int socket)
{ 
  t_package* package = malloc(sizeof(t_package));
  loggerUtils = log_create("kernel.log","kernel",1,LOG_LEVEL_INFO);

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  log_info(loggerUtils, "Recibido paquete - messagetype: %d\n", package->message_type);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL);

  return package;
}
