#include "utilsServer.h"

t_log* loggerUtils;

int receive_operation(int client_socket)
{
	int code_op;
	if(recv(client_socket, &code_op, sizeof(int), MSG_WAITALL) > 0)
		return code_op;
	else
	{
		close(client_socket);
		return -1;
	}
}

void* receive_buffer(int* size, int client_socket)
{
	void * buffer;
	recv(client_socket, size, sizeof(int), MSG_WAITALL);
	buffer = malloc(*size);
	recv(client_socket, buffer, *size, MSG_WAITALL);

	return buffer;
}

void receive_message(int client_socket)
{
	int size;
	char* buffer = receive_buffer(&size, client_socket);
	log_info(loggerUtils, "Me llego el mensaje %s", buffer);
	free(buffer);
}

t_package *receive_package(int socket)
{ 
  t_package* package = malloc(sizeof(t_package));

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  printf("Recibido paquete de KERNEL - messagetype: %d\n", package->message_type);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  //recv(socket, &(package->buffer), package->buffer_size, MSG_WAITALL); // CON &
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL); // SIN &

  return package;
}





/*
t_package *receive_package(int socket)
{
  t_package* package = malloc(sizeof(t_package));

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  printf("Recibido paquete de KERNEL - messagetype: %d\n", package->message_type);

  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  //recv(socket, &(package->buffer), package->buffer_size, MSG_WAITALL); // CON &
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL); // SIN &

  return package;
}
*/