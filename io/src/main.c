#include "utilsIo.h"

char* ip_kernel;
char* puerto_kernel;
char* log_level;
char* interfaz_name;

t_log * logger;

<<<<<<< HEAD
int main(int argc, char *argv[]) {
=======
void read_configs_io (t_config *config){

    ip_kernel = config_get_string_value (config,"IP_KERNEL");
    puerto_kernel = config_get_string_value (config,"PUERTO_KERNEL");
    log_level = config_get_string_value (config,"LOG_LEVEL");

}

int main(int argc, char *argv[]) { //Verifica que se le pase el nombre de la interfaz como argumento
>>>>>>> 6415b2c4ff4eef9741f95c4fd23b4cab768727d5

    if (argc < 2) {
        fprintf(stderr, "Uso: %s [interfaz_name]\n", argv[0]);
        return EXIT_FAILURE;
    }

    interfaz_name = argv[1]; //Lee el nombre de la interfaz
    printf("Nombre de la interfaz IO: %s\n", interfaz_name);

    logger = log_create("io.log","IO",1,LOG_LEVEL_INFO);
    t_config * config = config_create("io.config");
    read_configs_io(config);
    //Carga la configuracion y crea el logger

    int kernel_socket = connect_io_kernel(ip_kernel, puerto_kernel, interfaz_name); //Se conecta con el Kernel usando los datos del config
    if (kernel_socket == -1){

        log_error(logger, "No se pudo conectar al Kernel");
        return EXIT_FAILURE;
    } //si falla termina el programa

    log_info(logger, "Esperando peticiones del Kernel...");

    while (1) { //Espera peticiones
        int cod_op; //Recibe un cod queque representa una operacion
        if (recv(kernel_socket, &cod_op, sizeof(int), 0) <= 0) {
            log_error(logger, "Se desconectó el Kernel o hubo un error");
            break;
        } //Espera que el kernel le mande un int que indica el tipo de mensaje

        switch (cod_op) {
            case 2:{  //si cod_op == 2 recibe un tiempo y el pid
                uint32_t io_time;
                uint32_t pid;

                //Recibo los datos Tiempo y Pid
                if (recv(kernel_socket, &io_time, sizeof(uint32_t), 0) <= 0 || recv(kernel_socket, &pid, sizeof(uint32_t), 0) <= 0){

                    log_error(logger, "Error al recibir datos de IO");
                    break; 

                }

                log_info(logger, "## PID: %d - Inicio de IO - Tiempo: %d", pid, io_time);

                usleep(io_time * 1000); //Simula la operacion de IO

                log_info(logger, "## PID: %d - Fin de IO", pid);

                int response = 1; 
                send(kernel_socket, &response, sizeof(int), 0);

                break;
            }
                
        default:
            log_warning(logger, "Código de operación desconocido: %d", cod_op);
            break;
        }
    }
    close(socket_kernel);
    log_destroy(logger);
    log_destroy(logger);
    return 0;
} 