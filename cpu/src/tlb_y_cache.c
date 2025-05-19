#include "tlb_y_cache.h"
#include <commons/log.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Variables globales para configuración de paginación
int page_size;
int entries_per_table;
int page_levels;

void init_tlb_general(t_tlb_general* tlb, int num_entries, int replace_algortihm, t_log* logger) {
    if (tlb == NULL || num_entries <= 0) {
        log_error(logger, "Error: TLB inválida o número de entradas inválido");
        return;
    }

    tlb->entries_count = num_entries;
    tlb->replacement_algorithm = replace_algortihm;
    tlb->fifo_position = 0;
    tlb->logger = logger;

    tlb->entries = malloc(sizeof(t_tlb_entry) * num_entries);
    if (tlb->entries == NULL) {
        log_error(logger, "Error: No se pudo asignar memoria para las entradas de la TLB");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        tlb->entries[i].page_number = -1;
        tlb->entries[i].frame_number = -1;
        tlb->entries[i].pid = -1;
        tlb->entries[i].timestamp = 0;
    }

    log_info(logger, "TLB inicializada correctamente. Entradas: %d, Algoritmo: %s", 
             num_entries, replace_algortihm == FIFO ? "FIFO" : "LRU");
}

void init_cache_general(t_cache_general* cache, int num_entries, int replace_algortihm, t_log* logger) {
    if (cache == NULL || num_entries <= 0) {
        log_error(logger, "Error: Cache inválida o número de entradas inválido");
        return;
    }

    cache->entries_count = num_entries;
    cache->replacement_algorithm = replace_algortihm;
    cache->write_policy = WRITE_THROUGH;
    cache->read_policy = READ_THROUGH;
    cache->delay = 0;
    cache->logger = logger;

    cache->entries = malloc(sizeof(t_cache_entry) * num_entries);
    if (cache->entries == NULL) {
        log_error(logger, "Error: No se pudo asignar memoria para las entradas de la cache");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        cache->entries[i].address = -1;
        cache->entries[i].data = NULL;
        cache->entries[i].data_size = 0;
        cache->entries[i].pid = -1;
        cache->entries[i].timestamp = 0;
    }

    log_info(logger, "Cache inicializada correctamente. Entradas: %d, Algoritmo: %s", 
             num_entries, replace_algortihm == FIFO ? "FIFO" : "LRU");
}

int search_tlb(t_tlb_general* tlb, int page_number_tlb, int pid_tlb_general, t_log* logger) {
    if (tlb == NULL || tlb->entries == NULL) {
        log_error(logger, "Error: TLB inválida");
        return -1;
    }

    for (int i = 0; i < tlb->entries_count; i++) {
        if (tlb->entries[i].page_number == page_number_tlb && 
            tlb->entries[i].pid == pid_tlb_general) {
            tlb->entries[i].timestamp = time(NULL);
            return tlb->entries[i].frame_number;
        }
    }

    return -1;
}

char* search_cache(t_cache_general* cache, int address_cache, int pid_cache_general, t_log* logger) {
    if (cache == NULL || cache->entries == NULL) {
        log_error(logger, "Error: Cache inválida");
        return NULL;
    }

    for (int i = 0; i < cache->entries_count; i++) {
        if (cache->entries[i].address == address_cache && 
            cache->entries[i].pid == pid_cache_general) {
            cache->entries[i].timestamp = time(NULL);
            return cache->entries[i].data;
        }
    }

    return NULL;
}

void update_tlb(t_tlb_general* tlb, int page_number_tlb, int frame_number_tlb, int pid_tlb_general, t_log* logger) {
    if (tlb == NULL || tlb->entries == NULL) {
        log_error(logger, "Error: TLB inválida");
        return;
    }

    time_t current_time = time(NULL);
    int position = -1;
    time_t oldest_timestamp = INT_MAX;

    if (tlb->replacement_algorithm == FIFO) {
        position = tlb->fifo_position;
        tlb->fifo_position = (tlb->fifo_position + 1) % tlb->entries_count;
    } else { // LRU
        for (int i = 0; i < tlb->entries_count; i++) {
            if (tlb->entries[i].timestamp < oldest_timestamp) {
                oldest_timestamp = tlb->entries[i].timestamp;
                position = i;
            }
        }
    }

    tlb->entries[position].page_number = page_number_tlb;
    tlb->entries[position].frame_number = frame_number_tlb;
    tlb->entries[position].pid = pid_tlb_general;
    tlb->entries[position].timestamp = current_time;

    log_info(logger, "TLB actualizada: Página %d -> Frame %d (PID: %d)", 
             page_number_tlb, frame_number_tlb, pid_tlb_general);
}

