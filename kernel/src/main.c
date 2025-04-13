
#include <utilsKernel.h>

char *ip_memoria;
char *puerto_memoria;
char *puerto_escucha_dispatch;
char *puerto_escucha_interrupt;
char *puerto_escucha_io;
char *algoritmo_planificacion;
char *algoritmo_cola_new;
char *alfa;
char *tiempo_suspension;
char *log_level;

void read_configs_kernel(t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_escucha_dispatch = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH");
    puerto_escucha_interrupt = config_get_string_value(config, "PUERTO_ESCUCHA_INTERRUPT");
    puerto_escucha_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO");
    algoritmo_planificacion = config_get_string_value(config, "ALGORITMO_PLANIFICACION");
    algoritmo_cola_new = config_get_string_value(config, "ALGORITMO_COLA_NEW");
    alfa = config_get_string_value(config, "ALFA");
    tiempo_suspension = config_get_string_value(config, "TIEMPO_SUSPENSION");
    log_level = config_get_string_value(config,"LOG_LEVEL");

}

int main() {

    t_config *config = config_create("kernel.config");
    read_configs_kernel(config);
    connect_kernel_memory(ip_memoria,puerto_memoria);
    start_kernel_as_server(puerto_escucha_dispatch);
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
