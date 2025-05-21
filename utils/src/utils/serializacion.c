#include "serializacion.h"

//SERIALIZACION Y DESERIALIZACION DEL PAQUETE
//[MSG_TYPE][OP_CODE][BUFFER_SIZE][BUFFER]
void *serialize_package(t_package *package) {
    
    // Serializas el paquete completo
    int total_size = sizeof(package->message_type) + sizeof(package->op_code) + sizeof(package->buffer_size) + package->buffer_size;
    void *serialized_package = malloc(total_size);
    int offset = 0;

    memcpy(serialized_package + offset, &package->message_type, sizeof(package->message_type));
    offset += sizeof(package->message_type);

    memcpy(serialized_package + offset, &package->op_code, sizeof(package->op_code));
    offset += sizeof(package->op_code);

    memcpy(serialized_package + offset, &package->buffer_size, sizeof(package->buffer_size));
    offset += sizeof(package->buffer_size);

    memcpy(serialized_package + offset, package->buffer, package->buffer_size);

    return serialized_package;
}

<<<<<<< HEAD
/*
t_package *deserialize_package(void* serialized_package) {

    t_package *package = malloc(sizeof(t_package));
    int offset = 0;

    memcpy(&(package->message_type), serialized_package + offset, sizeof(package->message_type));
    offset += sizeof(package->message_type);

    memcpy(&(package->op_code), serialized_package + offset, sizeof(package->op_code));
    offset += sizeof(package->op_code);

    memcpy(&(package->buffer_size), serialized_package + offset, sizeof(package->buffer_size));
    offset += sizeof(int);

    package->buffer = malloc(package->buffer_size);
    memcpy(package->buffer, serialized_package + offset, package->buffer_size);
    offset += package->buffer_size;

    return package;
}
*/

=======
>>>>>>> ccb9458 (Arreglo Conexion)
//SERIALIZACION Y DESERIALIZACION DE LOS BUFFERS
void *serialize_buffer_PID_SIZE_to_MEMORY(t_buffer_PID_SIZE_to_MEMORY *buffer, int *bytes) {

	*bytes = sizeof(int) * 2;
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, &(buffer->size), sizeof(int));
	offset += sizeof(int);

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_SIZE_to_MEMORY *deserialize_buffer_PID_SIZE_to_MEMORY(void* buffer) {
    
    t_buffer_PID_SIZE_to_MEMORY* deserialized_buffer = malloc(sizeof(t_buffer_PID_SIZE_to_MEMORY));
    int offset = 0;

    memcpy(&(deserialized_buffer->size), buffer + offset, sizeof(int));
    offset += sizeof(int);

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}

void *serialize_buffer_PID_PC_to_CPU(t_buffer_PID_PC_to_CPU *buffer, int *bytes) {
	*bytes = sizeof(int) + sizeof(uint32_t);
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	memcpy(serialized_buffer + offset, &(buffer->PC), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_PC_to_CPU *deserialize_buffer_PID_PC_to_CPU(void* buffer) {
    
    t_buffer_PID_PC_to_CPU* deserialized_buffer = malloc(sizeof(t_buffer_PID_PC_to_CPU));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    memcpy(&(deserialized_buffer->PC), buffer + offset, sizeof(uint32_t));

    return deserialized_buffer;
}