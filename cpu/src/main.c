#include "globalCpu.h"
#include <utils/semaforos.h>
#include <utils/utilsServer.h>

pthread_t cpu_pthread;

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

//Cache
t_tlb_general* tlb;
int current_pid;
int page_size;
int entries_per_table;
int page_levels;

//Logger
t_log* loggerCPU;


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", argv[0]);
        return EXIT_FAILURE;
    }
   
    char* identifier = argv[1];
    //Conectamos con el kernel a traves de dispatch e interrupt

    t_config * configCPU = config_create("cpu.config");
    read_configs_cpu(configCPU);
    
    loggerCPU = log_create("cpu.log", "cpu", 1, LOG_LEVEL_INFO);

    int dispatch_socket = connect_dispatch_kernel(ip_kernel, puerto_kernel_dispatch, identifier);
    get_process_from_kernel(dispatch_socket);
    
    int interrupt_socket = connect_interrupt_kernel(ip_kernel, puerto_kernel_interrupt, identifier);

    

    }
    

/*
    // Inicializar logger
    char log_path[100];
    snprintf(log_path, 100, "cpu_%s.log", identifier);
    logger = log_create(log_path, "CPU", true, log_level_from_string(log_level));
    log_info(logger, "CPU %s iniciada", identifier);

    // Inicializar TLB
    tlb = malloc(sizeof(t_tlb_general));
    init_tlb_general(tlb, atoi(entradas_TLB), 
                    strcmp(reemplazo_TLB, "FIFO") == 0 ? FIFO : LRU, 
                    logger);

    connect_cpu_memory(ip_memoria, puerto_memoria);
    
    // Liberar recursos
    log_destroy(logger);
    config_destroy(config);
        
    return EXIT_SUCCESS;
    */



