#include <stdio.h>
#include <stdlib.h>

#include "utilsCpu.h"

char * ip_memoria_cpu;
char * puerto_memoria;
char * ip_kernel;
char * puerto_kernel_dispatch;
char * puerto_kernel_interrupt;
char * entradas_TLB;
char * reemplazo_TLB;
char * entradas_cache;
char * reemplazo_cache;
char * retardo_cache;
char * log_level;

void read_configs_cpu (t_config * config){

ip_memoria_cpu= config_get_string_value(config, "IP_MEMORIA_CPU");
puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
ip_kernel = config_get_string_value(config, "IP_KERNEL");
puerto_kernel_dispatch = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
puerto_kernel_interrupt = config_get_string_value(config, "PUERTO_KERNEL_INTERRUPT");
entradas_TLB = config_get_string_value(config, "ENTRADAS_TLB");
reemplazo_TLB = config_get_string_value(config, "REEMPLAZO_TLB");
entradas_cache = config_get_string_value(config, "ENTRADAS_CACHE");
reemplazo_cache = config_get_string_value(config, "REEMPLAZO_CACHE");
retardo_cache = config_get_string_value(config, "RETARDO_CACHE");
log_level = config_get_string_value(config, "LOG_LEVEL");

}

int main(int argc, char * argv[] ) {
    if (argc < 2) {
        fprintf(stderr,"Error: No se pudo poner el identificador\n");
        return EXIT_FAILURE;
    }

    char * id_cpu = argv[1];
    printf("El identificador de la cpu es \n",id_cpu);
    

//crear funcion connect


    t_config * config = config_create("cpu.config");
read_configs_cpu(config);
connect_cpu_kernel(ip_kernel, puerto_kernel_dispatch);
connect_cpu_memory(ip_memoria_cpu,puerto_memoria);
return EXIT_SUCCESS;
}


/*

#include <stdio.h>
#include <stdlib.h>
#include <utils/functions.h>

int main(){

//Creamos el Socket

int client_socket;
client_socket = socket (AF_INET,SOCK_STREAM, 0);

//Especificamos una direccion

struct sockaddr_in server_address;
server_address.sin_family = AF_INET;
server_address.sin_port = htons(8082);
server_address.sin_addr.s_addr = INADDR_ANY;

//Realizo conexion

int status = connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address));

if (status == -1 ){

printf("No se pudo conectar a %s ",server_address.sin_port, "intentalo devuelta");
return -1;

}

//Envio String

char server_response[256];
recv(client_socket, &server_response, sizeof(server_response),0);
printf("El server envio esto: %s\n", server_response);



}
*/
