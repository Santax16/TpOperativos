#ifndef PCB_H
#define PCB_H
#define ESTADO_CANTIDAD 8

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <commons/temporal.h>
#include <commons/collections/list.h>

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
    // Hacer un temporal que contabiliza cuando un proceso entra a un estado. Cuando inicia temporal init y cuando finaliza temporal final, los resto
    // y me da el tiempo total que estuvo dentro de ese estado. 
    int ME[ESTADO_CANTIDAD];
    uint64_t MT[ESTADO_CANTIDAD];
    t_temporal *cronometro;
    // t_list * ME;
    // t_list * MT;
}t_PCB;

#endif /* PCB_H */
