#include "utilsServer.h"

t_log* logger;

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
	log_info(logger, "Me llego el mensaje %s", buffer);
	free(buffer);
}

t_list* receive_package(int socket_cliente)
{
	int size;
	int displacement = 0;
	void * buffer;
	t_list* values = list_create();
	int size1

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

//Funcion para deserializar el paquete [ message_type ][ op_code ][ buffer_size ][ buffer_stream ]
t_package* deserialize_package(void* stream) {
    t_package* package = malloc(sizeof(t_package));
    int offset = 0;

    memcpy(&(package->message_type), stream + offset, sizeof(message_type));
    offset += sizeof(message_type);

    memcpy(&(package->op_code), stream + offset, sizeof(op_code));
    offset += sizeof(op_code);

    int buffer_size;
    memcpy(&buffer_size, stream + offset, sizeof(int));
    offset += sizeof(int);

    if (package->message_type == PACKAGE && buffer_size > 0) {
        package->buffer = malloc(sizeof(t_buffer));
        package->buffer->size = buffer_size;
        package->buffer->stream = malloc(buffer_size);
        memcpy(paquete->buffer->stream, stream + offset, buffer_size);
    } else {
        package->buffer = NULL;
    }

    return package;
}

/* ESTA ERA LA OPCION INICIAL
bool deserialize_INIT_PROCESS(void* stream, int socket_kernel) {
    t_package* paquete = deserializar_paquete(stream);

    if (paquete->op_code != INIT_PROCESO) {
        printf("⚠️  No se recibió un INIT_PROCESO.\n");
        eliminar_paquete(paquete);
        return false;
    }

    int pid, tamanio;
    memcpy(&pid, paquete->buffer->stream, sizeof(int));
    memcpy(&tamanio, paquete->buffer->stream + sizeof(int), sizeof(int));

    printf("📦 Memoria recibió INIT_PROCESO - PID=%d, Tamaño=%d\n", pid, tamanio);

    // Acá va tu lógica real: ¿hay suficiente espacio?
    bool puedo_inicializar = true; // placeholder

    responder_a_kernel(socket_kernel, puedo_inicializar);

    eliminar_paquete(paquete);
    return puedo_inicializar;
}
*/


/* ESTA SERIA LA ADAPTACION QUE ME RECOMENDO 
bool handle_INIT_PROCESS(t_package* paquete, int socket_kernel) {
    if (paquete->op_code != INIT_PROCESO) {
        printf("⚠️  No se recibió un INIT_PROCESO. Código: %d\n", paquete->op_code);
        return false;
    }

    int pid, tamanio;
    memcpy(&pid, paquete->buffer->stream, sizeof(int));
    memcpy(&tamanio, paquete->buffer->stream + sizeof(int), sizeof(int));

    printf("📥 Memoria recibió INIT_PROCESO - PID=%d, Tamaño=%d\n", pid, tamanio);

    // TODO: reemplazar con validación real de disponibilidad de memoria
    bool puedo_inicializar = true;

    responder_a_kernel(socket_kernel, puedo_inicializar);
    return puedo_inicializar;
}

*/