#include"utilsServer.h"
#include <commons/config.h>
#include <utils/functions.h>

t_log* logger;
char *ip_memoria;
char *ip_cpu;
char *puerto_memoria;
char *puerto_escucha;
char *puerto_cpu_dispatch;
char *puerto_cpu_interrupt;

void read_configs_kernel(t_config * config){

    ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    ip_cpu = config_get_string_value(config, "IP_CPU");
    puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    puerto_cpu_dispatch = config_get_string_value(config, "PUERTO_CPU_DISPATCH");
    puerto_cpu_interrupt = config_get_string_value(config, "PUERTO_CPU_INTERRUPT");
    puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");

}

int start_memoria_as_server(void){
    int server_socketM = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in direccion_servidor;
    direccion_servidor.sin_family = AF_INET;
    direccion_servidor.sin_port = htons(8003);
    direccion_servidor.sin_addr.s_addr = INADDR_ANY;

    bind(server_socketM, (void*) &direccion_servidor, sizeof(direccion_servidor));
    listen(server_socketM, 10);

    printf("Memoria esperando conexiones...\n");

    while(1){
        int cliente_socket1 = accept(server_socketM, NULL, NULL);

        op_code code; 
        recv(cliente_socket1, &code, sizeof(op_code), 0);

        switch (code){
            case HANDSHAKE_CPU:
            printf("Se conecto CPU \n");
            break;

            case HANDSHAKE_KERNEL:
            printf("Se conecto KERNEL \n");
            break;

            default: 
            printf("Código desconocido\n");
        }
        close (cliente_socket1);
    }
    close(server_socketM);
    return 0; 
}

int start_kernel_as_server(void)
{
	
	int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in direccion_servidor;
    direccion_servidor.sin_family = AF_INET;
    direccion_servidor.sin_port = htons(8002);
    direccion_servidor.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (void*)&direccion_servidor, sizeof(direccion_servidor));
    listen(server_socket, 10);

    printf("Kernel esperando conexiones...\n");

    while (1) {
        int cliente_socket = accept(server_socket, NULL, NULL);

        op_code codigo;
        recv(cliente_socket, &codigo, sizeof(op_code), 0);

        switch (codigo) {
            case HANDSHAKE_IO:
                printf("Se conectó IO\n");
                break;
            case HANDSHAKE_CPU:
                printf("Se conectó CPU\n");
                break;
            // case HANDSHAKE_CONSOLA:
            //    printf("Se conectó Consola\n");
            //   break;
			case HANDSHAKE_KERNEL:
                printf("Se conectó KERNEL\n");
                break;
			case HANDSHAKE_MEMORIA:
                printf("Se conectó MEMORIA\n");
                break;
            default:
                printf("Código desconocido\n");
        }

        close(cliente_socket);
    }

    close(server_socket);
    return 0;
}

int esperar_cliente(int socket_servidor)
{
	// Quitar esta línea cuando hayamos terminado de implementar la funcion
     
	// Aceptamos un nuevo cliente
	int socket_cliente = accept(socket_servidor, NULL, NULL );
	log_info(logger, "Se conecto un cliente! %d",socket_servidor);
	

	return socket_cliente;
}

t_log* create_logger(char *path, char *process_name ){

  t_log *nuevo_logger = log_create(path, process_name, false, LOG_LEVEL_INFO);
    
	if (nuevo_logger == NULL)
    {
        perror("Hubo error a intentar inciar el logger");
        exit(EXIT_FAILURE);
    }
    return nuevo_logger;
}


int recibir_operacion(int socket_cliente)
{
	int cod_op;
	if(recv(socket_cliente, &cod_op, sizeof(int), MSG_WAITALL) > 0)
		return cod_op;
	else
	{
		close(socket_cliente);
		return -1;
	}
}

void* recibir_buffer(int* size, int socket_cliente)
{
	void * buffer;

	recv(socket_cliente, size, sizeof(int), MSG_WAITALL);
	buffer = malloc(*size);
	recv(socket_cliente, buffer, *size, MSG_WAITALL);

	return buffer;
}

void recibir_mensaje(int socket_cliente)
{
	int size;
	char* buffer = recibir_buffer(&size, socket_cliente);
	log_info(logger, "Me llego el mensaje %s", buffer);
	free(buffer);
}

t_list* recibir_paquete(int socket_cliente)
{
	int size;
	int desplazamiento = 0;
	void * buffer;
	t_list* valores = list_create();
	int tamanio;

	buffer = recibir_buffer(&size, socket_cliente);
	while(desplazamiento < size)
	{
		memcpy(&tamanio, buffer + desplazamiento, sizeof(int));
		desplazamiento+=sizeof(int);
		char* valor = malloc(tamanio);
		memcpy(valor, buffer+desplazamiento, tamanio);
		desplazamiento+=tamanio;
		list_add(valores, valor);
	}
	free(buffer);
	return valores;
}
