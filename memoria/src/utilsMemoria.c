#include "utilsMemoria.h"

sem_t sem_memory_ready;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
}

int start_memoria_as_server(char *port)
{
    start_semaphores_memory();
    int err;
    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    err = getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

    err = setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    err = bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    err = listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    printf("Memoria esperando conexiones...\n");

    while (1)
    {
        t_package *package;
        int client_socket = accept(server_socket, NULL, NULL);
        ID code;  
        recv(client_socket, &code, sizeof(ID), 0);

        switch (code)
        {
        case HANDSHAKE_IO:
            printf("Se conectó IO\n");
            break;
            
        case HANDSHAKE_CPU:
            printf("Se conectó CPU\n");
            // Creo hilos para recibir paquetes de CPU
            pthread_t threadsCPU;
            //pthread_create(&threads, NULL, wait_request_cpu, thread_socket);
            //pthread_detach(threadsCPU);
            break;

        case HANDSHAKE_KERNEL:
            log_info(loggerMemoria, "## Kernel Conectado - FD del socket: %d ", client_socket);
            printf("Se conectó KERNEL\n");
            // Creo los hilos para recibir paquetes de Kernel
            ID handshake = HANDSHAKE_KERNEL;
            send(client_socket,&handshake,sizeof(ID),0);
            pthread_t threadsWaitKernel;
            pthread_create(&threadsWaitKernel, NULL, handle_package_memory, client_socket);
            pthread_detach(threadsWaitKernel);
            break;

        default:
            printf("Código desconocido\n");
        }
    }
    // log_destroy(logger);
    close(server_socket);
    return 0;
}

//Habria que crear funcion para leer el paquete y ver si la memoria tiene el espacio para el proceso
//lee paquete 

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket){
    
  t_config * config = config_create("memoria.config");
  read_configs_memory(config);
<<<<<<< HEAD
  
    // int offset = 0;
    // int pid;
    // int size;

    // memcpy(&pid, package->buffer + offset, sizeof(package->buffer));
    // offset += sizeof(int);
    // memcpy(&size, package->buffer + offset, sizeof(package->buffer));

    printf("Recibido proceso - PID: %d, Tamaño: %d\n", data->PID, data->size);
  
        if (data->size > atoi(tam_memoria)) {
=======

  int pid = data->PID;
  int size = data->size;
  
    printf("Recibido proceso - PID: %d, Tamaño: %d\n", pid, size);
  
        if (size > atoi(tam_memoria)) {
>>>>>>> ccb9458 (Arreglo Conexion)
            printf("No hay espacio para el proceso\n");
            send(socket, "FAIL", strlen("FAIL") + 1, 0); // Enviar respuesta
            return;
        }

        printf("OK - Proceso Puede Iniciar\n");
        send(socket, "OK", strlen("OK") + 1, 0); // Enviar respuesta
        //Crear estructura para el proceso
}
<<<<<<< HEAD
=======

>>>>>>> ccb9458 (Arreglo Conexion)


void *handle_package_memory (void * socket){
  
    t_package *package = receive_package(socket);
<<<<<<< HEAD

    if(package->op_code == INIT_PROCESS){
        t_buffer_PID_SIZE_to_MEMORY* data = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);
        read_init_package_kernel(data, socket);
        free(data);
    }

    free(package->buffer);
    free(package);
=======
    t_buffer_PID_SIZE_to_MEMORY* data = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);
    read_init_package_kernel(data,socket);

    free(package->buffer);
    free(package);
    free(data);
>>>>>>> ccb9458 (Arreglo Conexion)
    close(socket);
    
    return NULL;
}


//Esperar paquetes de CPU
void wait_request_cpu(){
    
}


