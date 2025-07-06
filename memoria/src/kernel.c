#include "kernel.h"
#include <utilsMemoria/globalMemoria.h>

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket){
   
  t_config * config = config_create("memoria.config");
  read_configs_memory(config);

    int pid = data->PID;
    int size = data->size;
    char *path_file = data->path_file;
    
    int total_pages = size / atoi(tam_pagina);
    int remaing_pages = total_pages; 

    int free_frames = count_free_frames();
    if (free_frames < total_pages) {
            log_error(loggerMemoria, "No hay espacio para el proceso\n");
            send(socket, "FAIL", strlen("FAIL") + 1, 0);
            return;
    }

    log_debug(loggerMemoria, "OK - Proceso Puede Iniciar\n");
    t_process *process = malloc(sizeof(t_process));
    process->pid = pid; 
    process->size = size;
    process->instructions = read_path(path_file, &process->cant_instructions);
    process->metrics = calloc(1, sizeof(t_metrics));
    process->metrics->cant_upload_memory++;
    process->page_table = create_page_table(0, &remaing_pages);
    list_add(memory->process, process);
    memory->cant_process++;
    log_info(loggerMemoria, "## PID: <%d> - Proceso Creado - Tamaño: <%d>\n", process->pid, process->size);
    send(socket, "OK", strlen("OK") + 1, 0);

}

void *handle_package_kernel(){
  
      t_package *package = receive_package(kernel_socket);
    
      if(package == NULL){
        log_error(loggerMemoria, "Error al recibir el paquete. Saliendo del hilo. \n");
        // log_destroy(loggerMemoria);
        close(kernel_socket);
        return;
      }

      switch(package->op_code){
        
        case INIT_PROCESS:   
          usleep(atoi(retardo_memoria));
          t_buffer_PID_SIZE_to_MEMORY* data_init = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);
          int pidKernel = data_init->PID; 
          char *path_file = data_init->path_file; 
          read_init_package_kernel(data_init,kernel_socket);
          close(kernel_socket);
          free(package);
          free(data_init);
          return;
          break;

        case FINALIZE_PROCESS:
          usleep(atoi(retardo_memoria));
          t_buffer_PID_to_MEMORY_FINALIZE_PROC* data_final = deserialize_buffer_PID_to_MEMORY_FINALIZE_PROC(package->buffer);
          int pid_final = data_final->PID;
          finalize_process(pid_final);
          close(kernel_socket);
          return;
          break;
        
        case DUMP_MEMORY:
          usleep(atoi(retardo_memoria));
          t_buffer_PID_to_MEMORY_DUMP_MEMORY* data_dump = deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(package->buffer);
          t_process *process_to_dump = process_id_search(data_dump->PID);
          
          if(process_to_dump == NULL){

            log_error(loggerMemoria, "El proceso no existe o no esta en ejecucion");
            break;
          }

          char *pid_converted[5];
          char *name_file[50];

          sprintf(pid_converted,"%d",data_dump->PID);
          char timestamp[30];
          strcpy(timestamp, temporal_get_string_time("%H:%M:%S"));

          int process_size = process_to_dump->size;
          int frame_to_search;

          strcpy(name_file, pid_converted);
          strcpy(name_file, "--");
          strcpy(name_file, timestamp);
          strcpy(name_file, ".dmp");

          FILE *dump_file = fopen(name_file, "wb");

          if(dump_file == 0){
            log_error(loggerMemoria, "Error al abrir el archivo");
            return;
          }

          ftruncate(dump_file, process_size);
          
          write_pages_in_dump(process_to_dump->page_table, dump_file);

          log_info(loggerMemoria, "## PID: <%d> - Memory Dump solicitado", process_to_dump->pid);

          fclose(dump_file);
          close(kernel_socket);
          break;

        case SUSPEND_PROCESS:
          usleep(atoi(retardo_memoria));
          t_buffer_PID_to_MEMORY_FINALIZE_PROC* data_swap = deserialize_buffer_PID_to_MEMORY_FINALIZE_PROC(package->buffer);
          int pid_swap = data_swap->PID;
          t_process *process_swap = process_id_search(pid_swap);
       
        
          break;
  }
  return;
}

char* jump_line(char* line) {
    char* pos = strchr(line, '\n');
    if (pos) *pos = '\0'; 
    return line;
}

