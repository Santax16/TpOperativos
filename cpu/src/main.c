#include "main.h"
#include "globalCpu.h"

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

int socket_dispatch;
int socket_interrupt;

// Variables globales para TLB
t_tlb_general* tlb;
int current_pid;
t_log* logger;

// Variables de paginación
int page_size;
int entries_per_table;
int page_levels;

void read_configs_cpu (t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    ip_kernel = config_get_string_value(config, "IP_KERNEL");
    puerto_kernel_dispatch = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
    puerto_kernel_interrupt = config_get_string_value(config, "PUERTO_KERNEL_INTERRUPT");
    entradas_TLB = config_get_string_value(config, "ENTRADAS_TLB");
    reemplazo_TLB = config_get_string_value(config, "REEMPLAZO_TLB");
    entradas_cache = config_get_string_value(config, "ENTRADAS_CACHE");
    reemplazo_cache = config_get_string_value(config, "REEMPLAZO_CACHE");
    retardo_cache = config_get_string_value(config, "RETARDO_CACHE");
    log_level = config_get_string_value(config, "LOG_LEVEL");

}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* identifier = argv[1];
    
    // Cargar configuración
    t_config* config = config_create("cpu.config");
    if (config == NULL) {
        fprintf(stderr, "Error: No se pudo cargar el archivo de configuración\n");
        return EXIT_FAILURE;
    }
    read_configs_cpu(config);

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

    // Conectamos con el kernel y la memoria Le agrego el identificador 
    // que antes no estaba por que lo tiene que recibir del kernel
    connect_dispatch_kernel(ip_kernel, puerto_kernel_dispatch, identifier);
    connect_interrupt_kernel(ip_kernel, puerto_kernel_interrupt, identifier);
    connect_cpu_memory(ip_memoria, puerto_memoria);
    
    // Liberar recursos
    log_destroy(logger);
    config_destroy(config);
    
    return EXIT_SUCCESS;
}


