#include "tlb_y_cache.h"


void init_tlb_general(t_tlb_general * tlb, int num_entries, int replace_algortihm,t_log * logger){
    // validar los parametros
    if (tlb == NULL || num_entries <= 0)
    {
        log_error(logger, "Error: TLB o tamaño invalido\n");
        return -1;
    }
    // inicializamos los campos basicos
    tlb->num_entries = num_entries;
    tlb->replacement_algorithm = replace_algortihm;
    tlb->hits = 0;
    tlb->misses = 0;
    tlb->fifo_position = 0;
    tlb->lru_position = 0;
    tlb->access_time = 1; // le ponemos 1 por que es el tiempo de acceso por defecto
// Reservamos memoria para el array de las entradas
    tlb->entries = malloc(sizeof(t_tlb_entry) * num_entries); // lo multiplicamos por num_entries por que num_entries es el numero de entradas que queremos en la tlb
    
    if (tlb->entries == NULL)
    {
        log_error(logger, "Error: no se pudo reservar la memoria\n");
        return -1;
    }
    // Inicializamos cada entrada de la tlb con un for
    for (int i = 0; i < num_entries;i++)
    {
        tlb->entries[i].page_number = 0;
        tlb->entries[i].frame_number = 0;
        tlb->entries[i].valid = false;
        tlb->entries[i].timestamp = 0;
        tlb->entries[i].pid_tlb = 0;
    }
    log_info(logger, "TLB se ha inicializado de manera correcta  Entradas: %d , Algoritmo: %s", num_entries, replace_algortihm == FIFO ? "FIFO" : "LRU"); 
    return 0; // no retornamos exit_failure o exit_success, por que lo usamos solamente cuando necesitamos terminar el programa
    
}
void init_cache_general(t_cache_general * cache, int num_entries, int replace_algortihm,t_log * logger)
{
    // validamos los parametros como hicimos con la tlb
    if(cache == NULL || num_entries <= 0)
    {
        log_error(logger,"Error: El cache o la cantidad de las entrdas es invalida");
        return -1;
    }
    // inicializacion de los campos basicos
    cache->num_entries = num_entries;
    cache->replacement_algorithm = replace_algortihm;
    cache->hits = 0;
    cache->misses = 0;
    cache->delay = 1; // el tiempo de acceso que se da por defecto
    cache->write_policy = WRITE_THROUGH;
    cache->read_policy = READ_THROUGH;
    
     // reservamos la memoria para el array de las entradas
    cache->entries = malloc(sizeof(t_cache_entry) * num_entries);
    if(cache->entries == NULL)
    {
        log_error(logger,"Hubo un error: No se pudo reservar memoria para las entradas de cache");
        return -1;   
    } 
    // inicializamos cada una de las entradas del cache con el for
    for(int i = 0; i < num_entries;i++)
    {
        cache->entries[i].address = 0;
        cache->entries[i].data = 0;
        cache->entries[i].valid = false;
        cache->entries[i].dirty = false;
        cache->entries[i].pid_cache = 0;
        cache->entries[i].timestamp = 0;
    }
    log_info(logger,"Se pudo inicializar la cache de manera correcta Entradas: %d , Algoritmo: %s", num_entries, replace_algortihm == FIFO ? "FIFO" : "LRU",cache->delay);
    return 0;
}

int search_tlb(t_tlb_general * tlb, int page_number_tlb, int pid_tlb _general)