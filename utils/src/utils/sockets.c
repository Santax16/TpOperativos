#include "utils/sockets.h"
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

int create_conection(char* ip, char* puerto) {
    struct addrinfo hints, *servinfo;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    getaddrinfo(ip, puerto, &hints, &servinfo);

    int socket_cliente = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    if (socket_cliente == -1) return -1;

    if (connect(socket_cliente, servinfo->ai_addr, servinfo->ai_addrlen) == -1) return -1;

    freeaddrinfo(servinfo);
    return socket_cliente;
}