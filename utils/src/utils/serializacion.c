#include "serializacion.h"

t_package *serialize_package(t_buffer_init_process *init_buffer, int *bytes)
{
    int serialized_init_size;
    void *serialized_init = serialize_buffer_init_process(init_buffer, &serialized_init_size);

    t_buffer *buffer = malloc(sizeof(t_buffer));
    buffer->size = serialized_init_size;
    buffer->stream = serialized_init;

    t_package *package;
    package->message_type = PACKAGE;
    package->op_code = INIT_PROCESS;
    package->buffer = buffer;

    // Serializas el paquete completo
    int total_size = sizeof(message_type) + sizeof(op_code) + sizeof(int) + buffer->size;
    void *serialized_package = malloc(total_size);
    int offset = 0;

    memcpy(serialized_package + offset, &package->message_type, sizeof(message_type));
    offset += sizeof(message_type);

    memcpy(serialized_package + offset, &package->op_code, sizeof(op_code));
    offset += sizeof(op_code);

    memcpy(serialized_package + offset, &buffer->size, sizeof(int));
    offset += sizeof(int);

    memcpy(serialized_package + offset, buffer->stream, buffer->size);

    *bytes = total_size;

    // Liberamos el buffer auxiliar
    free(buffer->stream);
    free(buffer);

    return serialized_package;
}

//Funcion para deserializar el paquete [ message_type ][ op_code ][ buffer_size ][ buffer_stream ]
t_package * deserialize_package(void* stream) {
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
        memcpy(package->buffer->stream, stream + offset, buffer_size);
    } else {
        package->buffer = NULL;
    }

    return package;
}

/*
void *serialize_package(t_package *package, int *bytes){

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

	*bytes = total_size;
	return serialized_buffer;

}
*/

t_buffer_init_process *serialize_buffer_init_process(t_buffer_init_process *buffer, int *bytes)
{
	*bytes = sizeof(int) * 2;
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;
	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);
	memcpy(serialized_buffer + offset, &(buffer->size), sizeof(int));
	offset += sizeof(int);
	return serialized_buffer;
}

t_buffer_init_process* deserialize_buffer_init_process(void* buffer) {
    
    t_buffer_init_process* deserialized_buffer = malloc(sizeof(t_buffer_init_process));
    int offset = 0;
    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);
    memcpy(&(deserialized_buffer->size), buffer + offset, sizeof(int));
    return deserialized_buffer;
}