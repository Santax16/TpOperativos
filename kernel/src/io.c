#include "io.h"
#include "global.h"
#include <utils/structsKernel.h>
#include <utilsKernel/planificacion.h>

pthread_t wait_end_of_io_thread;

t_list *devices_list;

void start_lists(){
    
   devices_list = list_create();
}

void *init_listen_io(int server_socket){
    
    while(1){

        int client_socket;
        client_socket = accept(server_socket, NULL, NULL);
        ID handshake;

        recv(client_socket, &handshake, sizeof(uint32_t), MSG_WAITALL);

        if(handshake != HANDSHAKE_IO){
            log_error(loggerKernel, "Handshake incorrecto: %d", handshake);
            close(kernel_io_socket);
            continue;
        }
        
        t_package * package = receive_package_with_interrupt_reason(client_socket);
        t_buffer_DEVICE_TIME_kernel *buffer = deserialize_buffer_DEVICE_TIME_kernel(package->buffer);

        log_debug(loggerKernel, "Se conectó el dispositivo IO: %s con socket: %d", buffer->io_name, client_socket);

        manage_io_connection(client_socket, buffer->io_name);
        free(buffer->io_name);
        free(buffer);
        free(package->buffer);
        free(package);
    } 

}
void *wait_end_of_io(t_io_devices* io_device){

    while(1){
        t_package *package = receive_package_with_interrupt_reason_safe(io_device->io_socket);

        if(package == NULL)
        {
            // log_error(loggerKernel, "IO %s con socket %d se deconecto\n", io_device->io_name, io_device->io_socket);
            end_process_io_disc(io_device);
            return NULL;
        }
    }
}

void manage_io_connection(int io_socket, char *io_name){
    
    t_io_devices* io_device = malloc(sizeof(t_io_devices));
    io_device->io_name = strdup(io_name);
    io_device->io_socket = io_socket;
    io_device->blocked_process = queue_create();
    io_device->free = 1;

    pthread_mutex_lock(&mutex_io);
    list_add(devices_list, io_device);
    pthread_mutex_unlock(&mutex_io);

    pthread_t io_thread;
    pthread_create(&wait_end_of_io_thread, NULL, wait_end_of_io, io_device);
    pthread_detach(wait_end_of_io_thread);
}