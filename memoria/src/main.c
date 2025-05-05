#include <utils/hello.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "utilsMemoria.h"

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

}

int main(){

    logger = log_create("memoria.log","MEMORIA",1,LOG_LEVEL_INFO);
    t_config * config = config_create("memoria.config");
    read_configs_memory(config);
    start_memoria_as_server(puerto_escucha);
    log_destroy(logger);
}