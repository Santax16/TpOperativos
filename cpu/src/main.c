#include "globalCpu.h"
#include <utils/semaforos.h>
#include <utils/utilsServer.h>
#include "structsCpu.h"

pthread_t cpu_pthread;
pthread_t dispatch_thread;
pthread_t interrupt_thread;
pthread_t memory_thread;

sem_t connection_semaphore;

char * ip_memoria;
char * puerto_memoria;
char * ip_kernel;
char * puerto_kernel_dispatch;
char * puerto_kernel_interrupt;
char * entradas_TLB;
char * reemplazo_TLB;
char * entradas_cache;
char * reemplazo_cache;
char * retardo_cache;
char * log_level;

//Sockets
int socket_dispatch;
int socket_interrupt;
int memory_cpu_socket;

//Cache
t_tlb_general* tlb;
int current_pid;
int page_size;
int entries_per_table;
int page_levels;

//Logger
t_log* loggerCPU;
t_log* loggerCPUdebug;


int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", argv[0]);
        return EXIT_FAILURE;
    }
   
    char* identifier = argv[1];

    t_config * configCPU = config_create("cpu.config");
    read_configs_cpu(configCPU);

    loggerCPU = log_create("cpu.log", "cpu", 1, LOG_LEVEL_TRACE);
    loggerCPUdebug = log_create("cpu.log", "cpu", 1, LOG_LEVEL_DEBUG);
    log_info(loggerCPUdebug, "CPU %s iniciada", identifier);

    t_cpu_memory_args * memory_args = malloc(sizeof(t_cpu_memory_args));
    memory_args->ip = ip_memoria;
    memory_args->port = puerto_memoria;

    t_cpu_args *dispatch_args = malloc(sizeof(t_cpu_args));
    dispatch_args->port = puerto_kernel_dispatch;
    dispatch_args->ip = ip_kernel;
    dispatch_args->identifier = identifier;

    t_cpu_args *interrupt_args = malloc(sizeof(t_cpu_args));
    interrupt_args->port = puerto_kernel_interrupt;
    interrupt_args->ip = ip_kernel;
    interrupt_args->identifier = identifier;


    socket_dispatch = connect_cpu_as_client(ip_kernel,HANDSHAKE_DISPATCH, puerto_kernel_dispatch, "kernel");
    socket_interrupt = connect_cpu_as_client (ip_kernel, HANDSHAKE_INTERRUPT, puerto_kernel_interrupt, "kernel");
    memory_cpu_socket = connect_cpu_as_client (ip_memoria, HANDSHAKE_CPU, puerto_memoria, "memoria");

    // int err_memory = pthread_create(&memory_thread, NULL, connect_cpu_memory, memory_args);
    // pthread_detach(memory_thread);

    //   if (err_memory != 0) {
    //    log_error(loggerCPUdebug, "Error al crear el hilo de Memoria");
    // }

    // int err_interrupt = pthread_create(&interrupt_thread, NULL, connect_interrupt_kernel, interrupt_args);
    // pthread_detach(interrupt_thread);

    // if (err_interrupt != 0) {
    //    log_error(loggerCPUdebug, "Error al crear el hilo de Interrupt");
    // }

    // int err_dispatch = pthread_create(&dispatch_thread, NULL, connect_dispatch_kernel, dispatch_args);
    // pthread_detach(dispatch_thread);

    // if (err_dispatch != 0) {
    //    log_error(loggerCPUdebug, "Error al crear el hilo de Dispatch");
    // }

    // //get_process_from_kernel(socket_dispatch);
    // // Liberar recursos
    // pthread_exit(&memory_thread);
    // pthread_exit(&interrupt_thread);
    // pthread_exit(&dispatch_thread);

    log_destroy(loggerCPU);
    log_destroy(loggerCPUdebug);
    config_destroy(configCPU);
        
    return EXIT_SUCCESS;
}

// Inicializar TLB
// tlb = malloc(sizeof(t_tlb_general));
// init_tlb_general(tlb, atoi(entradas_TLB), strcmp(reemplazo_TLB, "FIFO") == 0 ? FIFO : LRU, loggerCPU);

