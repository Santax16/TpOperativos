#include "io.h"
#include "global.h"
#include <utils/structsKernel.h>
#include <utilsKernel/planificacion.h>

pthread_mutex_t mutex_io;

t_list *devices_list;

int io_socket;

void start_lists(){

   devices_list = list_create();
}

void *init_listen_io(void* arg){
    
    char* port = (char*) arg;
    loggerKernel = log_create("kernel.log","kernel",1, LOG_LEVEL_INFO);
    int err;
    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    err = getaddrinfo(NULL, port, &hints, &server_info);
    if (err != 0) {
        log_error(loggerKernel, "getaddrinfo falló: %s", gai_strerror(err));
        return NULL;
    }

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_info(loggerKernel, "[KERNEL] Esperando conexiones de IO");

    while(1){

         io_socket = accept(server_socket, NULL, NULL);
        
        if(io_socket < 0){
            log_error(loggerKernel, "Error al aceptar conexión IO");
            continue;
        }

        ID handshake;
        recv(io_socket, &handshake, sizeof(ID), MSG_WAITALL);
        
        if(handshake != HANDSHAKE_IO){
            log_error(loggerKernel, "Handshake incorrecto: %d", handshake);
            close(io_socket);
            continue;
        }

        int length;
        recv(io_socket, &length, sizeof(int), MSG_WAITALL);

        char *io_name = malloc(length);
        recv(io_socket, io_name, length, MSG_WAITALL);

        log_info(loggerKernel, "Se conectó el dispositivo IO: %s", io_name);
        manage_io_connection(io_socket, io_name);
    }

    return NULL;
}

void manage_io_connection(int io_socket, char *io_name){
    
    t_io_devices* io_device = malloc(sizeof(t_io_devices));
    io_device->io_name = io_name;
    io_device->io_socket = io_socket;
    io_device->blocked_process = queue_create();
    io_device->free = true;

    pthread_mutex_lock(&mutex_io);
    list_add(devices_list, io_device);
    pthread_mutex_unlock(&mutex_io);
    
    log_info(loggerKernel, "Tamaño de la lista: %d", list_size(devices_list));
    // pthread_t io_thread;
    // pthread_create(&io_thread, NULL, wait_end_of_io, io_device);
    // pthread_detach(io_thread);
}

// void *wait_end_of_io(void* arg){
    
//     t_io_devices* io_device = (t_io_devices*) arg;

//     while(1){
//         // Esperar a que un proceso se bloquee en el IO
//         sem_wait(io_device->blocked_process);
//         log_info(loggerKernel, "Proceso %d bloqueado en el dispositivo IO: %s", io_device->blocked_process, io_device->io_name);
//         // Simular el tiempo de IO
//         sleep(2);
//         // Desbloquear el proceso
//         sem_post(io_device->blocked_process);
//         log_info(loggerKernel, "Proceso %d desbloqueado del dispositivo IO: %s", io_device->blocked_process, io_device->io_name);
//     }

//     return NULL;
// }
