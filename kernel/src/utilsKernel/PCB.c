#include "PCB.h"

int pid_global = 0;

t_PCB *createPCB (int num_pid){

    t_PCB *newPCB = malloc(sizeof(t_PCB));
    newPCB->PID = num_pid;
    newPCB->size = sizeof(t_PCB);
    newPCB->PC = 0;
    newPCB->status = NEW;
    
    // Inicializar las metricas de estado y tiempos
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        newPCB->ME[i] = 0;
        newPCB->MT[i] = 0;
    }

    newPCB->ME[NEW]++;
    newPCB->cronometro = temporal_create();
    
    return newPCB;
}

// Falta: 
// 
// - Cambiar el estado del PCB y codear el tiempo neto
// - Destruccion del PCB?


