#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "utilsMemoria.h"

int PAGE_TAM = 0;

pthread_t handle_package_kernel_thread;
pthread_t handle_package_cpu_thread;

t_log* loggerMemoria;
t_config* configMemoria;

int cpu_socket;
int kernel_socket;
int server_socket;

char* puerto_escucha;
char* tam_memoria;
char* tam_pagina;
char* entradas_por_tabla;
char* cantidad_niveles;
char* retardo_memoria;
char* path_swapfile;
char* retardo_swap;
char* log_level;
char* dump_path;
char* path_instrucciones;

void read_configs_memory (t_config * config){

 puerto_escucha = config_get_string_value(config,"PUERTO_ESCUCHA");
 tam_memoria = config_get_string_value(config,"TAM_MEMORIA");
 tam_pagina = config_get_string_value(config,"TAM_PAGINA");
 entradas_por_tabla = config_get_string_value(config,"ENTRADAS_POR_TABLA");
 cantidad_niveles = config_get_string_value(config,"CANTIDAD_NIVELES");
 retardo_memoria = config_get_string_value(config,"RETARDO_MEMORIA");
 path_swapfile = config_get_string_value(config,"PATH_SWAPFILE");
 retardo_swap = config_get_string_value(config,"RETARDO_SWAP");
 log_level = config_get_string_value(config,"LOG_LEVEL");
 dump_path = config_get_string_value(config,"DUMP_PATH");
 path_instrucciones = config_get_string_value(config,"PATH_INSTRUCCIONES"); 

}

Handshake wait_conections_memory(int server_socket) {

    int client_socket;
    client_socket = accept(server_socket, NULL, NULL);

    uint32_t handshake;
    uint32_t resultOk = 0;
    uint32_t resultError = -1;
    Handshake clientHandshake;

    recv(client_socket, &handshake, sizeof(uint32_t), MSG_WAITALL);

    if (client_socket == -1) {
        log_error(loggerMemoria, "Error al aceptar un nuevo cliente");
        send(client_socket, &resultError, sizeof(uint32_t), 0);

    } else if (handshake == HANDSHAKE_CPU) {
        log_info(loggerMemoria, "Se conectó un CPU!");
        send(client_socket, &resultOk, sizeof(uint32_t), 0);

    } else if (handshake == HANDSHAKE_KERNEL) {
        log_info(loggerMemoria, "Se conectó un Kernel!");
        send(client_socket, &resultOk, sizeof(uint32_t), 0);

    } else {
        log_error(loggerMemoria, "Se conectó un cliente desconocido");
        send(client_socket, &resultError, sizeof(uint32_t), 0);
    }

    clientHandshake.module = handshake;
    clientHandshake.socket = client_socket;

    return clientHandshake;
}

void memory_handler(int socket) {
    while (1) {
        Handshake result = wait_conections_memory(socket);
        int module = result.module;
        int *client = malloc(sizeof(int));
        *client = result.socket;

        switch (module) {
            case HANDSHAKE_CPU:
                log_info(loggerMemoria, "## CPU Conectado - FD del socket: %d ", *client);
                cpu_socket = *client;
                // pthread_create(&handle_package_cpu_thread, NULL, handle_package_cpu, *client);
                // pthread_detach(handle_package_cpu_thread);
                break;

            case HANDSHAKE_KERNEL:
                log_info(loggerMemoria, "## Kernel Conectado - FD del socket: %d ", *client);
                kernel_socket = *client;
                // pthread_create(&handle_package_kernel_thread, NULL, handle_package_kernel, NULL);
                // pthread_detach(handle_package_kernel_thread);
                break;

            default:
                log_error(loggerMemoria, "## Conexión desconocida - FD del socket: %d ", *client);
                break;
        }
    }

    printf("Memoria inicializada, esperando hilos\n");
}

int main(){
    

    loggerMemoria = log_create ("memoria.log", "memoria", 1, LOG_LEVEL_TRACE);
    configMemoria = config_create("memoria.config");

    init_memory_list();
    read_configs_memory(configMemoria);
    
    server_socket = start_server(puerto_escucha, loggerMemoria);   

    log_info(loggerMemoria, "[MEMORIA] Escuchando en el puerto: %s", puerto_escucha);

    memory_handler(server_socket);

    
    config_destroy(configMemoria);
    log_destroy(loggerMemoria);
}