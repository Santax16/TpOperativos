#include "globalCpu.h"
#include <utils/semaforos.h>
#include <utils/utilsServer.h>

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
int memory_socket;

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
    t_config * configCPU = config_create("cpu.config");
    read_configs_cpu(configCPU);
    
    loggerCPU = log_create("cpu.log", "cpu", 1, LOG_LEVEL_INFO);
    log_info(loggerCPU, "CPU %s iniciada", identifier);
    
    //Conectamos con memoria
    t_cpu_memory_args *memory_args = malloc(sizeof(t_cpu_memory_args));
    memory_args->port = puerto_memoria;
    memory_args->ip = ip_memoria;
   
    int err_cpu_memory = pthread_create(&memory_thread, NULL, connect_cpu_memory, memory_args);
    pthread_detach(memory_thread);

    if (err_cpu_memory != 0) {
       log_error(loggerCPU, "Error al crear el hilo de conexion con memoria");
    }

    //Conectamos con el kernel a traves del interrupt
    t_cpu_kernel_args *interrupt_args = malloc(sizeof(t_cpu_kernel_args));
    interrupt_args->port = puerto_kernel_interrupt;
    interrupt_args->ip = ip_kernel;
    interrupt_args->identifier = identifier;

    int err_interrupt = pthread_create(&interrupt_thread, NULL, connect_interrupt_kernel, interrupt_args);
    pthread_detach(interrupt_thread);

    if (err_interrupt != 0) {
       log_error(loggerCPU, "Error al crear el hilo de conexion con memoria");
    }

    //Conectamos con el kernel a traves del dispatch
    t_cpu_kernel_args *dispatch_args = malloc(sizeof(t_cpu_kernel_args));
    dispatch_args->port = puerto_kernel_dispatch;
    dispatch_args->ip = ip_kernel;
    dispatch_args->identifier = identifier;

    int err_dispatch = pthread_create(&dispatch_thread, NULL, connect_dispatch_kernel, dispatch_args);
    pthread_detach(dispatch_thread);

    if (err_dispatch != 0) {
       log_error(loggerCPU, "Error al crear el hilo de conexion con memoria");
    }

    //get_process_from_kernel(socket_dispatch);// obtenemos el proceso de kernel

    //cpu_context_t* context = init_cpu_context(pid, instructions, loggerCPU); // inicialiamos el contexto de la cpu (hay que arreglar errores todavia)
    //run_cpu_cycle(context);// corremos el ciclo de instrucciones
    
// Conectamos la parte de memoria para saber que hacer con las instrucciones read y write (parte 3)

    // t_cpu_memory_args * memory_args = malloc(sizeof(t_cpu_memory_args));
    // memory_args->ip = ip_memoria;
    // memory_args->port = puerto_memoria;

    // pthread_create(&memory_thread, NULL, connect_cpu_memory, memory_args);
    // pthread_detach(memory_thread);

    // Liberar recursos
    log_destroy(loggerCPU);
    config_destroy(configCPU);
    
    // pthread_exit(memory_thread);
    // pthread_exit(interrupt_thread);
    // pthread_exit(dispatch_thread);
   

    return EXIT_SUCCESS;

}

// Inicializar TLB
// tlb = malloc(sizeof(t_tlb_general)); // 
// init_tlb_general(tlb, atoi(entradas_TLB) transforma el archivo de string que recibe en un numero que es la cantidad de entrada que tiene
//  strcmp(reemplazo_TLB, "FIFO") == 0 ? FIFO : LRU, loggerCPU); compara si es fifo en este caso si lo es se maneja por fifo sino por LRU

