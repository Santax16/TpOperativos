#include <stdio.h>
#include <stdlib.h>
#include <commons/config.h>
#include <commons/log.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <utils/utilsClient.h>
#include <stdbool.h>
#include <limits.h>

#ifndef PROTOCOLO_H
#define PROTOCOLO_H

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

typedef enum {
    VERIFY_INTERRUPT,
    INTERRUPT_RECEIVED,
    INTERRUPT_RESPONSE,
    READ_MEMORY,
    WRITE_MEMORY,
    INIT_PROCESS,
    DUMP_MEMORY,
    EXIT_PROCESS
} t_op_code;

typedef struct {
    int pid;
    int programcounter;
}pcb_t;

// Estructura para almacenar una instrucción parseada
typedef struct {
    char* name;
    char** parameters;
    int cant_parameters;
} t_instruction; 

// Variables globales para TLB y traducción de direcciones
t_tlb_general* tlb;
int current_pid;
t_log* logger;

// Funciones de conexión
void read_configs_cpu(t_config * config);
void connect_cpu_memory(char *ip, char *port);
void connect_dispatch_kernel(char *ip_kernel, char *dispatch_port, char* identifier);
void connect_interrupt_kernel(char *ip_kernel, char *interrupt_port, char* identifier);

// Funciones de interpretación y ejecución
t_instruction* parse_instruction(char* instruccion);
void execute_instruction(t_instruction* instruccion, pcb_t* pcb);
void execute_cycle(pcb_t* pcb, char** instructions);

// Funciones de comunicación con memoria
int read_memory(int address, int* value);
int write_memory(int address, int value);

#endif