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

typedef enum
{
	MESSAGE,
	PACKAGE
} t_message_type;

typedef enum
{
	INIT_PROCESS,
	INIT_OK,
	INIT_FAIL,
	SUSPEND_PROCESS,
	FINALIZE_PROCESS
} t_op_code;

typedef struct{
	int size;
	int PID;
} t_buffer_init_process;

typedef struct
{
	t_message_type message_type;
	t_op_code op_code;
	int buffer_size;
    void* buffer;
} t_package;

void *serialize_package(t_package *package);
void *deserialize_package(t_package *package);
t_buffer_init_process *serialize_buffer_init_process(t_buffer_init_process *buffer, int *bytes);
t_buffer_init_process* deserialize_buffer_init_process(void* buffer);

