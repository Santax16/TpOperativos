#include "main.h"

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


void connect_dispatch_kernel(char * ip_kernel, char *dispatch_port){

    socket_dispatch = create_conection(ip_kernel, dispatch_port);
    
    if (socket_dispatch == -1) {
       printf("No se pudo conectar al Kernel desde Dispatch \n");
        return 1;
    }

        ID handshakeDispatch = HANDSHAKE_CPU;
        send(socket_dispatch, &handshakeDispatch, sizeof(ID), 0);
    
        printf("Dispatch conectado al Kernel\n");
    
        close(socket_dispatch);
        return 0;
}

void connect_interrupt_kernel(char * ip_kernel, char *interrupt_port){

     socket_interrupt = create_conection(ip_kernel, interrupt_port);
    
    if (socket_interrupt == -1) {
       printf("No se pudo conectar al Kernel desde Interrupt \n");
        return 1;
    }

        ID handshakeInterrupt = HANDSHAKE_CPU;
        send(socket_interrupt, &handshakeInterrupt, sizeof(ID), 0);
    
        printf("Interrupt conectado al Kernel\n");
    
        close(socket_interrupt);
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