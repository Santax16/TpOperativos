#include "functionsKernel.h"
#include <utilsKernel/planificacion.h>

char *ip_memoria;
char *puerto_memoria;
char *puerto_escucha_dispatch;
char *puerto_escucha_interrupt;
char *puerto_escucha_io;
char *algoritmo_planificacion;
char *algoritmo_cola_new;
char *alfa;
char *tiempo_suspension;
char *log_level;

extern sem_t large_term_semaphore;
