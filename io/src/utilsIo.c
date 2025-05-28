#include "utilsIo.h"
#include "globalIO.h"

char* ip_kernel;
char* puerto_kernel;
char* log_level;
char* interface_name;


void read_configs_io (t_config *config){

    ip_kernel = config_get_string_value (config,"IP_KERNEL");
    puerto_kernel = config_get_string_value (config,"PUERTO_KERNEL");
    log_level = config_get_string_value (config,"LOG_LEVEL");

}

int connect_io_kernel(char * ip, char *port, char* interface_name){
    
    loggerIO = log_create("io.log", "io", 1, LOG_LEVEL_INFO);
    int kernel_socket = create_connection(ip, port); //Se conecta al Kernel
    
    if (kernel_socket == -1) {
       log_info(loggerIO, "No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_IO;
    send(kernel_socket, &handshake, sizeof(ID), 0); 

    int length = strlen(interface_name) + 1;
    send(kernel_socket, &length, sizeof(int), 0);
    send(kernel_socket, interface_name, length, 0);

    log_info(loggerIO, "Handshake IO enviado con nombre: %s\n", interface_name);

    return kernel_socket;
}

