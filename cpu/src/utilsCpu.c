#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "utilsCpu.h"

void execute_cycle(pcb_t * pcb, char ** instructions)
{
    char * instruction;
    while((instruction=instructions[pcb->programcounter])!= NULL)
    {  // Mientras haya instrucciones el programa se sigue ejecutando
    printf("PID %d ejecutando: %s \n",pcb->pid,instruction);
    if(strcmp(instruction,"NO_OP") == 0 )
    {
        sleep(1);
    } else if (strncmp(instruction,"IO",2) == 0)
    {
        printf("PID %d bloqueado por IO: %s\n",pcb->pid,instruction);
        break;
    }else if(strcmp(instruction,"EXIT") == 0)
    {
        printf("PID %d finalizo \n",pcb->pid);
        break;
    }
    pcb->programcounter++;
     }

}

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