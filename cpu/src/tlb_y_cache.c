#include "tlb_y_cache.h"
#include "globalCpu.h"

char* whatAlgorithmUse (int algorithm){

  switch(algorithm)

     case 0: 
           
        return "FIFO";
        break;

     case 1: 
        return "LRU";
        break;
     
     case 2: 

        return: "CLOCK"
        break;
   
     case 3: 

        return: "CLOCKM"
        break;
  
    return;
}

// void init_tlb_general(int num_entries, t_replacement_algorithm replace_algortihm) {
//     if (tlb == NULL || num_entries <= 0) {
//         log_error(loggerCPU, "Error: TLB inválida o número de entradas inválido");
//         return;
//     }

//     tlb->entries_count = num_entries;
//     tlb->replacement_algorithm = replace_algortihm;
//     tlb->fifo_position = 0;
//     tlb->tlb_hits = 0;
//     tlb->tlb_misses = 0;

//     tlb->entries = malloc(sizeof(t_tlb_entry) * num_entries);
//     if (tlb->entries == NULL) {
//         log_error(loggerCPU, "Error: No se pudo asignar memoria para las entradas de la TLB");
//         return;
//     }

//     for (int i = 0; i < num_entries; i++) {
//         tlb->entries[i].page_number = -1;
//         tlb->entries[i].frame_number = -1;
//         tlb->entries[i].pid = -1;
//         tlb->entries[i].timestamp = 0;
//         tlb->entries[i].present = false;
//         tlb->entries[i].used = false;
//         tlb->entries[i].modified = false;
//     }

//     log_debug(loggerCPU, "TLB inicializada correctamente. Entradas: %d, Algoritmo: %s", num_entries, whatAlgorithmUse(replace_algortihm));

// }

void init_cache_general(t_cache_general* cache, int num_entries, t_replacement_algorithm replace_algortihm) {

    if (cache == NULL || num_entries <= 0) {
        log_error(loggerCPU, "Error: Cache inválida o número de entradas inválido");
        return;
    }

    cache->entries_count = num_entries;
    cache->replacement_algorithm = replace_algortihm;
    cache->clock_hand = 0;
    cache->cache_hits = 0;
    cache->cache_misses = 0;
    cache->delay = 0;

    cache->entries = malloc(sizeof(t_cache_entry) * num_entries);
    if (cache->entries == NULL) {
        log_error(loggerCPU, "Error: No se pudo asignar memoria para las entradas de la cache");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        cache->entries[i].address = -1;
        cache->entries[i].data = NULL;
        cache->entries[i].data_size = 0;
        cache->entries[i].pid = -1;
        cache->entries[i].timestamp = 0;
        cache->entries[i].modified = false;
        cache->entries[i].referenced = false;
    }

    log_debug(loggerCPU, "Cache inicializada correctamente. Entradas: %d, Algoritmo: %s", 
             num_entries, whatAlgorithmUse(replace_algortihm));
}

int search_tlb(int PID, int page){

    for (int i = 0; i<list_size(tlb);i++) {

        t_tlb_entry* data = list_get(tlb,i);

        if (data.pid == PID && data->page_number == page) {

            log_info(loggerCPU, "PID: %d - TLB MISS - Página: %d", data->pid, data->page_number);
            return i;
        }
    }
    log_info(loggerCPU, "PID: %d - TLB MISS - Página: %d", data.pid, data.page_number);
    return -1;
}

// int search_in_page_table(int PID, int page_number) {
//     t_payload_solicitar_direccion_fisica payload = {
//         .PID = PID,
//         .pagina = numeroPagina
//     };
//     enviar_paquete_entre(socketMemoria, SOLICITAR_DIRECCION_FISICA, &payload, sizeof(t_payload_solicitar_direccion_fisica));
    
//     t_paquete_entre* paqueteRecibido = recibir_paquete_entre(socketMemoria);

//     if (paqueteRecibido == NULL || paqueteRecibido->operacion != DIRECCION_FISICA) {
//         return -1;
//     }

//     t_payload_direccion_fisica* payloadRecibido = paqueteRecibido->payload;

//     log_info(logger, "PID: %d - OBTENER MARCO - Pagina: %d - Marco: %d", PID, numeroPagina, payloadRecibido->marco);

//     return payloadRecibido->marco;
// }


char* search_cache(t_cache_general* cache, int address_cache, int pid_cache_general){
    if (cache == NULL || cache->entries == NULL) {
        log_error(loggerCPU, "Error: Cache inválida");
        return NULL;
    }

    for (int i = 0; i < cache->entries_count; i++) {
        if (cache->entries[i].address == address_cache && 
            cache->entries[i].pid == pid_cache_general) {
            cache->entries[i].timestamp = time(NULL);
            cache->entries[i].referenced = true;
            cache->cache_hits++;
            log_info(loggerCPU, "PID: %d - Cache Hit - Dirección: %d", pid_cache_general, address_cache);
            return cache->entries[i].data;
        }
    }

    cache->cache_misses++;
    log_info(loggerCPU, "PID: %d - Cache Miss - Dirección: %d", pid_cache_general, address_cache);
    return NULL;
}

