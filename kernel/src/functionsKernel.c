#include "functionsKernel.h"

t_log* logger;

int start_kernel_as_server(void *args)
{
	server_args_t* server_args = (server_args_t*) args;
    char* puerto = server_args->puerto;
    char* tipo = server_args->tipo;

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, puerto, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    printf("Servidor %s esperando conexiones en puerto %s...\n", tipo, puerto);

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);
        printf("Nueva conexión en %s\n", tipo);
    }

    close(server_socket);
    return NULL;
}


void connect_kernel_memory(char *ip, char *port){

    int kernel_socket = create_conection(ip , port);

    if (kernel_socket == -1) {
       printf("No se pudo conectar a Memoria\n");
        return 1;
    }
    ID handshake = HANDSHAKE_KERNEL;
    send(kernel_socket, &handshake, sizeof(ID), 0);

    printf("Necesito saber si te puedo pasar un proceso\n");

    close(kernel_socket);
    return 0;
}

