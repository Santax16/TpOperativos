#include <commons/log.h>
#include <commons/collections/queue.h>
#include <pthread.h>
#include <commons/config.h>
#include <commons/collections/dictionary.h>
#include <semaphore.h>

extern char *ip_memoria;
extern char *puerto_memoria;
extern char *puerto_escucha_dispatch;
extern char *puerto_escucha_interrupt;
extern char *puerto_escucha_io;
extern char *algoritmo_corto_plazo;
extern char *algoritmo_ingreso_a_ready;
extern char *alfa;
extern char *estimacion_inicial;
extern char *tiempo_suspension;
extern char *log_level;

extern sem_t large_term_semaphore;

extern t_list *new_queue;
extern t_queue *ready_queue;
extern t_queue *exec_queue;
extern t_queue *block_queue;
extern t_queue *susp_block_queue;
extern t_queue *susp_ready_queue;
extern t_queue *exit_queue;

extern t_log * logger1;
