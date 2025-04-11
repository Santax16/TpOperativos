
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "utils/functions.h"

int main() {
    start_kernel_as_server();
}


/*
void connect_kernel(void)
{
    t_log * logger = create_logger("kernel.log", "Kernel");
    t_config * config = iniciar_config("cpu.config");
    read_configs_cpu(config);

    int socket_kernel = crear_conexion(ip_kernel , "8002");

    if (socket_kernel == -1) {
       log_info(logger, "No se pudo conectar al Kernel\n");
        return 1;
    }

    op_code1 handshake = HANDSHAKE_CPU;
    send(socket_kernel, &handshake, sizeof(op_code1), 0);

    log_info(logger, "Handshake CPU enviado al Kernel\n");

    close(socket_kernel);
    return 0;
}
*/ 