char** read_path(const char *path_file, int* num_lines){
    FILE *f = fopen(path_file,"r");
    if(!f){
        log_error(loggerMemoria, "Error al abrir el archivo: %s\n", path_file);
        *num_lines = 0;
        return NULL;
    } 
    char **lines = NULL;
    char line[256];
    int cont = 0;
  
    while(fgets(line, sizeof(line),f)){
        jump_line(line);
        lines = realloc(lines, sizeof(char*) * (cont + 1));
       
        lines[cont] = malloc(strlen(line) + 1);
        strcpy(lines[cont], line);
        cont++;
    }

    fclose(f);
    *num_lines = cont;
    return lines;
}

void write_pages_in_dump(t_page_table* table, FILE* file){

    for (int i = 0; i < list_size(table->entries); i++) {
        t_page_entry* entry = list_get(table->entries, i);

        if (entry->is_final_level == 1) {
            t_page* page = (t_page*)entry->next_level;
            int frame_number = page->frame_assigned;
            int frame_address = frame_number * atoi(tam_pagina);

            void* frame_content = malloc(atoi(tam_pagina));

            pthread_mutex_lock(&mutex_write_read_memory);
            memcpy(frame_content, memory->space_memory + frame_address, atoi(tam_pagina));
            pthread_mutex_unlock(&mutex_write_read_memory);

            fwrite(&frame_content, atoi(tam_pagina), 1, file);
            free(frame_content);

        } else{
            t_page_table* next_table = (t_page_table*)entry->next_level;
            write_pages_in_dump(next_table, file);
        }
    }
}

t_page_table* create_page_table(int level, int *remaining_pages){
  t_page_table* table = malloc(sizeof(t_page_table));
  table->level = level;
  table->entries = list_create();

  for (int i = 0; i < atoi(entradas_por_tabla); i++){
    if(*remaining_pages <= 0 && level + 1 == atoi(cantidad_niveles)) 
       break;
    
    t_page_entry* entry = malloc(sizeof(t_page_entry));
    entry->entry = i;

    if(level + 1 == atoi(cantidad_niveles)){ //En el caso que sea ultimo nivel
      entry->is_final_level = true;

      int frame = search_for_free_frame();
      if(frame == -1){
        log_error(loggerMemoria, "No hay marcos libres para asignar a la pagina\n");
        free(entry);
        break;
      }
      t_page* page = malloc(sizeof(t_page));
      page->page_number = i; 
      page->frame_assigned = frame;
      entry->next_level = (void*)page;
      (*remaining_pages)--; 
    } 
    else {
      entry->is_final_level = false;
      entry->next_level = (void*)create_page_table(level + 1, remaining_pages);
    }
    list_add(table->entries, entry); 
  }
  return table;
}

// t_page_table* create_page_table(int level, int max_levels, int entries_per_table, int* remaining_pages) {

//   t_page_table* table = malloc(sizeof(t_page_table));
//   table->level = level;
//   table->entries = list_create();
//   table->is_final_level = (level == max_levels);
//   table->next_level = NULL;

//   int* values_avaiables = NULL;

//   //En caso de que no sea el nivel final de la tabla, inicializo los keys (indices) de las entradas a la tabla y busco asignarles una referencia a la proxima
//   if (!table->is_final_level) { 

//     values_avaiables = malloc(sizeof(int) * entries_per_table);

//       for (int i = 0; i < entries_per_table; i++) {
//           values_avaiables[i] = i;
//       }

//     get_different_values(values_avaiables, entries_per_table); //Esta funcion organiza todo para que no aparezcan referencias repetidas
//     table->next_level;
//     }

//     for (int i = 0; i < entries_per_table; i++) {
//         t_page_entry* entry = malloc(sizeof(t_page_entry));
//         entry->key = i;

//       //Si llego al final y no tengo ninguna pagina mas por ubicar, salgo de la funcion
//       if (table->is_final_level) {
//         if (*remaining_pages <= 0) {
//           free(entry);
//           break;
//         }
//         int frame = search_for_free_frame();
//           if (frame == -1) {
//             log_error(loggerMemoria, "No hay marcos disponibles para asignar en memoria");
//             free(entry);
//             break;
//           }
//         entry->value = frame;
//         (*remaining_pages)--;
//         } 
//       else{
//         t_page_table* next_table = create_page_table(level + 1, max_levels, entries_per_table, remaining_pages);
//         list_add((t_list*)table->next_level, next_table);
//         entry->value = values_avaiables[i];
//       }

