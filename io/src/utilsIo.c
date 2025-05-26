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
    send(kernel_socket, &handshake, sizeof(ID), 0); //Manda señal "Soy IO"

    int length = strlen(interface_name) + 1; // Calcula el largo del string nombre_interfaz +1 para agregar el caracter nulo
    send(kernel_socket, &length, sizeof(int), 0); // Envia al socket los primeros 4 bytes que representan el largo del string
    send(kernel_socket, interface_name, length, 0);   // Manda el contenido del string

    log_info(loggerIO, "Handshake IO enviado con nombre: %s\n", interface_name);

    return kernel_socket;
}

