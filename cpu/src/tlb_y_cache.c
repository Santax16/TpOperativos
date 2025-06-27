#include "tlb_y_cache.h"
#include "globalCpu.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------TLB------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------

int search_tlb(int PID, int page){

    for (int i = 0; i < list_size(tlb); i++) {

        t_tlb_entry* data = list_get(tlb,i);

        if (data->pid == PID && data->page_number == page) {
            
            data = list_remove(tlb,i);
            data->timestamp = time(NULL);
            list_add(tlb, data);

            log_info(loggerCPU, "PID: %d - TLB HIT - Página: %d", data->pid, data->page_number);
            return i;
        }
    }

    log_info(loggerCPU, "PID: %d - TLB MISS - Página: %d", data->pid, data->page_number);
    return -1;
}

void add_tlb_FIFO(int pid, int page, int frame){
    
    t_tlb_entry entry_to_add = {.pid = pid, .page_number = page, .frame_number = frame};

    if(list_size(tlb) > 0){

      list_remove(tlb, 0);
    }
    
    list_add(tlb, entry_to_add);
    free(entry_to_add);
}

void add_tlb_LRU(int pid, int page, int frame) {
    
   t_tlb_entry entry_to_add = {.pid = pid, .page_number = page, .frame_number = frame};

    if(list_size(tlb) > 0) {
        list_sort(tlb, compareTimestamp); 
        list_remove(tlb, 0);
    }
    
    entry_to_add->timestamp = time(NULL);
    list_add(tlb, entry_to_add);
    free(entry_to_add);
}

bool compareTimestamp(void* a, void* b) {
    return ((t_tlb_entry*)a)->timestamp < ((t_tlb_entry*)b)->timestamp;
}

void add_to_tlb(int pid, int page, int frame) {

   if(list_size(tlb) > entradas_TLB){
     log_error(loggerCPU, "La cantidad de entradas de la TLB supero la cantidad maxima");
     return;
   }
   
    if (list_size(tlb) == entradas_TLB){
        
        if (strcmp(reemplazo_TLB,"FIFO") == 0){
            add_tlb_FIFO(pid, page, frame);
        } 
        else if (strcmp(reemplazo_TLB, "LRU")) {
            add_tlb_LRU(pid, page, frame);
        } 
        else {
            log_error(loggerCPU, "Algoritmo de reemplazo de TLB no válido");
            return;
        }
    } 
    else {
        t_tlb_entry entry_to_add = {.pid = pid, .page_number = page, .frame_number = frame};
        entry_to_add.timestamp = time(NULL);
        list_add(tlb,entry_to_add);
    }
}

void free_tlb(){
    list_destroy_and_destroy_elements(tlb, free);
    tlb = NULL;
    return;
}
  
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------CACHE------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------

t_cache_entry *search_cache(int PID, int page){

    t_cache_entry* data;

    for (int i = 0; i < list_size(cache);i++) {

        data = list_get(cache,i);

        if (data->page_number == page) {

            data->referenced = true;
            log_info(loggerCPU, "PID: %d - CACHE HIT - Página: %d", PID, data->page_number);
            data->frame_number = i;
            return data;
        }
    }
    
    log_info(loggerCPU, "PID: %d - CACHE MISS - Página: %d", PID, data.page_number);
    data->frame_number = -1;
    return data;
}

void clean_cache_with_pid(int pid, int page,char* content){

    for(int i = 0; i < list_size(cache); i++ ){

        t_cache_entry * to_add = list_get(cache, i);
        if(to_add->pid == pid){
            if(to_add->modified == 1){
                t_physical_address to_write = (to_add->frame_number * TAM_PAGINA)
                write_memory(to_write,entry->content);
            }
        }
    }
}

// void update_cache(int address_cache, char* data_cache, size_t data_size, int pid_cache_general) {

//     time_t current_time = time(NULL);
//     int position = -1;

//     if (cache->replacement_algorithm == CLOCK) {
//         while (true) {
//             if (!cache->entries[cache->clock_hand].referenced) {
//                 position = cache->clock_hand;
//                 cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
//                 break;
//             }
//             cache->entries[cache->clock_hand].referenced = false;
//             cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
//         }
//     } else { // CLOCK-M
//         while (true) {
//             if (!cache->entries[cache->clock_hand].referenced && !cache->entries[cache->clock_hand].modified) {
//                 position = cache->clock_hand;
//                 cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
//                 break;
//             }
//             if (cache->entries[cache->clock_hand].referenced) {
//                 cache->entries[cache->clock_hand].referenced = false;
//             }
//             cache->clock_hand = (cache->clock_hand + 1) % cache->entries_count;
//         }
//     }

//     // Si la página a reemplazar está modificada, actualizar memoria principal
//     if (cache->entries[position].modified) {
//         log_debug(loggerCPU, "PID: %d - Actualizando Memoria Principal - Dirección: %d", cache->entries[position].pid, cache->entries[position].address);
//         // TODO: Implementar actualización en memoria principal
//         // Aquí deberíamos llamar a una función que envíe los datos modificados a memoria
//         // Por ejemplo: write_memory(cache->entries[position].address, cache->entries[position].data, cache->entries[position].data_size);
//     }

//     // Liberar datos anteriores si existen
//     if (cache->entries[position].data != NULL) {
//         free(cache->entries[position].data);
//     }

//     // Asignar nuevos datos
//     cache->entries[position].data = malloc(data_size);
//     if (cache->entries[position].data == NULL) {
//         log_error(logger, "Error: No se pudo asignar memoria para los datos de la cache");
//         return;
//     }