//       //añado la entrada a la tabla
//       list_add(table->entries, entry);
//     }
//     free(values_avaiables);
//     return table;
// }

// funcion para inicializar la tabla de paginas
// t_page_table* create_page_table(int level, int max_levels, int entries_per_table, int *remaing_pages){
  
//   t_page_table* table = malloc(sizeof(t_page_table));
//   table->level = level;
//   table->entries = list_create();
//   table->is_final_level = (level == max_levels);
//   table->next_level = NULL; // Inicializa el siguiente nivel como NULL
  
//   for (int i = 0; i < entries_per_table; i++){

//     if(*remaing_pages <= 0 && table->is_final_level) 
//       break;
    
//     t_page_entry* entry = malloc(sizeof(t_page_entry));
//     entry->key = i;
//   }
//     if(table->is_final_level){
      
//       int frame = free_frame();
//       if(frame == -1){
//         log_error(loggerMemoria, "No hay marcos libres para asignar a la pagina\n");
//         free(entry);
//         break;
//       }
//       entry->value = frame;
//       (*remaing_pages)--; // Decrementa el contador de paginas restantes
//     } 
//     else {
//       table->is_final_level = false
//       table->next_level = (void*)create_page_table(level + 1, max_levels, entries_per_table, remaing_pages);
//     }
//     list_add(table->entries, entry);
//   }
//   return table;
// }

// finalize process funcion para finalizar el proceso y liberar recursos
void finalize_process(int pid){
    t_process *process = process_id_search(pid);
          if (process == NULL){
            log_error(loggerMemoria, "Error: Proceso con PID %d no encontrado\n", pid);
            send(kernel_socket, "FAIL", strlen("FAIL") + 1, 0);
            return;
          }
    // Liberar las instrucciones del proceso
    for(int i = 0; i < process->cant_instructions; i++){
        free(process->instructions[i]);
    }
    free(process->instructions);
    //FUNCION PARA LIBERAR TABLA DE PAGINAS
    free_page_table(process->page_table);

    for(int i = 0; i < list_size(memory->process); i++){
        t_process* p = list_get(memory->process, i);
        if(p->pid == process->pid){
            list_remove(memory->process, i);
            memory->cant_process--;
            break;
        }
    }
    log_info(loggerMemoria,"## PID: %d - Proceso Destruido - Métricas - Acc.T.Pag: %d; Inst.Sol.: %d; SWAP: %d; Mem.Prin.: %d; Lec.Mem.:%d; Esc.Mem.:%d\n",
                  process->pid,
                  process->metrics->cant_access_page_table,
                  process->metrics->cant_request_instruction,
                  process->metrics->cant_drop_swap,
                  process->metrics->cant_upload_memory,
                  process->metrics->cant_read_memory,
                  process->metrics->cant_write_memory
                );
                
    free(process->metrics);
    free(process);
    int result = 1;
    send(kernel_socket, &result, sizeof(int), 0);
    return;
}

void free_page_table(t_page_table* table) {
    for (int i = 0; i < list_size(table->entries); i++) {
        t_page_entry* entry = list_get(table->entries, i);

        if (entry->is_final_level) {
            t_page* page = (t_page*)entry->next_level;
            bitarray_clean_bit(memory->frames, page->frame_assigned); 
            free(page);
        } else {
            t_page_table* next_table = (t_page_table*)entry->next_level;
            free_page_table(next_table);
        }
        free(entry);
    }
    list_destroy(table->entries);
    free(table);
}

int count_free_frames() {
    int frames = 0;
    for (int i = 0; i < memory->cant_frames; i++) {
        if (!bitarray_test_bit(memory->frames, i)) {
          frames++;
        }
    }
    return frames;
}

int search_for_free_frame(){
  for (int i = 0; i < memory->cant_frames; i++) {
        if (!bitarray_test_bit(memory->frames, i)){
            bitarray_set_bit(memory->frames, i);
            return i;
        }
    }
    return -1;
}

