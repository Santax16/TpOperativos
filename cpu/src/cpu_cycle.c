#include "cpu_cycle.h" // Hay que arreglar errores
#include "globalCpu.h"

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

int fetch_instruction(cpu_context_t* context) {

    log_info(loggerCPU, "## PID: %d - FETCH - Program Counter: %d", context->pid, context->pc);

    char* instruction_str = request_instruction(context);

    if (instruction_str == NULL) {
        log_error(loggerCPU, "Error al obtener instrucción de memoria");
        return -1;
    }

    // if (strcmp(instruction_str, "END_OF_INSTRUCTIONS") == 0) {
    //     log_error(loggerCPU, "Error al obtener instrucción de memoria");
    //     return -1;
    // }

    log_debug(loggerCPU, "Instrucción obtenida: %s", instruction_str);
    context->state = DECODE; 

    context->current_instruction = parse_instruction(instruction_str);
    list_add(context->instructions, context->current_instruction);
    
    free(instruction_str);

    return 0;
}

bool decode_instruction(cpu_context_t* context) { // verifica si hay interrupciones y si la instruccion es valida
    
    if (context->interrupted) {
        context->state = INTERRUPTED;
        return false;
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
        return false;
    }

    context->state = EXECUTE;
    return true;
}

bool execute_instruction(cpu_context_t* context) {

    int value;
    bool success = true;
    char* instruction_name = context->current_instruction->name;

    log_info(loggerCPU, "## PID: %d - Ejecutando: %s", context->pid, instruction_name);

    if (strcmp(instruction_name, "NO_OP") == 0) {
        log_debug(loggerCPU, "Ejecutando NO_OP");
    }
    else if (strcmp(instruction_name, "WRITE") == 0) {
            int address = atoi(context->current_instruction->parameters[0]);
            value = atoi(context->current_instruction->parameters[1]);
            
            
            if (write_memory(address, value) == -1) {
                log_error(loggerCPU, "Error al escribir en memoria");
                success = false;
            } else {
                log_info(loggerCPU, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %d", 
                    context->pid, address, value);
            }
        
    }
    else if (strcmp(instruction_name, "READ") == 0) {
            int address = atoi(context->current_instruction->parameters[0]);
            int size = atoi(context->current_instruction->parameters[1]);
            
            
            if (read_memory(address, &value) == -1) {
                log_error(loggerCPU, "Error al leer de memoria");
                success = false;
            } else {
                log_info(loggerCPU, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %d", 
                    context->pid, address, value);
            }
        }
    else if (strcmp(instruction_name, "GOTO") == 0) {
         
            int target = atoi(context->current_instruction->parameters[0]);
            if (target < 0 || target >= list_size(context->instructions)) {
                log_error(loggerCPU, "GOTO: dirección inválida %d", target);
                success = false;
            } else {
                context->pc = target;
                log_debug(loggerCPU, "Saltando a la instrucción %d", target);
            }
        
    }
    else if (strcmp(instruction_name, "IO") == 0) {
         char* device = context->current_instruction->parameters[0];
            int time = atoi(context->current_instruction->parameters[1]);
            log_debug(loggerCPU, "Ejecutando IO en dispositivo %s por %d ms", device, time);
            // TODO: Implementar comunicación con Kernel para que este despues vaya a IO

        
    }
    else if (strcmp(instruction_name, "INIT_PROC") == 0) {
            char* file = context->current_instruction->parameters[0];
            int size = atoi(context->current_instruction->parameters[1]);
            log_debug(loggerCPU, "Iniciando proceso con archivo %s, tamaño %d", file, size);
            
            // Crear paquete para enviar al Kernel
            int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
            if (socket_dispatch == -1) {
                log_error(loggerCPU, "Error al conectar con Kernel para INIT_PROC");
                success = false;
            } else {
                t_package* package = create_package(PACKAGE, START_PROCESS);
                package->buffer = malloc(sizeof(int) * 2 + strlen(file) + 1);
                int offset = 0;
                
                // Enviar PID
                memcpy(package->buffer + offset, &context->pid, sizeof(int));
                offset += sizeof(int);
                
                // Enviar tamaño
                memcpy(package->buffer + offset, &size, sizeof(int));
                offset += sizeof(int);
                
                // Enviar nombre del archivo
                strcpy(package->buffer + offset, file);
                package->buffer_size = offset + strlen(file) + 1;
                
                send_package(package, socket_dispatch);
                close(socket_dispatch);
                success = true;
            }
    }
    else if (strcmp(instruction_name, "DUMP_MEMORY") == 0) {
        log_debug(loggerCPU, "Solicitando dump de memoria");
        
        // Crear paquete para enviar al Kernel
        int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(loggerCPU, "Error al conectar con Kernel para DUMP_MEMORY");
            success = false;
        } else {
            t_package* package = create_package(PACKAGE, DUMP_MEMORY);
            package->buffer = malloc(sizeof(int));
            memcpy(package->buffer, &context->pid, sizeof(int));
            package->buffer_size = sizeof(int);
            
            send_package(package, socket_dispatch);
            close(socket_dispatch);
            success = true;
        }
    }
    else if (strcmp(instruction_name, "EXIT") == 0) {
        log_debug(loggerCPU, "Ejecutando EXIT, finalizando el proceso");
        
        // Crear paquete para enviar al Kernel
        int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(loggerCPU, "Error al conectar con Kernel para EXIT");
            success = false;
        } else {
            t_package* package = create_package(PACKAGE, EXIT_PROCESS);
            package->buffer = malloc(sizeof(int));
            memcpy(package->buffer, &context->pid, sizeof(int));
            package->buffer_size = sizeof(int);
            
            send_package(package, socket_dispatch);
            close(socket_dispatch);
            context->interrupted = true;
            success = true;
        }
    }
    else {
        log_error(loggerCPU, "Instrucción desconocida: %s", instruction_name);
        success = false;
    }

    if (success) {
        if (strcmp(instruction_name, "GOTO") != 0) {
            context->pc++; // Incrementamos el PC solo si no es GOTO
            
        }
        // enviar el pid y el pc actualizado a memoria
     send_pic_pc_to_memory(context->pid, context->pc);
    }

   

    free_instruction(context->current_instruction);
    context->state = FETCH; // cambiamos el estado a FETCH
    return success;
}

