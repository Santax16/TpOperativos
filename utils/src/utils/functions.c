#include "functions.h"
#include <commons/config.h>

t_log *logger;

t_log *start_logger_kernel(char *path, char *process_name)
{
    t_log *new_logger = log_create(path, process_name, false, LOG_LEVEL_INFO);
    if (new_logger == NULL)
    {
        perror("Hubo error a intentar inciar el logger");
        exit(EXIT_FAILURE);
    }
    return new_logger;
}

t_config *start_config(char *path)
{
    t_config *new_config = config_create(path);
    if (new_config == NULL)
    {
        perror("Hubo error a intentar inciar la configuracion");
        exit(EXIT_FAILURE);
    }
    return new_config;
}

//Iniciamos el servidor
int start_server(char *port, t_log *logger)
{
    int socket_server;
    struct addrinfo hints, *servinfo, *p;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, PORT, &hints, &servinfo);

    // Creamos el socket de escucha del servidor
    int fd_listen = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    // Asociamos el socket a un puerto
    bind(fd_listen, servinfo->ai_addr, servinfo->ai_addrlen);
    // Escuchamos las conexiones entrantes
    listen(fd_listen, SOMAXCONN);

    freeaddrinfo(servinfo);
    log_trace(logger, "Listo para escuchar a mi cliente");

    return fd_listen;
}

// Crea el Handshake y la conexion entre los modulos
int handshakeWITHconnection(char *ip, char *port, ID module, char *dest, t_log *logger)
{
    int server_fd = start_server(ip, port);
    log_info(logger, "CONNECTION & HANDSHAKE EN PUERTO %s", port);

    if (server_fd == -1)
    {

        log_error(logger, "No se pudo crear la conexion a %s", port, "intentalo devuelta");
        return -1;
    }

    int handshake = module;
    int result;

    send(server_fd, &handshake, sizeof(handshake), 0);
    recv(server_fd, &result, sizeof(result), MSG_WAITALL);

    if (result < 0)
    {

        log_error(logger, "No se pudo conectar al puerto %s", dest, "intentalo devuelta");
        return -1
    }
    else
    {

        log_info(logger, "Conectado correctamente al %s ", dest);
    }

    return server_fd;
}

//Esperamos que el cliente se conecte
Handshake wait_client(int socket_servidor, t_log *logger){
    
    // Aceptamos un nuevo cliente
    int socket_cliente;
    socket_cliente = accept(socket_servidor, NULL, NULL);

    uint32_t handshake;
    uint32_t resultOk = 0;
    uint32_t resultError = -1;
    Handshake handshakeCliente;
    recv(socket_cliente, &handshake, sizeof(uint32_t), MSG_WAITALL);

    if (socket_cliente == -1) {
        log_error(logger, "Error al aceptar un nuevo cliente");
        send(socket_cliente, &resultError, sizeof(uint32_t), 0);
    } else {
        log_info(logger, "Se conecto un cliente!");
        send(socket_cliente, &resultOk, sizeof(uint32_t), 0);
    }

    handshakeCliente.modulo = handshake;
    handshakeCliente.socket = socket_cliente;

    return handshakeCliente;
}


int recive_operation(int socket_client)
{
    int cod_op;
    if (recv(socket_client, &cod_op, sizeof(int), MSG_WAITALL) > 0)
        return cod_op;
    else
    {
        close(socket_client);
        return -1;
    }
}

void *recive_buffer(int *size, int socket_client)
{
    void *buffer;

    recv(socket_client, size, sizeof(int), MSG_WAITALL);
    buffer = malloc(*size);
    recv(socket_client, buffer, *size, MSG_WAITALL);

    return buffer;
}

void recive_message(int socket_client)
{
    int size;
    char *buffer = recive_buffer(&size, socket_client);
    log_info(logger, "Me llego el mensaje %s", buffer);
    free(buffer);
}

t_list *recive_package(int socket_client)
{
    int size;
    int displacement = 0;
    void *buffer;
    t_list *values = list_create(); // aca defino "values" que es lo que devuele la funcion
    int tamanio;                    // Lo dejamos en argentino xq ya hay otra que se llama "size"

    buffer = recive_buffer(&size, socket_client);
    while (displacement < size)
    {
        memcpy(&tamanio, buffer + displacement, sizeof(int));
        displacement += sizeof(int);
        char *value = malloc(tamanio); // aca declaro "value" que es el espacio de memoria que se reserva a "tamanio"
        memcpy(value, buffer + displacement, tamanio);
        displacement += tamanio;
        list_add(values, value);
    }
    free(buffer);
    return values;
}

void *serialize_package(t_package *package, int bytes)
{
    void *magic = malloc(bytes);
    int displacement = 0;

    memcpy(magic + displacement, &(package->code_operation), sizeof(int));
    displacement += sizeof(int);
    memcpy(magic + displacement, &(package->buffer->size), sizeof(int));
    displacement += sizeof(int);
    memcpy(magic + displacement, package->buffer->stream, package->buffer->size);
    displacement += package->buffer->size;

    return magic;
}

//------------------------------ACA ARRANCAN LAS FUNCIONES DE CLIENTE------------------------------//

int create_conexion(char *ip, char *port)
{
    struct addrinfo hints;
    struct addrinfo *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(ip, port, &hints, &server_info);

    // Ahora vamos a crear el socket.
    int fd_conexion = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

    // Ahora que tenemos el socket, vamos a conectarlo
    connect(fd_conexion, server_info->ai_addr, server_info->ai_addrlen);

    freeaddrinfo(server_info);

    return fd_conexion;
}

void send_menssage(char *message, int socket_client)
{
    t_package *package = malloc(sizeof(t_package));

    package->code_operation = MESSAGE;
    package->buffer = malloc(sizeof(t_buffer));
    package->buffer->size = strlen(message) + 1;
    package->buffer->stream = malloc(package->buffer->size);
    memcpy(package->buffer->stream, message, package->buffer->size);

    int bytes = package->buffer->size + 2 * sizeof(int);

    void *a_send = serialize_package(package, bytes);

    send(socket_client, a_send, bytes, 0);

    free(a_send);
    delete_package(package);
}

void create_buffer(t_package *package)
{
    package->buffer = malloc(sizeof(t_buffer));
    package->buffer->size = 0;
    package->buffer->stream = NULL;
}

t_package *create_package(void)
{
    t_package *package = malloc(sizeof(t_package));
    package->code_operation = PACKAGE;
    create_buffer(package);
    return package;
}

void agregate_to_package(t_package *package, void *value, int tamanio)
{
    package->buffer->stream = realloc(package->buffer->stream, package->buffer->size + tamanio + sizeof(int));

    memcpy(package->buffer->stream + package->buffer->size, &tamanio, sizeof(int));
    memcpy(package->buffer->stream + package->buffer->size + sizeof(int), value, tamanio);

    package->buffer->size += tamanio + sizeof(int);
}

void send_package(t_package *package, int socket_client)
{
    int bytes = package->buffer->size + 2 * sizeof(int);
    void *a_send = serialize_package(package, bytes);

    send(socket_client, a_send, bytes, 0);

    free(a_send);
}

void delete_package(t_package *package)
{
    free(package->buffer->stream);
    free(package->buffer);
    free(package);
}

void release_conexion(int socket_client)
{
    close(socket_client);
}