//     memcpy(cache->entries[position].data, data_cache, data_size);
//     cache->entries[position].address = address_cache;
//     cache->entries[position].data_size = data_size;
//     cache->entries[position].pid = pid_cache_general;
//     cache->entries[position].timestamp = current_time;
//     cache->entries[position].modified = false;
//     cache->entries[position].referenced = true;

//     log_debug(logger, "PID: %d - Cache Actualizada o Insertada - Dirección: %d", pid_cache_general, address_cache);
// }

void free_cache(t_cache_general * cache, t_log * logger) {
    if (cache != NULL) {
        if (cache->entries != NULL) {
            free(cache->entries);
        }
    }
}

int calculate_level_entry(int page_number, int level) {
    int divisor = (int) pow(ENTRIES_CANT, (PAGE_LEVELS - level - 1));
    return (page_number / divisor) % ENTRIES_CANT;
}

int read_memory(t_physical_address *address, char* value) {

    // Enviar handshake
    ID handshake = HANDSHAKE_CPU;
    send(memory_cpu_socket, &handshake, sizeof(ID), 0);

    // Enviar operación de lectura
    ID operation = READ_MEMORY;
    send(memory_cpu_socket, &operation, sizeof(ID), 0);

    // Enviar dirección física
    send(memory_cpu_socket, &physical_address_int, sizeof(int), 0);

    // Recibir valor
    recv(memory_cpu_socket, value, sizeof(int), 0);

    return 0;
}

int write_memory(t_physical_address address, char* value){
    
    ID handshake = HANDSHAKE_CPU;
    send(memory_cpu_socket, &handshake, sizeof(ID), 0);
    // Enviar operación de escritura
    ID operacion = WRITE_MEMORY;
    send(memory_cpu_socket, &operacion, sizeof(ID), 0);

    // Enviar dirección física y valor
    send(memory_cpu_socket, &physical_address_int, sizeof(int), 0);
    send(memory_cpu_socket, &value, sizeof(int), 0);
    return 0;
}

t_physical_address translate_address(int virtual_address, int pid) {

    t_physical_address physical_address;
    t_virtual_address virtual_addr;

    int page_frame;
    
    virtual_addr.page_number = floor(virtual_address / TAM_PAGINA);
    virtual_addr.offset = (virtual_address % TAM_PAGINA);
    
    virtual_addr.level_entries = malloc(sizeof(int) * PAGE_LEVELS);

    for (int i = 1; i <= PAGE_LEVELS; i++) {
        virtual_addr.level_entries[i] = calculate_level_entry(virtual_addr.page_number, i);
    }

    if(list_size(cache) >= 1 ){

    t_cache_entry* entry = search_cache(pid, virtual_addr.page_number);

    if(entry->page_frame == -1){
        page_frame = search_tlb(pid, virtual_addr.page_number);
    
        if(page_frame == -1){

            page_frame = search_in_page_table(pid, virtual_addr);

              if(page_frame == -1){

              log_error (loggerCPU, "No se encontro la pagina en memoria");
              return -1;
              }


        }
        else{

            add_to_tlb(pid, virtual_addr.page_number, page_frame);
            physical_address = (page_frame * PAGE_TAM) + virtual_addr->offset;
            return physical_address; 
        }   
    }
        memccpy(entry->content + virtual_addr.offset, &)
    
        physical_address = (page_frame * PAGE_TAM) + virtual_addr->offset;
        return physical_address;
    }    
    else{

        log_error(loggerCPU, "Cache invalida");
        return -1;
    }
}
    

    
//     } else {
//         // TLB Miss: necesitamos consultar las tablas de páginas
//         // Por cada nivel de tabla de páginas, necesitamos hacer una consulta a memoria
//         int current_frame = 0;
//         for (int level = 0; level < page_levels; level++) {
//             // Calcular dirección física de la tabla de páginas
//             int table_address = current_frame * page_size + virtual_addr.level_entries[level] * sizeof(int);
            
//             // Leer el frame de la siguiente tabla o de la página final
//             int next_frame;
//             if (read_memory(table_address, &next_frame) == -1) {
//                 log_error(loggerCPU, "Error al leer tabla de páginas en nivel %d", level);
//                 free(virtual_addr.level_entries);
//                 physical_address.frame_number = -1;
//                 physical_address.offset = 0;
//                 return physical_address;
//             }
            
//             current_frame = next_frame;
//         }
        
//         // Actualizar TLB con la nueva entrada
//         update_tlb(tlb, virtual_addr.page_number, current_frame, pid, logger);
//         physical_address.frame_number = current_frame;
//     }
    
//     // El offset se mantiene igual en la dirección física
//     physical_address.offset = virtual_addr.offset;
    
//     // Liberar memoria
//     free(virtual_addr.level_entries);
    
//     return physical_address;
// }

int search_in_page_table (int pid, t_virtual_address *virtual_address){

    t_package *package = create_package(PACKAGE, REQUEST_FRAME);

    t_buffer_PID_PAGE_NUMBER_ENTRIES * buffer = malloc(sizeof(t_buffer_PID_PAGE_ENTRIES));

    buffer->pid = pid;
    buffer->page_number = virtual_address->page_number;
    buffer->entries_cant = ENTRIES_CANT;

    for(int i = 1; i <= ENTRIES_CANT; i++){

        buffer->entries[i] = virtual_address->level_entries[i];
    }
    
    int size_buffer;
    package->buffer = serialize_buffer_PID_PAGE_ENTRIES(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package,memory_cpu_socket);

    u_int32_t result;

    recv(memory_socket,&result, sizeof(u_int32_t),MSG_WAITALL);
    
    return result;
}