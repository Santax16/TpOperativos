#include "utilsMemoria.h"
#include <utils/globalUtils.h>

sem_t sem_memory_ready;

t_log * loggerUtils;

ID handshake;

void start_semaphores_memory(){

   sem_init(&sem_memory_ready,0,0);
}

int start_memoria_as_server(char *port)
{
    start_semaphores_memory();
    int err;
    struct addrinfo hints, *server_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    err = getaddrinfo(NULL, port, &hints, &server_info);

    int server_socket = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

    err = setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    err = bind(server_socket, server_info->ai_addr, server_info->ai_addrlen);
    err = listen(server_socket, SOMAXCONN);
    freeaddrinfo(server_info);

    log_info(loggerMemoria,"Memoria esperando conexiones...\n");

    while (1)
    {
        t_package *package;
        int client_socket = accept(server_socket, NULL, NULL);
        ID code;  
        recv(client_socket, &code, sizeof(ID), 0);

        switch (code)
        {
        case HANDSHAKE_IO:
            printf("Se conectó IO\n");
            break;
            
        case HANDSHAKE_CPU:
            printf("Se conectó CPU\n");
            // Creo hilos para recibir paquetes de CPU
            handshake = HANDSHAKE_CPU;
            pthread_t threadsCPU;
            pthread_create(&threadsCPU, NULL, wait_request_cpu, client_socket);
            pthread_detach(threadsCPU);
            break;

        case HANDSHAKE_KERNEL:
            log_info(loggerMemoria, "## Kernel Conectado - FD del socket: %d ", client_socket);
            log_info(loggerMemoria, "Se conectó KERNEL\n");
            // Creo los hilos para recibir paquetes de Kernel
            handshake = HANDSHAKE_KERNEL;
            send(client_socket,&handshake,sizeof(ID),0);
            pthread_t threadsKernel;
            pthread_create(&threadsKernel, NULL, handle_package_memory, client_socket);
            pthread_detach(threadsKernel);
            break;

        default:
            printf("Código desconocido\n");
        }
    }
    // log_destroy(logger);
    close(server_socket);
    return 0;
}

//Habria que crear funcion para leer el paquete y ver si la memoria tiene el espacio para el proceso
//lee paquete 

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket){
    
  t_config * config = config_create("memoria.config");
  read_configs_memory(config);

    int pid = data->PID;
    int size = data->size;
    char *path_file = data->path_file;

    log_info(loggerMemoria,"Recibido proceso - PID: %d, Tamaño: %d - File path %s\n", pid, size, path_file);

        if (size > atoi(tam_memoria)) {
            log_error(loggerMemoria, "No hay espacio para el proceso\n");
            send(socket, "FAIL", strlen("FAIL") + 1, 0); // Enviar respuesta
            return;
        }

        log_info(loggerMemoria, "OK - Proceso Puede Iniciar\n");
        send(socket, "OK", strlen("OK") + 1, 0); // Enviar respuesta
        //Crear estructura para el proceso
}


void *handle_package_memory (void * socket){
    
    loggerUtils = log_create("utils.log", "utils", 1, LOG_LEVEL_INFO);
    t_package *package = receive_package(socket);
    t_buffer_PID_SIZE_to_MEMORY* data = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);

    int pidKernel = data->PID; 
    int *path_file = data->path_file; 
    
    read_init_package_kernel(data,socket);
    read_instrucion(path_file, pidKernel);

    free(package->buffer);
    free(package);
    free(data);
    close(socket);
    log_destroy(loggerUtils);
    
    return NULL;
}


// ORDENAR DESPUES PARA NO CONFUNDIR 

char* jump_line(char* line){
    char* pos = strchr(line, '\n');
    if (pos) pos = '\0';
    return line;
}

//leo y devuelvo instrucion
char** read_path(const char *path_file, int* num_lines){
    FILE *f = fopen(path_file,"r");
    if(!f){
        log_error(loggerMemoria, "Error al abrir el archivo: %s\n", path_file);
        *num_lines = 0;
        return NULL;
    } 
    char **lines = NULL;
    char line[256];
    int cont = 0;
    // Contar las líneas del archivo
    while(fgets(line, sizeof(line),f)){
        jump_line(line);
        lines = realloc(lines, sizeof(char*) * (cont + 1));
        //reservo espacio y copio la línea
        lines[cont] = malloc(strlen(line) + 1);
        strcpy(lines[cont], line);
        cont++;
    }

    fclose(f);
    *num_lines = cont;
    return lines;
}

void read_instrucion(char* path, int pid){

    t_process *process = malloc(sizeof(t_process));
    process->pid = pid; 
    process->instrucion = read_path(path, &process->cant_instrucion);
    process->page_table = dictionary_create();

    printf("pid:%d\n", process->pid);
    printf("cant_instrucion:%d\n", process->cant_instrucion);
}


//Esperar peticion de CPU 
void wait_request_cpu(void * socket){
    
    while(1){
    t_package *package = receive_package(socket);
    if (package == NULL) {
        log_error(loggerMemoria, "Error al recibir el paquete de CPU, cierro hilo");
        close((int)socket);
        break;
    }
    if (package->buffer == NULL) {
        log_error(loggerMemoria, "El paquete recibido de CPU no contiene datos, cierro hilo");
        close((int)socket);
        break;
    }

    t_buffer_PID_PC_to_CPU *data = deserialize_buffer_PID_PC_to_CPU(package->buffer);
    int pid = data->PID;
    int pc = data->PC;
    }
}


