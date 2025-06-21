#ifndef STRUCTS_MEMORIA_H
#define STRUCTS_MEMORIA_H

#include <commons/collections/dictionary.h>
#include <commons/bitarray.h>
#include <stdio.h>
#include <stdlib.h>
#include <utils/structsKernel.h>

//Struct para el listado de  metricas 
typedef struct{
    int cant_access_page_table;
    int cant_request_instruction;
    int cant_read_memory;
    int cant_write_memory;
    int cant_drop_swap;
    int cant_upload_memory;
} t_metrics;

typedef struct{
    int frame;
    bool present; 
} t_page_entry; 

typedef struct {
    t_list* entries;
    // bool is_end;
} t_page_table; 

//struct para recibir instruccion 
typedef struct{
    int pid; 
    char **instructions;
    int cant_instructions;
    t_metrics *metrics;
    t_page_table *page_table;
} t_process;


// agregar marcos 
typedef struct{
    t_bitarray* frames;
    int cant_frames;
    t_list* process;
    int cant_process;
    void* space_memory; 
}t_memory;

// typed


#endif // STRUCTS_MEMORIA_H