void update_cache(t_cache_general* cache, int address_cache, char* data_cache, size_t data_size, int pid_cache_general, t_log* logger) {
    if (cache == NULL || cache->entries == NULL) {
        log_error(logger, "Error: Cache inválida");
        return;
    }

    time_t current_time = time(NULL);
    int position = -1;
    time_t oldest_timestamp = INT_MAX;

    if (cache->replacement_algorithm == FIFO) {
        position = (position + 1) % cache->entries_count;
    } else { // LRU
        for (int i = 0; i < cache->entries_count; i++) {
            if (cache->entries[i].timestamp < oldest_timestamp) {
                oldest_timestamp = cache->entries[i].timestamp;
                position = i;
            }
        }
    }

    // Liberar datos anteriores si existen
    if (cache->entries[position].data != NULL) {
        free(cache->entries[position].data);
    }

    // Asignar nuevos datos
    cache->entries[position].data = malloc(data_size);
    if (cache->entries[position].data == NULL) {
        log_error(logger, "Error: No se pudo asignar memoria para los datos de la cache");
        return;
    }

    memcpy(cache->entries[position].data, data_cache, data_size);
    cache->entries[position].address = address_cache;
    cache->entries[position].data_size = data_size;
    cache->entries[position].pid = pid_cache_general;
    cache->entries[position].timestamp = current_time;

    log_info(logger, "Cache actualizada: Dirección %d (PID: %d, Tamaño: %zu)", 
             address_cache, pid_cache_general, data_size);
}

void free_tlb(t_tlb_general * tlb, t_log * logger) {
    if (tlb != NULL) {
        if (tlb->entries != NULL) {
            free(tlb->entries);
        }
    }
}

void free_cache(t_cache_general * cache, t_log * logger) {
    if (cache != NULL) {
        if (cache->entries != NULL) {
            free(cache->entries);
        }
    }
}

int calculate_page_number(int virtual_address) {
    return floor(virtual_address / page_size);
}

int calculate_level_entry(int page_number, int level) {
    return floor(page_number / pow(entries_per_table, (page_levels - level - 1))) % entries_per_table;
}

int calculate_offset(int virtual_address) {
    return virtual_address % page_size;
}

t_physical_address translate_address(t_tlb_general* tlb, int virtual_address, int pid, t_log* logger) {
    t_physical_address physical_address;
    t_virtual_address virtual_addr;
    
    // Calcular número de página y offset
    virtual_addr.page_number = calculate_page_number(virtual_address);
    virtual_addr.offset = calculate_offset(virtual_address);
    
    // Calcular entradas para cada nivel
    virtual_addr.level_entries = malloc(sizeof(int) * page_levels);
    for (int i = 0; i < page_levels; i++) {
        virtual_addr.level_entries[i] = calculate_level_entry(virtual_addr.page_number, i);
        log_info(logger, "PID: %d - Nivel %d - Entrada: %d", pid, i, virtual_addr.level_entries[i]);
    }
    
    // Buscar en TLB
    int frame_number = search_tlb(tlb, virtual_addr.page_number, pid, logger);
    
    if (frame_number != -1) {
        // TLB Hit: encontramos la traducción en la TLB
        log_info(logger, "PID: %d - TLB HIT - Página: %d", pid, virtual_addr.page_number);
        physical_address.frame_number = frame_number;
    } else {
        // TLB Miss: necesitamos consultar las tablas de páginas
        log_info(logger, "PID: %d - TLB MISS - Página: %d", pid, virtual_addr.page_number);
        
        // TODO: Aquí debemos consultar a memoria para obtener el frame
        // Por ahora simulamos que el frame es igual al número de página
        // physical_address.frame_number = virtual_addr.page_number;
        
        // Actualizar TLB con la nueva entrada
        update_tlb(tlb, virtual_addr.page_number, physical_address.frame_number, pid, logger);
    }
    
    // El offset se mantiene igual en la dirección física
    physical_address.offset = virtual_addr.offset;
    
    // Liberar memoria
    free(virtual_addr.level_entries);
    
    return physical_address;
}
