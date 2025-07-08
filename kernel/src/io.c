#include "io.h"
#include "global.h"
#include <utils/structsKernel.h>
#include <utilsKernel/planificacion.h>


t_list *devices_list;

void start_lists(){
    
   devices_list = list_create();
}

void *init_listen_io(int server_socket){
    
    while(1){

        int client_socket;
        client_socket = accept(server_socket, NULL, NULL);
        kernel_io_socket = client_socket;
        ID handshake;

        recv(client_socket, &handshake, sizeof(uint32_t), MSG_WAITALL);

        if(handshake != HANDSHAKE_IO){
            log_error(loggerKernel, "Handshake incorrecto: %d", handshake);
            close(kernel_io_socket);
            continue;
        }
        
        if(client_socket < 0)
        {
            log_error(loggerKernel, "Se deconecto la IO");
        }

        t_package * package = receive_package_with_interrupt_reason(client_socket);
        t_buffer_DEVICE_TIME_kernel *buffer = deserialize_buffer_DEVICE_TIME_kernel(package->buffer);

        log_debug(loggerKernel, "Se conectó el dispositivo IO: %s", buffer->io_name);

        manage_io_connection(kernel_io_socket, buffer->io_name);
        free(buffer->io_name);
        free(buffer);
        free(package->buffer);
        free(package);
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

    // pthread_t io_thread;
    // pthread_create(&pthread_io_thread, NULL, wait_end_of_io, io_device);
    // pthread_detach(io_thread);
}

// void *wait_end_of_io( t_io_devices* io_device){

//     while(1){
//         t_package *package = receive_package_with_interrupt_reason(io_device->io_socket);

//         if(package == NULL)
//         {
//             log_error(loggerKernel, "IO %s se deconecto\n", io_device->io_socket);
//             end_proccess_io_disc(io_device);
//         }
//     }
// }

// void *wait_end_of_io(void* arg){
    
//     t_io_devices* io_device = (t_io_devices*) arg;

//     while(1){
        
        // t_package *package = receive_package_with_interrupt_reason(io_device->io_socket);
        // t_buffer_PID_to_kernel_io * buffer_obt = deserialize_buffer_PID_to_kernel_io(package->buffer);
        
        // if (package == NULL){

        //     log_error(loggerKernel, "IO %s se desconecto", io_device->io_name);
        //     break;
        // }

        // log_info(loggerKernel, "## (%d) Finalizó IO y pasa a READY", buffer_obt->PID);
    
        // pthread_mutex_lock(&mutex_block_list);
        // t_PCB* pcb = list_remove_by_pid(block_list, buffer_obt->PID);
        // pthread_mutex_unlock(&mutex_block_list);

        // change_status(pcb, READY);
        
        // pthread_mutex_lock(&mutex_ready_list);
        // list_add(ready_list, pcb);
        // pthread_mutex_unlock(&mutex_ready_list);

        // sem_post(&sem_ready_list);
        
    //     pthread_mutex_lock(&io_blocked_mutex);
    //     if (!queue_is_empty(io_device->blocked_process)){
    //         t_io_blocked *next = queue_pop(io_device->blocked_process);
    //         pthread_mutex_unlock(&io_blocked_mutex);

    //         io_device->free = false;
        
    //         t_package *new_package = create_package(PACKAGE, SYSCALL_IO);
    //         t_buffer_IO_NAME_TIME_MS_SYSCALL_IO *buffer2 = malloc(sizeof(t_buffer_IO_NAME_TIME_MS_SYSCALL_IO));
    //         buffer2->pid = next->pid;
    //         buffer2->time_ms = next->time;

    //         int size_buffer;
    //         new_package->buffer = serialize_buffer_IO_NAME_TIME_MS_SYSCALL_IO(buffer2, &size_buffer);
    //         new_package->buffer_size = size_buffer;

    //         send_package(new_package, io_device->io_socket);

    //         free(next);
    //         } 
            
    //         else {
    //             pthread_mutex_unlock(&io_blocked_mutex);
    //             io_device->free = true;
    //         }
    // }

//     return NULL;
// }
