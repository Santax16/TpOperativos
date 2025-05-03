#include <stdlib.h>
#include <stdio.h>

typedef enum {
    NEW,
    READY, 
    BLOCKED,
    EXEC,
    SUSP_READY,
    SUSP_BLOCK,
    EXIT
}t_status_process;


typedef struct {
    int PID;
    int PC;
    int size;
    t_status_process status;
    
    // Hacer un temporal que contabiliza cuando un proceso entra a un estado. Cuando inicia temporal init y cuando finaliza temporal final, los resto
    // y me da el tiempo total que estuvo dentro de ese estado. 

    t_status_process * ME;
    t_status_process * MT;
    //Duda con estos dos ultimos!
}t_PCB;
