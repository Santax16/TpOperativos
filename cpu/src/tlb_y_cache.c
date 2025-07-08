#include "tlb_y_cache.h"
#include "globalCpu.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------TLB------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------

int search_tlb(int PID, int page){

    t_tlb_entry* data = malloc(sizeof(t_tlb_entry));
    data->page_number = 100;

    log_debug(loggerCPU, "tam tlb%d", list_size(tlb));

    for (int i = 0; i < list_size(tlb); i++) {

        data = list_get(tlb,i);

        log_debug(loggerCPU, "piddata %d", data->pid);
        log_debug(loggerCPU, "pagedata %d", data->page_number);
        log_debug(loggerCPU, "parampid %d", PID);
        log_debug(loggerCPU, "paramdata %d", page);

        if (data->pid == PID && data->page_number == page){
            
            data = list_remove(tlb,i);
            data->timestamp = time(NULL);
            data->page_number = page;
            data->pid = PID;
            list_add(tlb, data);

            log_info(loggerCPU, "PID: %d - TLB HIT - Página: %d\n", data->pid, data->page_number);
            free(data);
            return i;
        }
    }

    log_info(loggerCPU, "PID: %d - TLB MISS - Página: %d\n", PID, page);
    free(data);
    return -1;
}

void add_tlb_FIFO(int pid, int page, int frame){

    t_tlb_entry *entry_to_add = malloc(sizeof(t_tlb_entry));
    entry_to_add->pid = pid;
    entry_to_add->page_number = page;
    entry_to_add->frame_number = frame;
    
    if(list_size(tlb) > 0)
      list_remove(tlb, 0);
    
    list_add(tlb, entry_to_add);
    free(entry_to_add);
}

