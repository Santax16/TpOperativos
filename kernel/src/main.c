#include <main.h>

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

void read_configs_kernel(t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_escucha_dispatch = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH");
    puerto_escucha_interrupt = config_get_string_value(config, "PUERTO_ESCUCHA_INTERRUPT");
    puerto_escucha_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO");
    algoritmo_planificacion = config_get_string_value(config, "ALGORITMO_PLANIFICACION");
    algoritmo_cola_new = config_get_string_value(config, "ALGORITMO_COLA_NEW");
    alfa = config_get_string_value(config, "ALFA");
    tiempo_suspension = config_get_string_value(config, "TIEMPO_SUSPENSION");
    log_level = config_get_string_value(config,"LOG_LEVEL");

}

int main(int argc, char *argv[]) {

    if (argc < 0) {
        fprintf(stderr, "Uso: %s [archivo_pseudocodigo] [tamanio_proceso]\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char archivo_pseudocodigo = argv[1];
    int tamanio_proceso = atoi(argv[2]);
    int num_pid = argv[3];

    //Conexiones del Kernel a los otros modulos
    t_config *config = config_create("kernel.config");
    read_configs_kernel(config);
    connect_kernel_memory(ip_memoria, puerto_memoria);
    start_kernel_as_server(puerto_escucha_dispatch);
    start_kernel_as_server(puerto_escucha_interrupt);
    
    // Esperamos el enter y comenzamos con la planificacion
    wait_large_term_init(&large_term_semaphore);
    
    //create_process(archivo_pseudocodigo, tamanio_proceso,num_pid); 

    return EXIT_SUCCESS;
    

}

