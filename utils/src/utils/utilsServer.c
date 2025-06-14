#include "utilsServer.h"
#include "globalUtils.h"

t_log * loggerUtils;

int start_server(char *port, t_log *logger) {

    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_debug(logger,"Servidor para Kernel y CPU esperando conexiones en puerto %s...\n", port);

    return server_socket;
    // int memory_socket;

    // struct addrinfo hints, *servinfo;

    // memset(&hints, 0, sizeof(hints));
    // hints.ai_family = AF_INET;
    // hints.ai_socktype = SOCK_STREAM;
    // hints.ai_flags = AI_PASSIVE;

    // getaddrinfo(NULL, port, &hints, &servinfo);

    // // Creamos el socket de escucha del servidor
    // memory_socket = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);

    // // Asociamos el socket a un puerto
    // bind(memory_socket, servinfo->ai_addr, servinfo->ai_addrlen);

    // // Escuchamos las conexiones entrantes
    // int ret = listen(memory_socket, SOMAXCONN);
    // if (ret == -1) {
    //     log_error(logger, "Error al escuchar las conexiones entrantes");
    // }

    // freeaddrinfo(servinfo);

    // return memory_socket;
}

t_package *receive_package(int socket)
{ 
  t_package* package = malloc(sizeof(t_package));
  loggerUtils = log_create("kernel.log","kernel",1,LOG_LEVEL_TRACE);

  recv(socket, &(package->message_type), sizeof(t_message_type), MSG_WAITALL);
  log_debug(loggerUtils, "Recibido paquete - messagetype: %d\n", package->message_type);


  recv(socket, &(package->op_code), sizeof(t_op_code), MSG_WAITALL);
  recv(socket, &(package->buffer_size), sizeof(int), MSG_WAITALL);

  package->buffer = malloc(package->buffer_size);
  recv(socket, (package->buffer), package->buffer_size, MSG_WAITALL);

  return package;
}
