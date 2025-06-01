#include <utils/utilsClient.h>
#include <utils/structsCpu.h>

#ifndef PROTOCOLO_H
#define PROTOCOLO_H

// Funciones de conexión
void read_configs_cpu(t_config * config);
void connect_cpu_memory(char *ip, char *port);
void* connect_dispatch_kernel(char *ip_kernel, char *dispatch_port, char* identifier);
void* connect_interrupt_kernel(char *ip_kernel, char *interrupt_port, char* identifier);
t_package *receive_package_CPU(int socket);
void * get_process_from_kernel(int socket);
void send_pic_pc_to_memory(int pid, int pc);

// Funciones de interpretación y ejecución
t_instruction* parse_instruction(char* instruccion);

// Funciones de comunicación con memoria
int read_memory(int address, int* value);
int write_memory(int address, int value);

#endif