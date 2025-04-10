#include <utils/hello.h>
#include <utils/functions.h>
#include <utils/log.h>

char *ip_memoria;
char *ip_cpu;
char *puerto_memoria;
char *puerto_escucha;
char *puerto_cpu_dispatch;
char *puerto_cpu_interrupt;
int resultHandshakeMemoria;
int resultHandshakeDispatch;
int resultHandshakeInterrupt;

//Conexiones
int fd_client1;
t_config* config;

void read_configs(t_config *config) {
    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    ip_cpu = config_get_string_value(config, "IP_CPU");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_cpu_dispatch = config_get_string_value(config, "PUERTO_CPU_DISPATCH");
    puerto_cpu_interrupt = config_get_string_value(config, "PUERTO_CPU_INTERRUPT");
    puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");
}

int main() {
 int logger = log_create("client.log", "client", true, LOG_LEVEL_INFO);
 fd_client1 = create_conexion(ip_cpu,puerto_escucha);
 log_info(logger, "Me conecte a KERNEL %d");

}
