#include "utilsMemoria.h"

int start_memoria_as_server(char *port)
{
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
        int client_socket = accept(server_socket, NULL, NULL);
        ID code;
        recv(client_socket, &code, sizeof(ID), 0);

        int* thread_socket = malloc(sizeof(int));
        *thread_socket = client_socket;

        switch (code)
        {
        case HANDSHAKE_IO:
            printf("Se conectó IO\n");
            break;
        case HANDSHAKE_CPU:
            printf("Se conectó CPU\n");
            // Creo hilos para recibir paquetes de CPU
            //pthread_t threadsCPU;
            //pthread_create(&threads, NULL, wait_request_cpu, thread_socket);
            //pthread_detach(threadsCPU);
            break;
        // case HANDSHAKE_CONSOLA:
        //    printf("Se conectó Consola\n");
        //   break;
        case HANDSHAKE_KERNEL:

            printf("Se conectó KERNEL, podes enviar procesos\n");
            // Creo los hilos para recibir paquetes de Kernel
            pthread_t threadsKernel;
            pthread_create(&threadsKernel, NULL, receive_package_kernel, thread_socket);
            pthread_detach(threadsKernel);
            
/*
            if (package->op_code != INIT_PROCESS) {
                int offset = 0;
                int pid;
                int size;

                memcpy(&pid, package->buffer->stream + offset, sizeof(int));
                offset += sizeof(int);
                memcpy(&size, package->buffer->stream + offset, sizeof(int));

                printf("Recibido proceso - PID: %d, Tamaño: %d\n", pid, size);
            }
            delete_package(package);
            */
            break;

        case HANDSHAKE_MEMORIA:
            printf("Se conectó MEMORIA\n");
            break;
        default:
            printf("Código desconocido\n");
        }
        close(client_socket);
    }
    // log_destroy(logger);
    close(server_socket);
    return 0;
}

t_package *receive_package_kernel(int client_socket)
{
    t_package *package = malloc(sizeof(t_package));
    package->buffer = malloc(sizeof(t_buffer));

    recv(client_socket, &(package->op_code), sizeof(op_code), 0);
    recv(client_socket, &(package->buffer->size), sizeof(int), 0);

    package->buffer->stream = malloc(package->buffer->size);
    recv(client_socket, package->buffer->stream, package->buffer->size, 0);
    

    package = deserialize_package(package->buffer->stream);
    read_init_package_kernel(package);

    return package;
}

//Habria que crear funcion para leer el paquete y ver si la memoria tiene el espacio para el proceso
//lee paquete 
void read_init_package_kernel(t_package *package){
printf("Recibido paquete de KERNEL - OpCode: %d\n", package->op_code);

    if (package->op_code == INIT_PROCESS) {
    int offset = 0;
    int pid;
    int size;

    memcpy(&pid, package->buffer->stream + offset, sizeof(int));
    offset += sizeof(int);
    memcpy(&size, package->buffer->stream + offset, sizeof(int));

    printf("Recibido proceso - PID: %d, Tamaño: %d\n", pid, size);
    }
}

/*
void wait_request_kernel(t_package *package){

    printf("Esperando request de kernel\n");
}

void wait_request_cpu(){
    printf("Esperando request de CPU\n");
}
*/