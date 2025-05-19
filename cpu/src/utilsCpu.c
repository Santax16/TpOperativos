#include "utilsCpu.h"

void connect_dispatch_kernel(char * ip_kernel, char *dispatch_port, char* identifier){
    int socket_dispatch = create_connection(ip_kernel, dispatch_port);
    
    if (socket_dispatch == -1) {
        printf("No se pudo conectar al Kernel desde Dispatch \n");
        return 1;
    }

    // Enviar handshake
    ID handshakeDispatch = HANDSHAKE_CPU;
    send(socket_dispatch, &handshakeDispatch, sizeof(ID), 0);
    
    // Enviar identificador
    send(socket_dispatch, identifier, strlen(identifier) + 1, 0);
    
    printf("Dispatch conectado al Kernel con identificador %s\n", identifier);
    
    close(socket_dispatch);
    return 0;
}

void connect_interrupt_kernel(char * ip_kernel, char *interrupt_port, char* identifier){
    int socket_interrupt = create_connection(ip_kernel, interrupt_port);
    
    if (socket_interrupt == -1) {
        printf("No se pudo conectar al Kernel desde Interrupt \n");
        return 1;
    }

    // Enviar handshake
    ID handshakeInterrupt = HANDSHAKE_CPU;
    send(socket_interrupt, &handshakeInterrupt, sizeof(ID), 0);
    
    // Enviar identificador
    send(socket_interrupt, identifier, strlen(identifier) + 1, 0);
    
    printf("Interrupt conectado al Kernel con identificador %s\n", identifier);
    
    close(socket_interrupt);
    return 0;
}

void connect_cpu_memory(char *ip, char *port){
    int socket_memoria = create_connection(ip , port);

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