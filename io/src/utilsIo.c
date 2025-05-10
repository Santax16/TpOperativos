#include <utilsIo.h>

void connect_io_kernel(char * ip, char *port, char* nombre_interfaz){

    int socket_kernel = crear_conexion(ip, port);
    if (socket_kernel == -1) {
       printf("No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_IO;
    send(socket_kernel, &handshake, sizeof(ID), 0);

    uint32_t length = strlen(nombre_interfaz) + 1; // Calcula el largo del string nombre_interfaz +1 para aagregar el caracter nulo
    send(socket_kernel, &length, sizeof(uint32_t), 0); // Envia al socket los primeros 4 bytes que representan el largo del string
    send(socket_kernel, nombre_interfaz, length, 0);   // Manda el contenido del string


    printf("Handshake IO enviado con nombre: %s\n", nombre_interfaz);

    return socket_kernel;
}

