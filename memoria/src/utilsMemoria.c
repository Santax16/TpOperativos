#include "utilsMemoria.h"
#include <utils/globalUtils.h>

sem_t sem_memory_ready;
t_memory *memory;

ID handshake;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
   return NULL;
}

void init_memory_list(){
    memory = malloc(sizeof(t_memory));
    memory->process = list_create();    
    memory->cant_process = 0;         
    memory->space_memory = NULL;     
}


// int start_memoria_as_server(char *port)
// {
//     start_semaphores_memory();
//     int err;
//     struct addrinfo hints, *server_info;
//     memset(&hints, 0, sizeof(hints));
//     hints.ai_family = AF_INET;
//     hints.ai_socktype = SOCK_STREAM;
//     hints.ai_flags = AI_PASSIVE;

//     err = getaddrinfo(NULL, port, &hints, &server_info);

//     int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

//     err = setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
//     err = bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
//     err = listen(server_socket, SOMAXCONN);
//     freeaddrinfo(server_info);

//     log_info(loggerMemoria,"Memoria esperando conexiones...\n");

//     while (1)
//     {
//         t_package *package;
//         int client_socket = accept(server_socket, NULL, NULL);
//         ID code;  
//         recv(client_socket, &code, sizeof(ID), 0);

//         switch (code)
//         {
//         case HANDSHAKE_CPU:
//             printf("Se conectó CPU\n");
//             // Creo hilos para recibir paquetes de CPU
//             handshake = HANDSHAKE_CPU;
//             send(client_socket, &handshake, sizeof(ID), 0);
//             pthread_t threadsCPU;
//             pthread_create(&threadsCPU, NULL, handle_package_cpu, client_socket);
//             pthread_detach(threadsCPU);
//             break;

//         case HANDSHAKE_KERNEL:
//             log_info(loggerMemoria, "## Kernel Conectado - FD del socket: %d ", client_socket);
//             log_info(loggerMemoria, "Se conectó KERNEL\n");
//             handshake = HANDSHAKE_KERNEL;
//             send(client_socket,&handshake,sizeof(ID),0);
//             // Creo los hilos para recibir paquetes de Kernel
//             pthread_t threadsKernel;
//             pthread_create(&threadsKernel, NULL, handle_package_memory, client_socket);
//             pthread_detach(threadsKernel);
//             break;

//         default:
//             printf("Código desconocido\n");
//         }
//     }
//     // log_destroy(logger);
//     close(server_socket);
//     return 0;
// }

// ------------------------------------------------------------------
// ------------------------------------------------------------------
// ------------------------PARTES CPU--------------------------------
// ------------------------------------------------------------------
// ------------------------------------------------------------------

//Esperar peticion de CPU 
void handle_package_cpu(void * socket){
    
    while(1){
    t_package *package = receive_package(socket);
    if (package == NULL) {
        log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
        close((int)socket);
        break;
    }
    if (package->buffer == NULL) {
        log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
        close((int)socket);
        break;
    }
    
    switch(package->op_code){
        case REQUEST_INSTRUCTION:
            t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
            int pid = data->PID;
            int pc = data->PC;
            
            char* instruction = get_instruction(pid, pc);

            if(instruction == NULL){
                log_error(loggerMemoria, "Error al obtener la instrucción para PID: %d, PC: %d", pid, pc);
                break;
            }
            t_package *package = create_package(PACKAGE, RESPONSE_INSTRUCTION);
            t_buffer_INSTRUCTION_to_CPU* buffer = malloc(sizeof(t_buffer_INSTRUCTION_to_CPU));
            buffer->instruction = strdup(instruction);
            
            int size_buffer;
            package->buffer = serialize_buffer_INSTRUCTION_to_CPU(buffer, &size_buffer);
            package->buffer_size = size_buffer;

            send_package(package, socket);
    }
    }
}

// t_process* process_id_search(int pid){
//     for (int i=0; i < memory->cant_process; i++){
//         if(memory->process[i]->pid == pid){
//             return &memory->process[i];
//         }
//     }
//     return NULL; 
// }

t_process* process_id_search(int pid) {
    for (int i = 0; i < memory->cant_process; i++) {
        t_process* process = list_get(memory->process, i);
        if (process->pid == pid) {
            return process;
        }
    }
    return NULL;
}


char* get_instruction(int pid, int pc){
    t_process* process = process_id_search(pid);
    if(pc < 0 || process == NULL || pc >= process->cant_instrucion){
        return NULL; 
    }
    return process->instrucion[pc]; 
}
