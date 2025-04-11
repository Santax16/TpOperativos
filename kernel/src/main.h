#include<stdio.h>
#include<stdlib.h>
#include<commons/config.h>
#include<sys/socket.h>
#include<utils/functions.h>
#include <commons/config.h>
#include <utils/log.h>


t_log* logger;
char *ip_memoria;
char *ip_cpu;
char *puerto_memoria;
char *puerto_escucha;
char *puerto_cpu_dispatch;
char *puerto_cpu_interrupt;

void read_configs_kernel(t_config * config);

    