#include <utils/hello.h>
#include <utils/functions.h>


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
int fd_server;

void read_configs(t_config *config) {
    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    ip_cpu = config_get_string_value(config, "IP_CPU");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_cpu_dispatch = config_get_string_value(config, "PUERTO_CPU_DISPATCH");
    puerto_cpu_interrupt = config_get_string_value(config, "PUERTO_CPU_INTERRUPT");
    puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");
}

int main() {

    logger = start_logger_kernel("kernel.log", "Kernel");
    config = start_config("kernel.config");
    read_configs(config);
    log_info(logger, "[KERNEL] Escuchando en puerto %s",puerto_escucha);

resultHandshakeDispatch = handshakeWITHconnection(ip_cpu, puerto_cpu_dispatch , KERNEL , "cpu",logger);
resultHandshakeInterrupt =handshakeWITHconnection(ip_cpu, puerto_cpu_interrupt, KERNEL, "cpu", logger);

 fd_server = start_server(puerto_escucha, logger);
 wait_client(fd_server, logger);
}
