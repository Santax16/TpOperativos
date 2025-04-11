#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "utils/functions.h"
#include "utils/sockets.h"

int main() {
    int socket_kernel = crear_conexion("127.0.0.1", "8002");

    if (socket_kernel == -1) {
        printf("Fallo al conectar con el Kernel\n");
        return 1;
    }

    op_code handshake = HANDSHAKE_IO;
    send(socket_kernel, &handshake, sizeof(op_code), 0);

    printf("Handshake IO enviado al Kernel\n");

    close(socket_kernel);
    return 0;
}