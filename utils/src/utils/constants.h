
#define CONSTANTS_H
#include <stddef.h>




typedef enum{

   KERNEL,
   MEMORIA,
   IO,
   CPU

}ID;

typedef struct {
	ID module;
	int socket;
}Handshake;

//Kernel


//CPU


//Memoria


//IO