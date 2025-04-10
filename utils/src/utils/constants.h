#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <stddef.h>



typedef enum{

   KERNEL,
   MEMORIA,
   IO,
   CPU

}ID;

typedef struct {
	ID modulo;
	int socket;
} Handshake;

//Kernel


//CPU


//Memoria


//IO