void update_tlb(t_tlb_general* tlb, int page_number_tlb, int frame_number_tlb, int pid_tlb_general) {
    if (tlb == NULL || tlb->entries == NULL) {
        log_error(loggerCPU, "Error: TLB inválida");
        return;
    }

    time_t current_time = time(NULL);
    int position = -1;

    if (tlb->replacement_algorithm == FIFO) {
        position = tlb->fifo_position;
        tlb->fifo_position = (tlb->fifo_position + 1) % tlb->entries_count;
    } else { // LRU
        time_t oldest_timestamp = INT_MAX;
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
    tlb->entries[position].present = true;
    tlb->entries[position].used = true;
    tlb->entries[position].modified = false;

    log_debug(loggerCPU, "TLB actualizada: Página %d -> Frame %d (PID: %d)", 
             page_number_tlb, frame_number_tlb, pid_tlb_general);
}

void update_cache(t_cache_general* cache, int address_cache, char* data_cache, size_t data_size, int pid_cache_general, t_log* logger) {
    if (cache == NULL || cache->entries == NULL) {
        log_error(loggerCPU, "Error: Cache inválida");
        return;
    }

    time_t current_time = time(NULL);
    int position = -1;

    if (cache->replacement_algorithm == CLOCK) {
        while (true) {
            if (!cache->entries[cache->clock_hand].referenced) {
                position = cache->clock_hand;
                cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
                break;
            }
            cache->entries[cache->clock_hand].referenced = false;
            cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
        }
    } else { // CLOCK-M
        while (true) {
            if (!cache->entries[cache->clock_hand].referenced && !cache->entries[cache->clock_hand].modified) {
                position = cache->clock_hand;
                cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
                break;
            }
            if (cache->entries[cache->clock_hand].referenced) {
                cache->entries[cache->clock_hand].referenced = false;
            }
            cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
        }
    }

    // Si la página a reemplazar está modificada, actualizar memoria principal
    if (cache->entries[position].modified) {
        log_debug(loggerCPU, "PID: %d - Actualizando Memoria Principal - Dirección: %d", cache->entries[position].pid, cache->entries[position].address);
        // TODO: Implementar actualización en memoria principal
        // Aquí deberíamos llamar a una función que envíe los datos modificados a memoria
        // Por ejemplo: write_memory(cache->entries[position].address, cache->entries[position].data, cache->entries[position].data_size);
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
    cache->entries[position].modified = false;
    cache->entries[position].referenced = true;

    log_debug(logger, "PID: %d - Cache Actualizada o Insertada - Dirección: %d", pid_cache_general, address_cache);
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
    int divisor = (int) pow(entries_per_table, (page_levels - level - 1));
    return (page_number / divisor) % entries_per_table;
}

int calculate_offset(int virtual_address) {
    return virtual_address % page_size;
}

int calcularDireccionFisica(int PID, int direccionLogica) {
    int numeroPagina = (int)floor(direccionLogica / TAM_PAGINA);
    int desplazamiento = direccionLogica - numeroPagina * TAM_PAGINA;

    int marco = buscarEnTLB(PID, numeroPagina);
    if (marco == -1) {
        log_info(logger, "PID: %d - TLB MISS - Pagina %d", PID, numeroPagina);
        marco = buscarEnTablaDePaginas(PID, numeroPagina);

        if(entradas_TLB > 0) {
          agregarEntradaTLB(PID, numeroPagina, marco);
        }
    } else {
        log_info(logger, "PID %d - TLB HIT - Pagina %d", PID, numeroPagina);
        if(string_equals_ignore_case(TLB_ALGORITMO_REEMPLAZO, "LRU")) {
            int idx = encontrarPagEnTLB(PID, numeroPagina);
            tlb_entry* dataAAgregar = list_get(TLB,idx);
            list_remove(TLB, idx);
            list_add(TLB, dataAAgregar);
        }
        //mostrarTLB();
    }

    if (marco == -1) {
        return -1;
    }

    return marco * TAM_PAGINA + desplazamiento;
}

t_physical_address translate_address(int virtual_address, int pid) {

    t_physical_address physical_address;
    t_virtual_address virtual_addr;
    
    virtual_addr.page_number = calculate_page_number(virtual_address);
    virtual_addr.offset = calculate_offset(virtual_address);
    
    int page_frame = search_tlb(pid,virtual_addr.page_number);

    if(page_frame == -1){
      
        page_frame = 

    }

    virtual_addr.level_entries = malloc(sizeof(int) * page_levels);
    for (int i = 0; i < page_levels; i++) {
        virtual_addr.level_entries[i] = calculate_level_entry(virtual_addr.page_number, i);
        log_debug(loggerCPU, "PID: %d - Nivel %d - Entrada: %d", pid, i, virtual_addr.level_entries[i]);
    }
    
    // Buscar en TLB
    int frame_number = search_tlb(tlb, virtual_addr.page_number, pid, logger);
    
    if (frame_number != -1) {
        // TLB Hit: encontramos la traducción en la TLB
        physical_address.frame_number = frame_number;
        log_info(loggerCPU, "PID: %d - TLB HIT - Página: %d", pid, virtual_addr.page_number);
    } else {
        // TLB Miss: necesitamos consultar las tablas de páginas
        // Por cada nivel de tabla de páginas, necesitamos hacer una consulta a memoria
        int current_frame = 0;
        for (int level = 0; level < page_levels; level++) {
            // Calcular dirección física de la tabla de páginas
            int table_address = current_frame * page_size + virtual_addr.level_entries[level] * sizeof(int);
            
            // Leer el frame de la siguiente tabla o de la página final
            int next_frame;
            if (read_memory(table_address, &next_frame) == -1) {
                log_error(loggerCPU, "Error al leer tabla de páginas en nivel %d", level);
                free(virtual_addr.level_entries);
                physical_address.frame_number = -1;
                physical_address.offset = 0;
                return physical_address;
            }
            
            current_frame = next_frame;
        }
        
        // Actualizar TLB con la nueva entrada
        update_tlb(tlb, virtual_addr.page_number, current_frame, pid, logger);
        physical_address.frame_number = current_frame;
    }
    
    // El offset se mantiene igual en la dirección física
    physical_address.offset = virtual_addr.offset;
    
    // Liberar memoria
    free(virtual_addr.level_entries);
    
    return physical_address;
}
