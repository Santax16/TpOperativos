#include "functionsKernel.h"

t_log* logger;

int start_kernel_as_server(void *args)
{
	server_args_t* server_args = (server_args_t*) args;
    char* port = server_args->port;
    char* type = server_args->type;

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    printf("Servidor %s esperando conexiones en puerto %s...\n", type, port);

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);
        printf("Nueva conexión en %s\n", type);
    }

    close(server_socket);
    return NULL;
}


void connect_kernel_memory(char *ip, char *port, int pid, int size) {
    
    int kernel_socket = create_conection(ip , port);

    if (kernel_socket == -1) {
       printf("No se pudo conectar a Memoria\n");
        return 1;
    }
    ID handshake = HANDSHAKE_KERNEL;
    send(kernel_socket, &handshake, sizeof(ID), 0);
    printf("Necesito saber si te puedo pasar un proceso\n");
    
    request_init_memory(kernel_socket, pid, size);

    close(kernel_socket);
    return 0;
}

void request_init_memory(int memory_socket, int pid, int size){
    t_package* package = create_package(PACKAGE, INIT_PROCESS);
    add_to_package(package, &pid, sizeof(int));
    add_to_package(package, &size, sizeof(int));
    send_package(package, memory_socket);
    delete_package(package);
}
