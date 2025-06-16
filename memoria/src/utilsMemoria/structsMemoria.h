#include <commons/collections/dictionary.h>
#include <commons/bitarray.h>
#include <stdio.h>
#include <stdlib.h>
#include <utils/structsKernel.h>

//struct para recibir instruccion 
typedef struct{
    int pid; 
    char **instrucion;
    int cant_instrucion;
    t_dictionary* page_table;
} t_process;

// agregar marcos 
typedef struct{
    t_bitarray *marks;
    int cant_marks;
    t_list *process;
    int cant_process;
    void* space_memory; 
}t_memory;



// t_process* p1 = malloc(sizeof(t_process));
// p1->pid = 1;
// // ... completar resto ...

// t_list* process_list = list_create();
// list_add(process_list, p1);
