#include "cpu_cycle.h" // Hay que arreglar errores
#include "globalCpu.h"

bool interrupted_ok;

pthread_mutex_t mutex_interrupted_ok;

cpu_context_t* init_cpu_context(int pid, int pc) {
    cpu_context_t* context = malloc(sizeof(cpu_context_t));
    context->pid = pid;
    context->pc = pc;
    context->instructions = list_create();
    context->current_instruction = NULL;
    context->interrupted = 0;
    context->state = FETCH;
    return context;
}

char *fetch_instruction(cpu_context_t* context) {

    log_info(loggerCPU, "## PID: %d - FETCH - Program Counter: %d", context->pid, context->pc);

    char* instruction_str = request_instruction(context);

    log_debug(loggerCPU, "Instrucción obtenida: %s", instruction_str);
    context->state = DECODE;
    return instruction_str;  
}
    
void *decode_instruction(cpu_context_t* context, char *instruction){

    context->current_instruction = parse_instruction(instruction);
    list_add(context->instructions, context->current_instruction);
    
    if (context->interrupted) {
        context->state = INTERRUPTED;
        return;
    }

    // verificar que la instrucción sea válida
    if (strcmp(context->current_instruction->name, "NO_OP") != 0 && 
        strcmp(context->current_instruction->name, "IO") != 0 &&
        strcmp(context->current_instruction->name, "EXIT") != 0 &&
        strcmp(context->current_instruction->name, "GOTO") != 0 &&
        strcmp(context->current_instruction->name, "WRITE") != 0 &&
        strcmp(context->current_instruction->name, "READ") != 0) {
        
        log_error(loggerCPU, " La Instruccion no es correcta: %s", context->current_instruction->name);
        context->state = INTERRUPTED;
        return;
    }

    context->state = EXECUTE;
    return;
}


void *execute_instruction(cpu_context_t* context) {

    int value;
    bool success = true;
    char* instruction_name = context->current_instruction->name;

    log_info(loggerCPU, "## PID: %d - Ejecutando: %s", context->pid, instruction_name);

    if (strcmp(instruction_name, "NO_OP") == 0) {
        log_debug(loggerCPU, "Ejecutando NO_OP");
    }
    // else if (strcmp(instruction_name, "WRITE") == 0) {
    //         int address = atoi(context->current_instruction->parameters[0]);
    //         value = atoi(context->current_instruction->parameters[1]);
            
            
    //         if (write_memory(address, value) == -1) {
    //             log_error(loggerCPU, "Error al escribir en memoria");
    //             success = false;
    //         } else {
    //             log_info(loggerCPU, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %d", 
    //                 context->pid, address, value);
    //         }
        
    // }
    // else if (strcmp(instruction_name, "READ") == 0) {
    //         int address = atoi(context->current_instruction->parameters[0]);
    //         int size = atoi(context->current_instruction->parameters[1]);
            
            
    //         if (read_memory(address, &value) == -1) {
    //             log_error(loggerCPU, "Error al leer de memoria");
    //             success = false;
    //         } else {
    //             log_info(loggerCPU, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %d", 
    //                 context->pid, address, value);
    //         }
    //     }
    // else if (strcmp(instruction_name, "GOTO") == 0) {
         
    //         int target = atoi(context->current_instruction->parameters[0]);
    //         if (target < 0 || target >= list_size(context->instructions)) {
    //             log_error(loggerCPU, "GOTO: dirección inválida %d", target);
    //             success = false;
    //         } else {
    //             context->pc = target;
    //             log_debug(loggerCPU, "Saltando a la instrucción %d", target);
    //         }
        
//}
    else if (strcmp(instruction_name, "IO") == 0) {
         char* device = context->current_instruction->parameters[0];
         double time = atof(context->current_instruction->parameters[1]);
         log_debug(loggerCPU, "Ejecutando IO en dispositivo %s por %d ms", device, time);

         t_package *package = create_package(PACKAGE, SYSCALL_IO);
         t_buffer_DEVICE_TIME_kernel * buffer = malloc(sizeof(t_buffer_DEVICE_TIME_kernel));

         buffer->time_ms = time;
         buffer->io_name = strdup(device);

         int size_buffer;
         package->buffer = serialize_buffer_DEVICE_TIME_kernel(buffer, &size_buffer);
         package->buffer_size = size_buffer;

         send_package(package, socket_dispatch);
         return;
     }
    // else if (strcmp(instruction_name, "INIT_PROC") == 0) {
    //         char* file = context->current_instruction->parameters[0];
    //         int size = atoi(context->current_instruction->parameters[1]);
    //         log_debug(loggerCPU, "Iniciando proceso con archivo %s, tamaño %d", file, size);
            
    //         // Crear paquete para enviar al Kernel
    //         int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
    //         if (socket_dispatch == -1) {
    //             log_error(loggerCPU, "Error al conectar con Kernel para INIT_PROC");
    //             success = false;
    //         } else {
    //             t_package* package = create_package(PACKAGE, START_PROCESS);
    //             package->buffer = malloc(sizeof(int) * 2 + strlen(file) + 1);
    //             int offset = 0;
                
    //             // Enviar PID
    //             memcpy(package->buffer + offset, &context->pid, sizeof(int));
    //             offset += sizeof(int);
                
    //             // Enviar tamaño
    //             memcpy(package->buffer + offset, &size, sizeof(int));
    //             offset += sizeof(int);
                
    //             // Enviar nombre del archivo
    //             strcpy(package->buffer + offset, file);
    //             package->buffer_size = offset + strlen(file) + 1;
                
    //             send_package(package, socket_dispatch);
    //             close(socket_dispatch);
    //             success = true;
    //         }
    // }
    // else if (strcmp(instruction_name, "DUMP_MEMORY") == 0) {
    //     log_debug(loggerCPU, "Solicitando dump de memoria");
        
    //     // Crear paquete para enviar al Kernel
    //     int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
    //     if (socket_dispatch == -1) {
    //         log_error(loggerCPU, "Error al conectar con Kernel para DUMP_MEMORY");
    //         success = false;
    //     } else {
    //         t_package* package = create_package(PACKAGE, DUMP_MEMORY);
    //         package->buffer = malloc(sizeof(int));
    //         memcpy(package->buffer, &context->pid, sizeof(int));
    //         package->buffer_size = sizeof(int);
            
    //         send_package(package, socket_dispatch);
    //         close(socket_dispatch);
    //         success = true;
    //     }
    // }
    // else if (strcmp(instruction_name, "EXIT") == 0) {
    //     log_debug(loggerCPU, "Ejecutando EXIT, finalizando el proceso");
        
    //     // Crear paquete para enviar al Kernel
    //     int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
    //     if (socket_dispatch == -1) {
    //         log_error(loggerCPU, "Error al conectar con Kernel para EXIT");
    //         success = false;
    //     } else {
    //         t_package* package = create_package(PACKAGE, EXIT_PROCESS);
    //         package->buffer = malloc(sizeof(int));
    //         memcpy(package->buffer, &context->pid, sizeof(int));
    //         package->buffer_size = sizeof(int);
            
    //         send_package(package, socket_dispatch);
    //         close(socket_dispatch);
    //         context->interrupted = true;
    //         success = true;
    //     }
    // }
    // else {
    //     log_error(loggerCPU, "Instrucción desconocida: %s", instruction_name);
    //     success = false;
    // }

    // if (success) {
    //     if (strcmp(instruction_name, "GOTO") != 0) {
    //         context->pc++; // Incrementamos el PC solo si no es GOTO
            
    //     }
    //     // enviar el pid y el pc actualizado a memoria
    //  send_pic_pc_to_memory(context->pid, context->pc);
    // }


    // free_instruction(context->current_instruction);
    // context->state = FETCH; // cambiamos el estado a FETCH
    // return success;
}


