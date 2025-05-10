#include "utilsServer.h"    

t_package *serialize_package(t_buffer_init_process *init_buffer, int *bytes);
t_package* deserialize_package(void* stream);
t_buffer_init_process *serialize_buffer_init_process(t_buffer_init_process *buffer, int *bytes);
t_buffer_init_process* deserialize_buffer_init_process(void* buffer);

