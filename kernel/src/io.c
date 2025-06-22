#include "io.h"
#include "global.h"
#include <utils/structsKernel.h>
#include <utilsKernel/planificacion.h>


t_list *devices_list;
t_list *cpu_list;

void start_lists(){

   cpu_list = list_create();
   devices_list = list_create();
}

void *init_listen_io(int server_socket){
    
    while(1){

    int client_socket;
    client_socket = accept(server_socket, NULL, NULL);

    ID handshake;
    uint32_t resultOk = 0;
    uint32_t resultError = -1;

    recv(client_socket, &handshake, sizeof(uint32_t), MSG_WAITALL);

    if(handshake != HANDSHAKE_IO){
        log_error(loggerKernel, "Handshake incorrecto: %d", handshake);
        close(kernel_io_socket);
        continue;
    }
    
    t_package * package = receive_package_with_interrupt_reason(client_socket);
    t_buffer_DEVICE_TIME_kernel *buffer = deserialize_buffer_DEVICE_TIME_kernel(package->buffer);

    log_debug(loggerKernel, "Se conectó el dispositivo IO: %s", buffer->io_name);

    manage_io_connection(kernel_io_socket, buffer->io_name);
    } 

}
    
void manage_io_connection(int io_socket, char *io_name){
    
    t_io_devices* io_device = malloc(sizeof(t_io_devices));
    io_device->io_name = strdup(io_name);
    io_device->io_socket = io_socket;
    io_device->blocked_process = queue_create();
    io_device->free = true;

    pthread_mutex_lock(&mutex_io);
    list_add(devices_list, io_device);
    pthread_mutex_unlock(&mutex_io);
    
    log_debug(loggerKernel, "Tamaño de la lista: %d", list_size(devices_list));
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
