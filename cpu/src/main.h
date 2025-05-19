#ifndef MAIN_H
#define MAIN_H

#include "utilsCpu.h"

// IDs para operaciones de memoria
#define READ_MEMORY 1
#define WRITE_MEMORY 2

extern char * ip_memoria;
extern char * puerto_memoria;
extern char * ip_kernel;
extern char * puerto_kernel_dispatch;
extern char * puerto_kernel_interrupt;
extern char * entradas_TLB;
extern char * reemplazo_TLB;
extern char * entradas_cache;
extern char * reemplazo_cache;
extern char * retardo_cache;
extern char * log_level;

extern int socket_dispatch;
extern int socket_interrupt;