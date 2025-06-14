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

    log_info(loggerMemoria,"Recibido proceso - PID: %d, Tamaño: %d - File path %s\n", pid, size, path_file);

        if (size > atoi(tam_memoria)) {
            log_error(loggerMemoria, "No hay espacio para el proceso\n");
            send(socket, "FAIL", strlen("FAIL") + 1, 0); // Enviar respuesta
            return;
        }

        log_debug(loggerMemoria, "OK - Proceso Puede Iniciar\n");
        send(socket, "OK", strlen("OK") + 1, 0); // Enviar respuesta
        //Crear estructura para el proceso
}


void *handle_package_kernel(){

    log_debug(loggerMemoria, "Esperando paquetes de KERNEL en el socket: %d\n",kernel_socket);
    
    while(1){
      t_package *package = receive_package(kernel_socket);

      log_debug(loggerMemoria, "messagetype: %d\n", package->message_type);
      log_debug(loggerMemoria, "op_code: %d\n", package->op_code);

      if(package == NULL){
        log_error(loggerMemoria, "Error al recibir el paquete. Saliendo del hilo. \n");
        log_destroy(loggerMemoria);
        close(kernel_socket);
        return NULL;
      }

      switch(package->op_code){
        case INIT_PROCESS:    
          t_buffer_PID_SIZE_to_MEMORY* data = deserialize_buffer_PID_SIZE_to_MEMORY(package->buffer);

          int pidKernel = data->PID; 
          int *path_file = data->path_file; 
          
          read_init_package_kernel(data,kernel_socket);
          read_instruction(path_file, pidKernel);
          
          // free(package->buffer);
          // free(package);
          // free(data);
          // close(kernel_socket);
          // log_destroy(loggerUtils);
          break;

        case FINALIZE_PROCESS:
          break;
        
        case DUMP_MEMORY:
          break;
    }
    return NULL;
}
}

char* jump_line(char* line){
    char* pos = strchr(line, '\n');
    if (pos) pos = '\0';
    return line;
}

//leo y devuelvo instrucion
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
    // Contar las líneas del archivo
    while(fgets(line, sizeof(line),f)){
        jump_line(line);
        lines = realloc(lines, sizeof(char*) * (cont + 1));
        //reservo espacio y copio la línea
        lines[cont] = malloc(strlen(line) + 1);
        strcpy(lines[cont], line);
        cont++;
    }

    fclose(f);
    *num_lines = cont;
    return lines;
}

void read_instruction(char* path, int pid){
  
    t_process *process = malloc(sizeof(t_process));
    process->pid = pid; 
    process->instrucion = read_path(path, &process->cant_instrucion);
    process->page_table = dictionary_create();

    list_add(memory->process, process);
    memory->cant_process++;

    log_info(loggerMemoria, "Proceso creado con PID: %d, Cantidad instrucciones: %d\n", process->pid, process->cant_instrucion);
}