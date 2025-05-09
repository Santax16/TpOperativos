#include <utilsIo.h>

char* ip_kernel;
char* puerto_kernel;
char* log_level;
char* nombre_interfaz;

void read_configs_io (t_config *config){

    ip_kernel = config_get_string_value (config,"IP_KERNEL");
    puerto_kernel = config_get_string_value (config,"PUERTO_KERNEL");
    log_level = config_get_string_value (config,"LOG_LEVEL");

}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Uso: %s [nombre_interfaz]\n", argv[0]);
        return EXIT_FAILURE;
    }

        nombre_interfaz = argv[1]; // Guardo el nombre que me pasaron 
        printf("Nombre de la interfaz IO: %s\n", nombre_interfaz);

    t_config * config = config_create("io.config");
    logger = log_create("io.log","IO",1,LOG_LEVEL_INFO);
    read_configs_io(config);

    int socket_kernel = connect_io_kernel(ip_kernel, puerto_kernel, nombre_interfaz);
    if (socket_kernel == -1){
        log_error(logger, "No se pudo conectar al Kernel");
        return EXIT_FAILURE;
    }

    log_info(logger, "Esperando peticiones del Kernel...");

    log_destroy(logger);
    return 0;
}