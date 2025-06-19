#include "kernel.h"
#include <utils/globalUtils.h>
#include <utilsMemoria/globalMemoria.h>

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
    t_process *process = malloc(sizeof(t_process));
    process->pid = pid; 
    process->instructions = read_path(path_file);
    //process->page_table = dictionary_create();
    process->metrics = calloc(1, sizeof(t_metrics));
    
    list_add(memory->process, process);
    log_info(loggerMemoria, "## PID: <%d> - Proceso Creado - Tamaño: <%d>\n", process->pid, data->size);
    memory->cant_process++;
    send(socket, "OK", strlen("OK") + 1, 0);

}

      
void *handle_package_kernel(){
    
  
    while(1){
      t_package *package = receive_package(kernel_socket);

      if(package == NULL){
        log_error(loggerMemoria, "Error al recibir el paquete. Saliendo del hilo. \n");
        log_destroy(loggerMemoria);
        close(kernel_socket);
        return NULL;
      }

      switch(package->op_code){
        case INIT_PROCESS:    
          t_buffer_PID_SIZE_to_MEMORY* data_init = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);

          int pidKernel = data_init->PID; 
          char *path_file = data_init->path_file; 
          
          read_init_package_kernel(data_init,kernel_socket);
          
          free(package);
          free(data_init);
          break;

        case FINALIZE_PROCESS:
          t_buffer_PID_to_MEMORY_FINALIZE_PROC* data_final = deserialize_buffer_PID_to_MEMORY_FINALIZE_PROC(package->buffer);
          int pid_final = data_final->PID;

          t_process *process = process_id_search(pid_final);

          if (process == NULL){
            log_error(loggerMemoria, "Error: Proceso con PID %d no encontrado\n", pid_final);
            send(kernel_socket, "FAIL", strlen("FAIL") + 1, 0);
            break;
          }

          //ACA DEBERIA ESTAR TODA LA LOGICA DE COMO SACAR AL PROCESO DE MEMORIA


          // printeo las metricas luego de la destruccion del proceso
          log_info(loggerMemoria,"## PID: %d - Proceso Destruido - Métricas - Acc.T.Pag: %d; Inst.Sol.: %d; SWAP: %d; Mem.Prin.: %d; Lec.Mem.:%d; Esc.Mem.:%d\n",
                  process->pid,
                  process->metrics->cant_access_page_table,
                  process->metrics->cant_request_instruction,
                  process->metrics->cant_drop_swap,
                  process->metrics->cant_upload_memory,
                  process->metrics->cant_read_memory,
                  process->metrics->cant_write_memory
                );



          break;
        
        case DUMP_MEMORY:
          
          t_buffer_PID_to_MEMORY_DUMP_MEMORY* data_dump = deserialize_buffer_PID_to_MEMORY_DUMP_MEMORY(package->buffer);
          int pid_dump = data_dump->PID;

          //ACA DEBERIA ESTAR TODA LA LOGICA DEL DUMP DE MEMORIA

          break;
    }
    return NULL;
}
}

char* jump_line(char* line){
    char* pos;
    if ((pos = strchr(line, '\n')) != NULL) {
        *pos = '\0';
    }
    return line;
}

// char** read_path(const char *path_file, int* num_lines){
//     FILE *f = fopen(path_file,"r");
//     if(!f){
//         log_error(loggerMemoria, "Error al abrir el archivo: %s\n", path_file);
//         *num_lines = 0;
//         return NULL;
//     } 
//     char **lines = NULL;
//     char line[256];
//     int cont = 0;
//     // Contar las líneas del archivo
//     while(fgets(line, sizeof(line),f)){
//         jump_line(line);
//         lines = realloc(lines, sizeof(char*) * (cont + 1));
//         //reservo espacio y copio la línea
//         lines[cont] = malloc(strlen(line) + 1);
//         strcpy(lines[cont], line);
//         cont++;
//     }

//     fclose(f);
//     *num_lines = cont;
//     return lines;
// }


t_list* read_path(const char* path_file) {
    FILE* f = fopen(path_file, "r");
    if (!f) {
        log_error(loggerMemoria, "Error al abrir el archivo: %s\n", path_file);
        return NULL;
    }

    t_list* instructions = list_create();
    char line[1000];

    while (fgets(line, sizeof(line), f)) {
        jump_line(line);
        char* instruction = malloc(strlen(line) + 1);
        strcpy(instruction, line);
        list_add(instructions, instruction);
    }

    fclose(f);
    return instructions;
}


// // Uso en create_process:
// t_process* create_process(int pid, const char* path_file) {
//     t_process* process = malloc(sizeof(t_process));
//     process->pid = pid;
//     process->instructions = read_path(path_file);  // Directamente asignamos la lista
//     process->metrics = create_metrics();
//     process->page_table = dictionary_create();
//     return process;
// }

