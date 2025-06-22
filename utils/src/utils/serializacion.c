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

//------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA KERNEL A MEMORIA CON PID, TAMAÑO DEL PROCESO Y PATH PARA INICIALIZAR
//------------------------------------------------------------------------------------------------------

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

//-----------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA KERNEL A CPU CON PID Y PC
//-----------------------------------------------------------------------------------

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

//-------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA KERNEL A MEMORIA CON PID DEL PROCESO A FINALIZAR
//-------------------------------------------------------------------------------------------------------------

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

//--------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA CPU A KERNEL CON TAMAÑO DEL PROCESO Y FILE PATH PARA INICIALIZAR UN PROCESO
//--------------------------------------------------------------------------------------------------------------

void *serialize_buffer_SIZE_PATH_to_KERNEL_INIT_PROC(t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *buffer, int *bytes) {

    int size_path = strlen(buffer->path_file) + 1;
	*bytes = sizeof(int) + size_path;
    
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, &(buffer->size), sizeof(int));
	offset += sizeof(int);

    memcpy(serialized_buffer + offset, buffer->path_file, size_path);
	offset += size_path;

	return serialized_buffer;
}

t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC *deserialize_buffer_SIZE_PATH_to_KERNEL_INIT_PROC(void* buffer) {
    
    t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC* deserialized_buffer = malloc(sizeof(t_buffer_SIZE_PATH_to_KERNEL_INIT_PROC));
    int offset = 0;

    memcpy(&(deserialized_buffer->size), buffer + offset, sizeof(int));
    offset += sizeof(int);

    deserialized_buffer->path_file = strdup(buffer + offset);

    return deserialized_buffer;
}

//-------------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA KERNEL A MEMORIA CON PID PARA DUMP MEMORY
//---------------------------------------------------------------------------------------------------------------------

void *serialize_buffer_PID_to_MEMORY_DUMP_MEMORY(t_buffer_PID_to_MEMORY_DUMP_MEMORY *buffer, int *bytes) {

	*bytes = sizeof(int);
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_to_MEMORY_DUMP_MEMORY *deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(void* buffer) {
    
    t_buffer_PID_to_MEMORY_DUMP_MEMORY* deserialized_buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_DUMP_MEMORY));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}

//---------------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA CPU A KERNEL CON IO NAME Y TIME MS PARA SYSCALL IO
//---------------------------------------------------------------------------------------------------------------------

void *serialize_buffer_IO_NAME_TIME_MS_SYSCALL_IO(t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *buffer, int *bytes) {

	*bytes = sizeof(int) + sizeof(int);
    
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

    memcpy(serialized_buffer + offset, &(buffer->time_ms), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *deserialize_buffer_IO_NAME_TIME_MS_SYSCALL_IO(void* buffer) {
    
    t_buffer_IO_NAME_TIME_MS_SYSCALL_IO* deserialized_buffer = malloc(sizeof(t_buffer_IO_NAME_TIME_MS_SYSCALL_IO));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    memcpy(&(deserialized_buffer->time_ms), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}

//------------------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA MEMORIA A CPU CON CHAR* PARA MANDAR INSTRUCCIONES
//------------------------------------------------------------------------------------------------------------------------

void *serialize_buffer_INSTRUCTION_to_CPU(t_buffer_INSTRUCTION_to_CPU *buffer, int *bytes) {

    int size_instruction = strlen(buffer->instruction) + 1;
	*bytes = size_instruction;
    
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, buffer->instruction, size_instruction);
	offset += size_instruction;

	return serialized_buffer;
}

t_buffer_INSTRUCTION_to_CPU *deserialize_buffer_INSTRUCTION_to_CPU(void* buffer) {
    
    t_buffer_INSTRUCTION_to_CPU* deserialized_buffer = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
    int offset = 0;

    deserialized_buffer->instruction = strdup(buffer + offset);

    return deserialized_buffer;
}


//-------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA KERNEL A CPU CON PID DEL PROCESO QUE VA A INTERRUMPIRSE
//-------------------------------------------------------------------------------------------------------------

void *serialize_buffer_PID_to_CPU_INTERRUPT_PROC(t_buffer_PID_to_CPU_INTERRUPT_PROC *buffer, int *bytes) {

	*bytes = sizeof(int);
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_to_CPU_INTERRUPT_PROC *deserialize_buffer_PID_to_CPU_INTERRUPT_PROC(void* buffer) {
    
    t_buffer_PID_to_CPU_INTERRUPT_PROC* deserialized_buffer = malloc(sizeof(t_buffer_PID_to_CPU_INTERRUPT_PROC));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}

//------------------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA CPU A KERNEL CON LA SYSCALL DE IO
//------------------------------------------------------------------------------------------------------------------------

void *serialize_buffer_DEVICE_TIME_kernel(t_buffer_DEVICE_TIME_kernel *buffer, int *bytes) {

    int size_name = strlen(buffer->io_name) + 1;
	*bytes = size_name + sizeof(int);
    
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

    memcpy(serialized_buffer + offset, &(buffer->time_ms), sizeof(int));
	offset += sizeof(int);

    memcpy(serialized_buffer + offset, buffer->io_name, size_name);
	offset += size_name;

	return serialized_buffer;
}

t_buffer_DEVICE_TIME_kernel *deserialize_buffer_DEVICE_TIME_kernel(void* buffer) {
    
    t_buffer_DEVICE_TIME_kernel* deserialized_buffer = malloc(sizeof(t_buffer_DEVICE_TIME_kernel));
    int offset = 0;

    memcpy(&(deserialized_buffer->time_ms), buffer + offset, sizeof(int));
    offset += sizeof(int);

    deserialized_buffer->io_name = strdup(buffer + offset);

    return deserialized_buffer;
}

//-------------------------------------------------------------------------------------------------------------------
// BUFFER PARA EL PAQUETE QUE ENVIA IO A KERNEL CON EL PID
//---------------------------------------------------------------------------------------------------------------------

void *serialize_buffer_PID_to_kernel_io(t_buffer_PID_to_kernel_io *buffer, int *bytes) {

	*bytes = sizeof(int);
	void *serialized_buffer = malloc(*bytes);
	int offset = 0;

	memcpy(serialized_buffer + offset, &(buffer->PID), sizeof(int));
	offset += sizeof(int);

	return serialized_buffer;
}

t_buffer_PID_to_kernel_io *deserialize_buffer_PID_to_kernel_io(void* buffer) {
    
    t_buffer_PID_to_kernel_io* deserialized_buffer = malloc(sizeof(t_buffer_PID_to_MEMORY_DUMP_MEMORY));
    int offset = 0;

    memcpy(&(deserialized_buffer->PID), buffer + offset, sizeof(int));
    offset += sizeof(int);

    return deserialized_buffer;
}


