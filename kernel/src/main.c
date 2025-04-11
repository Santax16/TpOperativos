
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "utils/functions.h"

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in direccion_servidor;
    direccion_servidor.sin_family = AF_INET;
    direccion_servidor.sin_port = htons(8002);
    direccion_servidor.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (void*)&direccion_servidor, sizeof(direccion_servidor));
    listen(server_socket, 10);

    printf("Kernel esperando conexiones...\n");

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);

        op_code codigo;
        recv(cliente_socket, &codigo, sizeof(op_code), 0);

        switch (codigo) {
            case HANDSHAKE_IO:
                printf("Se conectó IO\n");
                break;
            case HANDSHAKE_CPU:
                printf("Se conectó CPU\n");
                break;
            case HANDSHAKE_CONSOLA:
                printf("Se conectó Consola\n");
                break;
            default:
                printf("Código desconocido\n");
        }

        close(cliente_socket);
    }

    close(server_socket);
    return 0;
}

/* #include <stdio.h>
#include <stdlib.h>
#include <utils/log.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

int main(){

char server_message[256] = "Llegaste al KERNEL desde CPU";


//Creo el socket
int server_socket;
server_socket = socket(AF_INET, SOCK_STREAM, 0);

//Le seteo la direccion

struct sockaddr_in server_address;
server_address.sin_family = AF_INET;
server_address.sin_port = htons(8082);
server_address.sin_addr.s_addr = INADDR_ANY;

//Espero recibir cliente

bind(server_socket, (struct sockaddr_in *)&server_address, sizeof(server_address));
listen(server_socket, 5);
printf ("Esperando conexion con el cliente");

//Inicio el intercambio

printf ("Se conecto un cliente");
int client_socket;
client_socket = accept(server_socket, NULL, NULL);
send (client_socket, &server_message, sizeof(server_message), 0);
close(server_socket);
}
*/