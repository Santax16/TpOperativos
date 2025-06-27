#include "kernel.h"
#include <utils/globalUtils.h>



// t_memory *memory;

void read_init_package_kernel(t_buffer_PID_SIZE_to_MEMORY *data, int socket){
   
  t_config * config = config_create("memoria.config");
  read_configs_memory(config);

    int pid = data->PID;
    int size = data->size;
    char *path_file = data->path_file;

    // log_info(loggerMemoria,"PID: %d - Proceso Creado - Tamaño: %d\n", pid, size);

    if (size > atoi(tam_memoria)) {
            log_error(loggerMemoria, "No hay espacio para el proceso\n");
            send(socket, "FAIL", strlen("FAIL") + 1, 0);
            return;
    }

    log_debug(loggerMemoria, "OK - Proceso Puede Iniciar\n");
    //read_instruction(path_file, pid);
    //calcular cuantas paginas ocupa el proceso  
    // int total_pages =  (size + atoi(tam_pagina) - 1) / atoi(tam_pagina);
    // printf("memoria franco tarsia: %d\n", total_pages);
    t_process *process = malloc(sizeof(t_process));
    process->pid = pid; 
    process->size = size;
    process->instructions = read_path(path_file, &process->cant_instructions);
    process->metrics = calloc(1, sizeof(t_metrics));
    //process->page_table = create_table();
    list_add(memory->process, process);
    log_info(loggerMemoria, "## PID: <%d> - Proceso Creado - Tamaño: <%d>\n", process->pid, process->size);
    memory->cant_process++;
    send(socket, "OK", strlen("OK") + 1, 0);

}

      
void *handle_package_kernel(){
  
      t_package *package = receive_package(kernel_socket);
    
      if(package == NULL){
        log_error(loggerMemoria, "Error al recibir el paquete. Saliendo del hilo. \n");
        log_destroy(loggerMemoria);
        close(kernel_socket);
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
          break;

        case FINALIZE_PROCESS:
          usleep(atoi(retardo_memoria));
          t_buffer_PID_to_MEMORY_FINALIZE_PROC* data_final = deserialize_buffer_PID_to_MEMORY_FINALIZE_PROC(package->buffer);
          int pid_final = data_final->PID;

          t_process *process = process_id_search(pid_final);

          if (process == NULL){
            log_error(loggerMemoria, "Error: Proceso con PID %d no encontrado\n", pid_final);
            send(kernel_socket, "FAIL", strlen("FAIL") + 1, 0);
            break;
          }

          //ACA DEBERIA ESTAR TODA LA LOGICA DE COMO SACAR AL PROCESO DE MEMORIA
          
          // Eliminar el proceso de la lista de procesos en memoria
          // printeo las metricas luego de la destruccion del proceso
          finalize_process(process);
          close(kernel_socket);
          break;
        
        case DUMP_MEMORY:
          usleep(atoi(retardo_memoria));
          
          t_buffer_PID_to_MEMORY_DUMP_MEMORY* data_dump = deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(package->buffer);
          int pid_dump = data_dump->PID;

          //ACA DEBERIA ESTAR TODA LA LOGICA DEL DUMP DE MEMORIA
          close(kernel_socket);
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

// finalize process
// Funcion para finalizar proceso en memoria
void finalize_process(t_process* process){
    // Liberar las instrucciones del proceso
    for(int i = 0; i < process->cant_instructions; i++){
        free(process->instructions[i]);
    }
    free(process->instructions);
    //FUNCION PARA LIBERAR TABLA DE PAGINAS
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
}