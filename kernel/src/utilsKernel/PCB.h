#ifndef PCB_H
#define PCB_H
#define ESTADO_CANTIDAD 8

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <commons/temporal.h>
#include <commons/collections/list.h>

t_PCB *pcb;

//Definicion de los estados de los procesos
typedef enum {
    STOP,
    NEW,
    READY, 
    BLOCKED,
    EXEC,
    SUSP_READY,
    SUSP_BLOCK,
    EXIT
}t_status_process;

//Definicion de la estructura PCB
typedef struct {
    int PID;
    uint32_t PC;
    int size;
    t_status_process status;
    t_list *instructions;	
    // Hacer un temporal que contabiliza cuando un proceso entra a un estado. Cuando inicia temporal init y cuando finaliza temporal final, los resto
    // y me da el tiempo total que estuvo dentro de ese estado. 
    int ME[ESTADO_CANTIDAD];
    uint64_t MT[ESTADO_CANTIDAD];
    t_temporal *cronometro;
}t_PCB;

typedef struct {

int PID;
int size;

}t_packet

#endif /* PCB_H */
