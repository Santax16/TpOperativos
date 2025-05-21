#include "serializacion.h"

//[MSG_TYPE][OP_CODE][BUFFER_SIZE][BUFFER]
void *serialize_package(t_package *package)  {
    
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

//Funcion para deserializar el paquete
void *deserialize_package(t_package* package) {
    
    package = malloc(sizeof(t_package));
    int offset = 0;

    memcpy(&(package->message_type), package->buffer + offset, sizeof(package->message_type));
    offset += sizeof(package->message_type);

    memcpy(&(package->op_code), package->buffer + offset, sizeof(package->op_code));
    offset += sizeof(package->op_code);

    int buffer_size;
    memcpy(&buffer_size, package->buffer + offset, sizeof(package->buffer_size));
    offset += sizeof(int);

    if (package->message_type == PACKAGE && package->buffer_size > 0)
    {    
        if (package->op_code == INIT_PROCESS)
         package->buffer = deserialize_buffer_init_process(package->buffer);
        
         //package->buffer = malloc(sizeof(package->buffer));
        //package->buffer->size = package->buffer_size;
        //package->buffer = malloc(package->buffer_size);
        //memcpy(package->buffer, stream + offset, package->buffer_size);
    } 
    else 
    {
        package->buffer = NULL;
    }
    return package;
}


//SERIALIZACION Y DESERIALIZACION DEL BUFFER A MEMORIA ------------------------------------------------------------
t_buffer_init_process *serialize_buffer_init_process(t_buffer_init_process *buffer, int *bytes) {

	*bytes = sizeof(int) * 2;
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	memcpy(serialized_buffer + offset, &(buffer->size), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_init_process *deserialize_buffer_init_process(void* buffer) {
    
    t_buffer_init_process* deserialized_buffer = malloc(sizeof(t_buffer_init_process));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    memcpy(&(deserialized_buffer->size), buffer + offset, sizeof(int));

    return deserialized_buffer;
}


//SERIALIZACION Y DESERIALIZACION DEL BUFFER A CPU ------------------------------------------------------------
t_buffer_PID_PC_to_CPU *serialize_buffer_PID_PC_to_CPU(t_buffer_PID_PC_to_CPU *buffer, int *bytes) {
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