void handle_interrupt(cpu_context_t* context) { // se manejan las interrupciones
    
    while(1)
    {
        t_package *package_interrupt = receive_package_CPU(socket_interrupt);

        if(package_interrupt == NULL){
            log_error(loggerCPU, "Error al recibir el paquete de KERNEL INTERRUPT. \n");
            //LO MISMO ACA QUIZAS DEBERIA PASAR ALGO COMO PARA QUE SALGA DEL HILO O HAGA ALGO AL RESPECTO DEL ERRROR
        }

        if(package_interrupt->op_code == INTERRUPT_PROCESS)
        {
            context->interrupted = true;
            context->state = INTERRUPTED;
        }

        else{
            log_error(loggerCPU, "Operacion desconocida desde el interrupt. \n");
        }
    }
}

void run_cpu_cycle(cpu_context_t* context) {
    while (!context->interrupted) {
        switch (context->state) {
            case FETCH:
                log_debug(loggerCPU, "Proceso %d - Se Inicio FETCH", context->pid);
                break;
            
            case DECODE:
                log_debug(loggerCPU, "Proceso %d - Se inicio el DECODE", context->pid);
                if (!decode_instruction(context)) {
                    log_error(loggerCPU, "Proceso %d - El DECODE falló", context->pid);
                    return;
                }
                break;
            
            case EXECUTE:
                log_debug(loggerCPU, "Proceso %d - Iniciando EXECUTE", context->pid);
                if (!execute_instruction(context)) {
                    log_error(loggerCPU, "Proceso %d - EXECUTE falló", context->pid);
                    return;
                }
                context->state = CHECK_INTERRUPT;
                break;

            case CHECK_INTERRUPT:
                log_debug(loggerCPU, "Proceso %d - Verificando interrupciones", context->pid);
                // Verificar si hay interrupciones pendientes
                if (check_interrupt(context)) {
                    log_info(loggerCPU, "## Llega interrupción al puerto Interrupt");
                    context->state = INTERRUPTED;
                    return;
                }
                context->state = FETCH;
                break;
            
            case INTERRUPTED:
                log_debug(loggerCPU, "Proceso %d , el estado INTERRUPTED fue detectado", context->pid);
                return;
        }
    }
    log_debug(loggerCPU, "Proceso %d - Ciclo finalizado por interrupción", context->pid);
}

/*
  Verifica si hay interrupciones pendientes del Kernel
  Devuelve true si hay una interrupción pendiente, false en caso contrario
 */
bool check_interrupt(cpu_context_t* context) {
    // Verificar si hay conexión con el Kernel para interrupciones
    int socket_interrupt = create_connection(ip_kernel, puerto_kernel_interrupt);
    
    if (socket_interrupt == -1) {
        log_error(loggerCPU, "Error: No hay conexión con el Kernel para interrupciones");
        return false;
    }

    // Crear paquete para verificar interrupción
    t_package* package = create_package(PACKAGE, VERIFY_INTERRUPT);
    package->buffer = malloc(sizeof(int));
    memcpy(package->buffer, &context->pid, sizeof(int));
    package->buffer_size = sizeof(int);
    
    // Enviar paquete al Kernel
    send_package(package, socket_interrupt);

    // Recibir respuesta del Kernel
    t_package* response = receive_package(socket_interrupt);
    if (response == NULL) {
        close(socket_interrupt);
        return false;
    }

    bool is_interrupt_pending = false;
    // Si el Kernel indica que hay una interrupción
    if (response->op_code == INTERRUPT_RECEIVED) {
        is_interrupt_pending = true;
        log_info(loggerCPU, "## Llega interrupción al puerto Interrupt");
        
        // Crear paquete para enviar respuesta al Kernel
        // Este paquete contiene el PID y PC actualizado
        int socket_dispatch = create_connection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(loggerCPU, "Error al conectar con Kernel para enviar interrupción");
            close(socket_interrupt);
            return true;
        }

        t_package* dispatch_package = create_package(PACKAGE, INTERRUPT_RESPONSE);
        dispatch_package->buffer = malloc(sizeof(int) * 2);
        int offset = 0;
        memcpy(dispatch_package->buffer + offset, &context->pid, sizeof(int));
        offset += sizeof(int);
        memcpy(dispatch_package->buffer + offset, &context->pc, sizeof(int));
        dispatch_package->buffer_size = sizeof(int) * 2;
        
        send_package(dispatch_package, socket_dispatch);
        close(socket_dispatch);
    }

    close(socket_interrupt);
    return is_interrupt_pending;
} 