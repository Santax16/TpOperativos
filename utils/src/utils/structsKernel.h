#ifndef STRUCTS_KERNEL_H
#define STRUCTS_KERNEL_H
#include <stdlib.h>
#include <stdio.h>

typedef enum {
    HANDSHAKE_IO,
    HANDSHAKE_CPU,
    HANDSHAKE_KERNEL,
    HANDSHAKE_MEMORIA
} ID;

typedef struct {
    char* port;
    char* type; // "DISPATCH" o "INTERRUPT"
} server_args_t;

typedef struct {
    int size;
    char* pseudocode_file;
} t_long_term_args;

typedef struct{
    char *ip;
    char *port;
}t_memory_args;

#endif // STRUCTS_KERNEL_H