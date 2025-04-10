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

