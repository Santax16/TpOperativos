#include <utilsKernel/PCB.h>
#include <commons/collections/queue.h>
#include <commons/collections/dictionary.h>
#include <commons/collections/list.h>
#include <unistd.h>
#include <utils/log.h>
#include <semaphore.h>
#include <pthread.h>
#include "PCB.h"
#include <commons/config.h>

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

t_PCB *createPCB (int pid);
t_list* read_instructions(char* file);
void *create_process(char*pseudocode_file, int process_size, int num_pid);
void start_queues();
void destroy_queues();
void start_semaphores();
void destroy_semaphores();
void wait_enter();
void wait_large_term_init(sem_t *large_term_semaphore);
void long_term_planning();