void add_tlb_LRU(int pid, int page, int frame) {
    
    t_tlb_entry *entry_to_add = malloc(sizeof(t_tlb_entry));
    entry_to_add->pid = pid;
    entry_to_add->page_number = page;
    entry_to_add->frame_number = frame;
    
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

   if(list_size(tlb) > atoi(entradas_TLB)){
     log_error(loggerCPU, "La cantidad de entradas de la TLB supero la cantidad maxima\n");
     return;
   }
   
    if (list_size(tlb) == atoi(entradas_TLB)){
        
        if (strcmp(reemplazo_TLB,"FIFO") == 0){
            add_tlb_FIFO(pid, page, frame);
        } 
        else if (strcmp(reemplazo_TLB, "LRU")) {
            add_tlb_LRU(pid, page, frame);
        } 
        else {
            log_error(loggerCPU, "Algoritmo de reemplazo de TLB no válido\n");
            return;
        }
    } 
    else {
        t_tlb_entry *entry_to_add = malloc(sizeof(t_tlb_entry));
        entry_to_add->pid = pid;
        log_debug(loggerCPU, "Estoy guardando una pagina en TLB con page %d", page);
        entry_to_add->page_number = page;
        entry_to_add->frame_number = frame;
        entry_to_add->timestamp = time(NULL);
        log_debug(loggerCPU, "Estoy guardando una pagina en TLB con page %d", entry_to_add ->page_number);
        list_add(tlb,entry_to_add);
        free(entry_to_add);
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

    t_cache_entry *data = malloc(sizeof(t_cache_entry));

    for (int i = list_size(cache) - 1; i >= 0; i--) {

        data = list_get(cache,i);

        if (data->page_number == page) {

            data->referenced = true;
            log_info(loggerCPU, "PID: %d - CACHE HIT - Página: %d \n", PID, data->page_number);
            data->frame_number = i;
            list_remove_and_destroy_element(cache,i,free);
            return data;
        }
    }
    
    log_info(loggerCPU, "PID: %d - CACHE MISS - Página: %d\n", PID, page);
    data->content = NULL;
    data->modified = 0;
    data->referenced = 0;
    data->pid = PID;
    data->page_number = page;
    data->frame_number = -1;
    return data;
}

void clean_cache_with_pid(int pid){

    for(int i = 0; i < list_size(cache); i++){

        t_cache_entry * to_add = list_get(cache, i);
        if(to_add->pid == pid){
            if(to_add->modified == 1){
                u_int32_t to_write = (to_add->frame_number * PAGE_TAM);
                write_memory(to_write, to_add->content,pid);
            }
            list_remove_and_destroy_element(cache, i, free);
        }
        else
            i++;   
}
}

int calculate_level_entry(int page_number, int level) {
    int divisor = (int) pow(ENTRIES_CANT, (PAGE_LEVELS - level - 1));
    return (page_number / divisor) % ENTRIES_CANT;
}

void *read_memory(u_int32_t address, int tam, int PID){

    t_package* package = create_package(PACKAGE, READ_MEMORY);
    
    t_buffer_ADDRESS_SIZE_TO_MEMORY * buffer = malloc(sizeof(t_buffer_ADDRESS_SIZE_TO_MEMORY));

    buffer->address = address;
    buffer->size = tam;

    int size_buffer;
    package->buffer = serialize_buffer_ADDRESS_SIZE_TO_MEMORY(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package,memory_cpu_socket);

    free(buffer);

    t_package *package_result = receive_package_CPU(memory_cpu_socket);

    t_buffer_CONTENT_SIZE_TO_CPU * buffer_response = malloc(sizeof(t_buffer_CONTENT_SIZE_TO_CPU));

    buffer_response = deserialize_buffer_CONTENT_SIZE_TO_CPU(package_result->buffer);

    log_debug(loggerCPU, " PID: %d - Acción: LEER - Dirección Física: %u - Valor: %s\n", PID, address, buffer_response->content);

    return NULL;
}

int write_memory(u_int32_t address, char* value, int pid){

    t_package* package = create_package(PACKAGE, WRITE_MEMORY);

    t_buffer_CONTENT_SIZE_TO_CPU * buffer = malloc(sizeof(t_buffer_CONTENT_SIZE_TO_CPU));

    buffer->pid = pid;
    buffer->size = address;
    buffer->content = strdup(value);

    int size_buffer;
    package->buffer = serialize_buffer_CONTENT_SIZE_TO_CPU(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package,memory_cpu_socket);

    free(buffer);

    int response;
    
    recv(memory_cpu_socket, &response, sizeof(int),MSG_WAITALL);

    if(response == 1)
      return 0;
    else
      return -1;
      
}


void add_to_cache(int pid, int page, t_cache_entry *entry) {

    t_cache_entry* to_add = malloc(sizeof(t_cache_entry));
    to_add = entry;
    to_add->pid = pid;
    to_add->page_number = page;

    if (list_size(cache) < atoi(entradas_cache)){

        list_add(cache, to_add);
        log_info(loggerCPU, "PID: %d - Cache Add - Pagina: %d\n", pid, page);
    } else {
        replace_with_clock(to_add, pid);
    }
    return;
}

void replace_with_clock(t_cache_entry* to_add, int pid) {

    while (1) {
        
        t_cache_entry* candidate = list_get(cache, clock_to_cache);
        if (candidate->referenced == 0) {
            
            if (candidate->modified == 1) {
                u_int32_t physical_addres = (candidate->frame_number * PAGE_TAM + 0);
                write_memory(physical_addres, candidate->content, pid);
                log_debug(loggerCPU, "PID: %d - Memory Update - Página: %d\n", candidate->pid, candidate->page_number);
            }
            list_replace_and_destroy_element(cache, clock_to_cache, to_add, free);
            log_info(loggerCPU, "PID: %d - Cache Add - Pagina: %d\n", to_add->pid, to_add->page_number);
            clock_to_cache = (clock_to_cache + 1) % atoi(entradas_cache);
            return;
        }
        candidate->referenced = false;
        clock_to_cache = (clock_to_cache + 1) % atoi(entradas_cache);
    }
    return;
}

 t_translate_result translate_logical_to_physical_address(t_logical_address* logical_addr, cpu_context_t* context) {

    t_translate_result result;
    result.hit_cache = false;
    result.cache_entry = NULL;

    t_cache_entry *entry = malloc(sizeof(t_cache_entry));

    logical_addr->page_number = floor(logical_addr->value/PAGE_TAM);
    logical_addr->offset = (logical_addr->value % PAGE_TAM);
    logical_addr->level_entries = malloc(sizeof(int) * ENTRIES_CANT);

    log_debug(loggerCPU, "La pagina que acabo de craftear es %d", logical_addr->page_number);

    for(int i = 0; i < ENTRIES_CANT; i++){

        logical_addr->level_entries[i] = (int)(logical_addr->page_number/pow(ENTRIES_CANT, PAGE_LEVELS - i - 1)) % ENTRIES_CANT;
         
    }

    if (atoi(entradas_cache) >= 1){

        entry = search_cache(context->pid, logical_addr->page_number);
        
        if(entry->frame_number == -1){

            entry->frame_number = search_tlb(context->pid, logical_addr->page_number);

            if(entry->frame_number == -1){
                    
                    log_info(loggerCPU, "PID: %d - OBTENER MARCO - Página: %d\n", context->pid, logical_addr->page_number);
                    entry->frame_number = search_in_page_table(context->pid, logical_addr);

                    if(entry->frame_number == -1){
                        log_error(loggerCPU, "La pagina no existe en memoria\n");
                    }

                    // t_package* package = create_package(PACKAGE, REQUEST_FULL_PAGE);
                    // t_buffer_PID_FRAME_TO_MEMORY *buffer = malloc(sizeof(t_buffer_PID_FRAME_TO_MEMORY));

                    // buffer->frame_number = entry->frame_number;
                    // buffer->pid = context->pid;

                    // int size_buffer;
                    // package->buffer = serialize_buffer_PID_FRAME_TO_MEMORY(buffer, &size_buffer);
                    // package->buffer_size = size_buffer;

                    // send_package(package, memory_cpu_socket);

                    // uint32_t content_size;
                    // char *content;
                    
                    // t_package *package_result = receive_package_CPU(memory_cpu_socket);

                    // t_buffer_CONTENT_SIZE_TO_CPU *buffer_to_add = malloc(sizeof(t_buffer_CONTENT_SIZE_TO_CPU));
                    // buffer_to_add = deserialize_buffer_CONTENT_SIZE_TO_CPU(package_result->buffer);

                    // content = malloc(sizeof(buffer_to_add->size));
                    // memcpy(content,buffer_to_add->content, buffer_to_add->size);

                    add_to_tlb(context->pid, logical_addr->page_number, entry->frame_number);
                    
                    result.physical_address = entry->frame_number * PAGE_TAM + logical_addr->offset; 
                    
                    free(entry);
                    // free(content);
                    // free(buffer_to_add);
                    // free(package_result);
                    return result;

            }
        
            add_to_cache(context->pid, logical_addr->page_number,entry);
            result.physical_address = entry->frame_number * PAGE_TAM + logical_addr->offset;
            free(entry);
            return result;
        }
        
        usleep(atoi(retardo_cache) * 1000);
        result.physical_address = entry->frame_number * PAGE_TAM + logical_addr->offset;
        result.cache_entry = entry;
        free(entry);
        result.hit_cache = true;
        return result;
    }
}

int search_in_page_table (int pid, t_logical_address *logical_address){

    t_package *package = create_package(PACKAGE, REQUEST_FRAME);

    t_buffer_PID_PAGE_ENTRIES * buffer = malloc(sizeof(t_buffer_PID_PAGE_ENTRIES));

    buffer->pid = pid;
    buffer->page_number = logical_address->page_number;
    buffer->entries = malloc(sizeof(int) * ENTRIES_CANT);
    buffer->entries_cant = ENTRIES_CANT;

    for(int i = 0; i < ENTRIES_CANT; i++){

        buffer->entries[i] = logical_address->level_entries[i];
    }
    
    int size_buffer;
    package->buffer = serialize_buffer_PID_PAGE_ENTRIES(buffer, &size_buffer);
    package->buffer_size = size_buffer;

    send_package(package,memory_cpu_socket);

    int result;

    recv(memory_cpu_socket, &result, sizeof(int),MSG_WAITALL);

    log_debug(loggerCPU, "PID: %d - Marco recibido: %d\n", pid, result);
    
    return result;
}