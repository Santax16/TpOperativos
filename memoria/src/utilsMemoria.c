#include "utilsMemoria.h"

t_log* logger;

int start_memoria_as_server(char *port){
    int err;
    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

err = getaddrinfo(NULL, port, &hints, &server_info);

int server_socket = socket(server_info->ai_family,server_info->ai_socktype,server_info->ai_protocol);

freeaddrinfo(server_info);
err = setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
err = bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
err = listen(server_socket, SOMAXCONN);

    printf("Memoria esperando conexiones...\n");

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);
        ID codigo;
        recv(cliente_socket, &codigo, sizeof(ID), 0);

        switch (codigo) {
            case HANDSHAKE_IO:
                printf("Se conectó IO\n");
                break;
            case HANDSHAKE_CPU:
                printf("Se conectó CPU\n");
                break;
            // case HANDSHAKE_CONSOLA:
            //    printf("Se conectó Consola\n");
            //   break;
			case HANDSHAKE_KERNEL:
                printf("Se conectó KERNEL, podes enviar procesos\n");
                break;
			case HANDSHAKE_MEMORIA:
                printf("Se conectó MEMORIA\n");
                break;
            default:
                printf("Código desconocido\n");
        }

        close(cliente_socket);
    }

    close(server_socket);
    return 0;
}
