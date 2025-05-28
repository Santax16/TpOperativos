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

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-----------------SERIALIZACION Y DESERIALIZACION DE LOS BUFFERS----------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------

void *serialize_buffer_PID_SIZE_to_MEMORY(t_buffer_PID_SIZE_to_MEMORY *buffer, int *bytes) {

    int size_path = strlen(buffer->path_file) + 1;
	*bytes = sizeof(int) * 2 + size_path;
    
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, &(buffer->size), sizeof(int));
	offset += sizeof(int);

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

    memcpy(serialized_buffer + offset, buffer->path_file, size_path);
	offset += size_path;

	return serialized_buffer;
}

t_buffer_PID_SIZE_to_MEMORY *deserialize_buffer_PID_SIZE_to_MEMORY(void* buffer) {
    
    t_buffer_PID_SIZE_to_MEMORY* deserialized_buffer = malloc(sizeof(t_buffer_PID_SIZE_to_MEMORY));
    int offset = 0;

    memcpy(&(deserialized_buffer->size), buffer + offset, sizeof(int));
    offset += sizeof(int);

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    deserialized_buffer->path_file = strdup(buffer + offset);

    return deserialized_buffer;
}

//--------------------------------------------------------------------------------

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

//--------------------------------------------------------------------------------

void *serialize_buffer_PID_to_MEMORY_FINALIZE_PROC(t_buffer_PID_to_MEMORY_FINALIZE_PROC *buffer, int *bytes) {

	*bytes = sizeof(int);
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_to_MEMORY_FINALIZE_PROC *deserialize_buffer_PID_to_MEMORY_FINALIZE_PROC(void* buffer) {
    
    t_buffer_PID_to_MEMORY_FINALIZE_PROC* deserialized_buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_FINALIZE_PROC));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}