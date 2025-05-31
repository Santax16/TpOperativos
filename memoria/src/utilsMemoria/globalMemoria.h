#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include "structsMemoria.h"

extern sem_t sem_memory_ready;
extern t_memory *memory;

extern t_log* loggerMemoria;
extern t_config* configMemoria;

extern char* puerto_escucha;
extern char* tam_memoria;
extern char* tam_pagina;
extern char* entradas_por_tabla;
extern char* cantidad_niveles;
extern char* retardo_memoria;
extern char* path_swapfile;
extern char* retardo_swap;
extern char* log_level;
extern char* dump_path;
extern char* path_instrucciones;