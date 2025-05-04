
#include "utilsCpu.h"

void connect_cpu_kernel(char * ip, char *port){

    int socket_kernel = create_conection(ip, port);
    if (socket_kernel == -1) {
       printf("No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_CPU;
    send(socket_kernel, &handshake, sizeof(ID), 0);

    printf("Handshake CPU enviado al Kernel\n");

    close(socket_kernel);
    return 0;

}

void connect_cpu_memory(char *ip, char *port){

    int socket_memoria = create_conection(ip , port);

    if (socket_memoria == -1) {
       printf("No se pudo conectar a Memoria\n");
        return 1;
    }
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);

    printf("Handshake CPU enviado a Memoria\n");

    close(socket_memoria);
    return 0;
}