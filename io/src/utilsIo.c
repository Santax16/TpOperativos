#include "utilsIo.h"

void read_configs_io (t_config *config){

    ip_kernel = config_get_string_value (config,"IP_KERNEL");
    puerto_kernel = config_get_string_value (config,"PUERTO_KERNEL");
    log_level = config_get_string_value (config,"LOG_LEVEL");

}

void connect_io_kernel(char * ip, char *port, char* interface_name){

    int kernel_socket = create_connection(ip, port); //Se conecta al Kernel
    
    if (kernel_socket == -1) {
       printf("No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_IO;
    send(socket_kernel, &handshake, sizeof(ID), 0); //Manda señal "Soy IO"

    uint32_t length = strlen(nombre_interfaz) + 1; // Calcula el largo del string nombre_interfaz +1 para agregar el caracter nulo
    send(socket_kernel, &length, sizeof(uint32_t), 0); // Envia al socket los primeros 4 bytes que representan el largo del string
    send(socket_kernel, interface_name, length, 0);   // Manda el contenido del string
    //Todoe esto envia el nombre de interfaz

    printf("Handshake IO enviado con nombre: %s\n", interface_name);

    return kernel_socket;
}

