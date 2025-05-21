#include <stdio.h>
#include <stdlib.h>
#include "structsCpu.h"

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

// Variables globales para TLB
extern t_tlb_general* tlb;
extern int current_pid;
extern t_log* logger;

// Variables de paginación
extern int page_size;
extern int entries_per_table;
extern int page_levels;