#include <stdio.h>      
#include <stdlib.h>     
#include <stdbool.h>    
#include <time.h>       // Para time() en los timestamps
#include <string.h> 

#ifndef TLB_Y_CACHE_H
#define TLB_Y_CACHE_H

#define FIFO 0
#define LRU 1
// Definimos las estructuras necesarias para la TLB y la Cache (Una para cada una de las entradas de tlb y cache. Y las otras dos para la TLB general y la cache General )
typedef struct {
    int page_number; // numero de la pagina
    int frame_number; // numero del frame
    bool valid; //se indica si la entrada es valida
    time_t timestamp; //sirve para buscar la ultima vez que se uso la entrada
    int pid_tlb; //id del proceso de la TLB
     } t_tlb_entry; // estructura de una entrada de la TLB 

typedef struct {
    int size; // tamaño de la TLB
    int replacement_algorithm; // algoritmo de reemplazo
    int hits; // cantidad de aciertos
    int misses; // cantidad de fallos
    int fifo_position; // posicion de FIFO
    int lru_position; // posicion de LRU
    int access_time; // tiempo de acceso 
    t_tlb_entry * entries; // array de las entradas de la TLB
    } t_tlb_general; // estructura de la TLB general

typedef struct {
    int address; // direccion de memoria
    int pid_cache; //id del proceso de la cache
    int data; //datos de la cache
    bool valid; // indicamos si la entrada es valida
    bool dirty; // indicamos si la entrada esta modificada
    time_t timestamp; // timestamp de la ultima vez que se uso la entrada
} t_cache_entry; // estructura de una entrada de la cache

typedef struct {
    int size; // tamaño de la cache
    int replacement_algorithm; // algoritmo de reemplazo (FIFO o LRU)
    int hits;
    int misses; 
    int delay; // tiempo de espera
    int write_policy; //  escritura (FIFO o LRU)
    int read_policy; // lectura (FIFO o LRU)
    t_cache_entry * entries; // array de las entradas de la cache
} t_cache_general; // estructura de la cache general

// Funciones de inicializacion
void init_tlb_general(t_tlb_general * tlb, int size, int replacement_algorithm); // inicializa la TLB (Puntero a la TLB,tamaño de la TLB, Algoritmo de reemplazo)
void init_cache_general(t_cache_general * cache, int size, int replacement_algorithm); // inicializa la cache (Puntero a la cache, tamaño de la cache, Algoritmo de reemplazo)
// Funciones de reemplazo
int search_tlb(t_tlb_general * tlb, int page_number_tlb, int pid_tlb_general); // busca en la TLB (Puntero a la TLB, numero de pagina, id del proceso de la TLB)
char * search_cache(t_cache_general * cache, int address_cache, int pid_cache_general); // busca en la cache (Puntero a la cache, direccion de memoria, id del proceso de la cache)
// Funciones de actualizacion
void update_tlb(t_tlb_general * tlb,int page_number_tlb, int frame_number_tlb,int pid_tlb_general); // actualiza la TLB (Puntero a la TLB, numero de pagina, numero de frame, id del proceso de la TLB) 
void update_cache(t_cache_general * cache, int address_cache, char * data_cache, size_t data_size,int pid_cache_general); // actualiza la cache (Puntero a la cache, direccion de memoria, datos de la cache, tamaño de los datos, id del proceso de la cache)
// Funciones para liberar memoria
void free_tlb(t_tlb_general * tlb); // libera la memoria de la TLB 
void free_cache(t_cache_general * cache); // libera la memoria de la cache

#endif // TLB_Y_CACHE_H