void handle_interrupt() { // se manejan las interrupciones

    while(1){
        t_package *package_interrupt = receive_package_CPU(socket_interrupt);

        if(package_interrupt == NULL){
            log_error(loggerCPU, "Error al recibir el paquete de KERNEL INTERRUPT. \n");
            //LO MISMO ACA QUIZAS DEBERIA PASAR ALGO COMO PARA QUE SALGA DEL HILO O HAGA ALGO AL RESPECTO DEL ERRROR
        }

        switch(package_interrupt->op_code)
        { 
            case INTERRUPT_PROCESS:
                pthread_mutex_lock(&mutex_interrupted_ok);
                interrupted_ok = true;
                pthread_mutex_unlock(&mutex_interrupted_ok);
                break;
            
            default:
                log_error(loggerCPU, "Operacion desconocida interrupt. \n");
                break;
        }
        }
    }


void run_cpu_cycle(cpu_context_t* context) {

    char *fetch_result;

    while (context->state != INTERRUPTED) {
        switch (context->state) {
            case FETCH:
                log_debug(loggerCPU, "Proceso %d - Se Inicio FETCH", context->pid);
                
                fetch_result = fetch_instruction(context);

                if (fetch_result == NULL) {
                  log_debug(loggerCPU, "Proceso termino ejecucion: PID %d \n", context->pid);
                  //ACA AVISARIA A KERNEL QUE EL PROCESO TERMINO O ALGO TIENE QUE PASAR CALCULO
                  break;
                }

                if (strcmp(fetch_result, "END_OF_INSTRUCTIONS") == 0) {
                    log_debug(loggerCPU, "Proceso termino ejecucion: PID %d \n", context->pid);
                    //ACA AVISARIA A KERNEL QUE EL PROCESO TERMINO O ALGO TIENE QUE PASAR CALCULO
                    break;
                }

                break;
            
            case DECODE:
                log_debug(loggerCPU, "Proceso %d - Se inicio el DECODE", context->pid);
                
                decode_instruction(context,fetch_result);
                
                break;
            
            case EXECUTE:
                log_debug(loggerCPU, "Proceso %d - Iniciando EXECUTE", context->pid);
                
                execute_instruction(context);
                    
                context->state = CHECK_INTERRUPT;
                break;

            case CHECK_INTERRUPT:
                pthread_mutex_lock(&mutex_interrupted_ok);
                if(interrupted_ok == true)
                {
                    pthread_mutex_unlock(&mutex_interrupted_ok);
                    context->state = INTERRUPTED;
                    break;
                }
                
                else{
                    pthread_mutex_unlock(&mutex_interrupted_ok);
                    context->state = FETCH;
                    break;        
                }
    }

    if(context->state == INTERRUPTED)
    {
        log_debug(loggerCPU, "Proceso %d - Ciclo finalizado por interrupción", context->pid);
        t_package * return_pid_pc_package = create_package(PACKAGE, INTERRUPT_SRT);
        t_buffer_PID_PC_to_CPU * buffer = malloc(sizeof(t_buffer_PID_PC_to_CPU));

        buffer->PID = context->pid;
        buffer->PC = context->pc;

        int size_buffer;
        return_pid_pc_package->buffer = serialize_buffer_PID_PC_to_CPU(buffer, &size_buffer);
        return_pid_pc_package->buffer_size = size_buffer;
        send_package(return_pid_pc_package, socket_interrupt);
        return;
    }

}
}
