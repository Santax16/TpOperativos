#include "functionsKernel.h"
t_log* logger;

int start_kernel_as_server(char * port)
{
	int err;
    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

err = getaddrinfo(NULL, port, &hints, &server_info);

int server_socket = socket(server_info->ai_family,server_info->ai_socktype,server_info->ai_protocol);

freeaddrinfo(server_info);
err = setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
err = bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
err = listen(server_socket, SOMAXCONN);

    printf("Kernel esperando conexiones...\n");

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);

        ID codigo;
        recv(cliente_socket, &codigo, sizeof(ID), 0);

        switch (codigo) {
            case HANDSHAKE_IO:
                printf("Se conectó IO\n");
                break;
            case HANDSHAKE_CPU:
                printf("Se conectó CPU\n");
                break;
            // case HANDSHAKE_CONSOLA:
            //    printf("Se conectó Consola\n");
            //   break;
			case HANDSHAKE_KERNEL:
                printf("Se conectó KERNEL\n");
                break;
			case HANDSHAKE_MEMORIA:
                printf("Se conectó MEMORIA\n");
                break;
            default:
                printf("Código desconocido\n");
        }

        close(cliente_socket);
    }

    close(server_socket);
    return 0;
}

void connect_kernel_memory(char *ip, char *port){

    int socket_memoria = crear_conexion(ip , port);

    if (socket_memoria == -1) {
       printf("No se pudo conectar a Memoria\n");
        return 1;
    }
    ID handshake = HANDSHAKE_KERNEL;
    send(socket_memoria, &handshake, sizeof(ID), 0);

    printf("Handshake Kernel enviado a Memoria\n");

    close(socket_memoria);
    return 0;
}

int connect_cpu_kernel(char *ip, char *port){

    int socket_kernel = crear_conexion(ip , port);

    if (socket_kernel == -1) {
       log_info(logger, "No se pudo conectar al Kernel\n");
        return 1;
    }

    ID handshake = HANDSHAKE_CPU;
    send(socket_kernel, &handshake, sizeof(ID), 0);

    printf("Handshake CPU enviado al Kernel\n");

    close(socket_kernel);
    return 0;

}

t_status_process create_process(char pseudocode_file, int process_size){

// 1.Crear PCB

t_PCB newPCB;

// 2.Verificar si existe el archivo de pseucodigo para ese PCB -> llamar a la memoria

//Llama a memoria y le pregunta si tiene el archivo de pseudocodigo, le pasa el PID y si existe se lo asocia a ese PID

// 3.PSB new

//Despues uso un hilo para el plani a largo plazo, el cual monitorea la cola de NEW para la llegada de un proceso y verificar si se puede ingresar
//en el corto plazo. 


}
