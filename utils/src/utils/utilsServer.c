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

t_list* receive_package(int client_socket)
{
	int size;
	int displacement = 0;
	void * buffer;
	t_list* values = list_create();
	int size1;

	buffer = receive_buffer(&size, client_socket);
	while(displacement < size)
	{
		memcpy(&size1, buffer + displacement, sizeof(int));
		displacement+=sizeof(int);
		char* value = malloc(size1);
		memcpy(value, buffer+displacement, size1);
		displacement+=size1;
		list_add(values, value);
	}
	free(buffer);
	return values;
}

t_package *receive_package(int socket)
{
  t_package* package = malloc(sizeof(t_package));
  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->size_buffer), sizeof(int), MSG_WAITALL);
  package->buffer = malloc(size_buffer);
  recv(socket, &(package->buffer), size_buffer, MSG_WAITALL); // hace que espere activamente

  return package;
}
