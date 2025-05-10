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

    while (1) {
        int cod_op;
        if (recv(socket_kernel, &cod_op, sizeof(int), 0) <= 0) {
            log_error(logger, "Se desconectó el Kernel o hubo un error");
            break;
        } //Espera que el kernel le mande un int que indica el tipo de mensaje

        switch (cod_op) {
            case 2:{
                uint32_t tiempo_io;
                uint32_t pid;

                //Recibo los datos Tiempo y Pid
                if (recv(socket_kernel, &tiempo_io, sizeof(uint32_t), 0) <= 0 || recv(socket_kernel, &pid, sizeof(uint32_t), 0) <= 0){ //si alguna llamada recibe 0 o menos o hubo un error o el socket se cerro
                    //recibe 4 bytes y los guarda en tiempo_io                        recibe 4 bytes pero del PID
                    log_error(logger, "Error al recibir datos de IO");
                    break; //si no se reciben correctamente salgo del switch
                }

                 // Log de inicio
                log_info(logger, "## PID: %d - Inicio de IO - Tiempo: %d", pid, tiempo_io);

                // Simula el tiempo de IO
                usleep(tiempo_io * 1000);  // Convertimos el tiempo a microsegundos

                // Log de fin
                log_info(logger, "## PID: %d - Fin de IO", pid);

                // Enviar confirmación al Kernel
                int confirmacion = 1;  // Esto es solo un ejemplo
                send(socket_kernel, &confirmacion, sizeof(int), 0);

                break;
            }
                
        default:
            log_warning(logger, "Código de operación desconocido: %d", cod_op);
            break;
        }
    }

    // Cerrar la conexión con el Kernel
    close(socket_kernel);

    // Liberar el logger
    log_destroy(logger);

    log_destroy(logger);
    return 0;
}