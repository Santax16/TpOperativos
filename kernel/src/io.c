// #include "io.h"

// void *init_listen_io(){
    
//     // Hay que hacer el codigo de la creacion y coneccion del socket

//     while(1){
//         int socket_io = accept(server_socket, NULL, NULL);
        
//         if(socket_io < 0){
//             log_error(logger, "Error al aceptar conexion IO");
//             continue;
//         }
        

//         char *io_name = malloc(32);
//         recv(socket_io, io_name, 32, MSG_WAITALL);
//         log_info(logger1, "Se conectó el dispositivo IO: %s", io_name);
//         manage_io_connection(socket_io, io_name);
//     }

//     //close(server_socket);
//     return NULL;
// }

// void manage_io_connection(int socket_io, char *io_name){
//     t_io_devices* io_device = malloc(sizeof(t_io_devices));
//     io_device->io_name = io_name;
//     io_device->socket_io = socket_io;
//     io_device->blocked_process = queue_create();
//     io_device->free = true;

//     list_add(t_io_devices, io_device);

//     pthread_t io_thread;
//     pthread_create(&io_thread, NULL, wait_end_of_io, io_device);
//     pthread_detach(io_thread);
// }

// void *wait_end_of_io(void* arg){
//     t_io_devices* io_device = (t_io_devices*) arg;

//     while(1){
//         // Esperar a que un proceso se bloquee en el IO
//         sem_wait(io_device->blocked_process);
//         log_info(logger1, "Proceso %d bloqueado en el dispositivo IO: %s", io_device->blocked_process, io_device->io_name);

//         // Simular el tiempo de IO
//         sleep(2);

//         // Desbloquear el proceso
//         sem_post(io_device->blocked_process);
//         log_info(logger1, "Proceso %d desbloqueado del dispositivo IO: %s", io_device->blocked_process, io_device->io_name);
//     }

//     return NULL;
// }
