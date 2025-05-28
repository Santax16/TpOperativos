#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <commons/collections/queue.h>
#include <sys/socket.h>

typedef struct {
    char* io_name;
    int socket_io;
    t_queue *blocked_process;
    bool free;
} t_io_devices;

void start_lists();
void *init_listen_io(void *arg);
void manage_io_connection(int socket_io, char *io_name);
void *wait_end_of_io(void* arg);