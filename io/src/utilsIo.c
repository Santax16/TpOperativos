#include <utilsIo.h>

void connect_io_kernel(char * ip, char *port){

    int socket_kernel = crear_conexion(ip, port);
    if (socket_kernel == -1) {
       printf("No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_IO;
    send(socket_kernel, &handshake, sizeof(ID), 0);

    printf("Handshake IO enviado al Kernel\n");

    close(socket_kernel);
    return 0;

}

