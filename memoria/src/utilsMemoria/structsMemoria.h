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

//struct para recibir instruccion 
typedef struct{
    int pid; 
    char **instrucion;
    int cant_instrucion;
    t_metrics *metrics; //lista de metricas para mostrar en la destruccion de un proceso 
    t_dictionary* page_table;
} t_process;


// agregar marcos 
typedef struct{
    t_bitarray* frames;
    int cant_frames;
    t_list* process;
    int cant_process;
    void* space_memory; 
}t_memory;

// //Struct para entrada de tabla de paginas 
// typedef struct {
//     int frame; 
//     bool is_present; // 1 si esta presente, 0 si se encuentra en swap
// }t_page_entry;

// //Struct para la tabla de paginas
// // typedef struct{
// //     t_page_entry **entries;
// // } t_page_table;



// t_process* p1 = malloc(sizeof(t_process));
// p1->pid = 1;
// // ... completar resto ...

// t_list* process_list = list_create();
// list_add(process_list, p1);
