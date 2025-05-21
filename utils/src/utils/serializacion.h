#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <commons/string.h>    
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netdb.h>

//Tipo de Paquete
typedef enum {
	MESSAGE,
	PACKAGE
} t_message_type;
typedef enum {
	//OP CODE KERNEL A MEMORIA
<<<<<<< HEAD
	INIT_PROCESS,
=======
	INIT_PROCESS = 1,
>>>>>>> ccb9458 (Arreglo Conexion)
	INIT_OK,
	INIT_FAIL,
	SUSPEND_PROCESS,
	FINALIZE_PROCESS,

    //OP CODE KERNEL A CPU
	EXEC_PROC, 
	EXEC_OK,
	EXEC_REPL
} t_op_code;

typedef struct{
	t_message_type message_type;
	t_op_code op_code;
	int buffer_size;
    void* buffer;
} t_package;

typedef struct{
	uint32_t PC;
	int PID;
} t_buffer_PID_PC_to_CPU;
typedef struct{
	int size;
	int PID;
} t_buffer_PID_SIZE_to_MEMORY;

//SERIALIZACION Y DESERIALIZACION DE PAQUETES
void *serialize_package(t_package *package);
//t_package *deserialize_package(void* package);

//SERIALIZACION Y DESEREALIZACION DE BUFFERS
void *serialize_buffer_PID_SIZE_to_MEMORY(t_buffer_PID_SIZE_to_MEMORY *buffer, int *bytes);
t_buffer_PID_SIZE_to_MEMORY *deserialize_buffer_PID_SIZE_to_MEMORY(void* buffer);

void *serialize_buffer_PID_PC_to_CPU(t_buffer_PID_PC_to_CPU *buffer, int *bytes);
t_buffer_PID_PC_to_CPU *deserialize_buffer_PID_PC_to_CPU(void* buffer);
