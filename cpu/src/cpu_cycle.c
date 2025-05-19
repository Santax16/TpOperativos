#include "cpu_cycle.h"
#include "instructions.h"
#include <commons/log.h>
#include <commons/collections/list.h>
#include <stdlib.h>
#include <string.h>

cpu_context_t* init_cpu_context(int pid, t_list* instructions, t_log* logger) {
    cpu_context_t* context = malloc(sizeof(cpu_context_t)); // Crea y configura el contexto de CPU con PID, instrucciones y logger
    context->pid = pid;
    context->pc = 0;
    context->instructions = instructions;
    context->logger = logger; 
    context->interrupted = false;
    context->state = FETCH;
    context->quantum = 0;
    return context;
}

bool fetch_instruction(cpu_context_t* context) {
    if (context->interrupted) { // verifica si hay interrupciones
        context->state = INTERRUPTED; 
        return false;
    }

    if (context->pc >= list_size(context->instructions)) { // verifica si el contador de programa es mayor o igual al tamaño de la lista de instrucciones
        log_info(context->logger, "Proceso %d finalizado - No hay más instrucciones", context->pid);
        return false;
    }

    log_info(context->logger, "## PID: %d - FETCH - Program Counter: %d", context->pid, context->pc);

    char* instruction_str = list_get(context->instructions, context->pc); // obtenemos la instruccion que esta en la posicion actual del Program Counter
    if (instruction_str == NULL) {
        log_error(context->logger, "Error al obtener instrucción en PC=%d", context->pc);
        return false;
    }

    context->current_instruction = parse_instruction(instruction_str); // parseamos la instruccion
    context->state = DECODE;
    return true;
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
        
        log_error(context->logger, " La Instruccion no es correcta: %s", context->current_instruction->name);
        context->state = INTERRUPTED;
        return false;
    }

    context->state = EXECUTE; // cambiamos el estado a EXECUTE
    return true;
}

bool execute_instruction(cpu_context_t* context) {
    if (context->interrupted) {
        context->state = INTERRUPTED;
        return false;
    }

    bool success = true;
    char* instruction_name = context->current_instruction->name;

    log_info(context->logger, "## PID: %d - Ejecutando: %s", context->pid, instruction_name);

    if (strcmp(instruction_name, "NO_OP") == 0) {
        log_info(context->logger, "Ejecutando NO_OP");
    }
    else if (strcmp(instruction_name, "WRITE") == 0) {
        if (context->current_instruction->cant_parameters != 2) {
            log_error(context->logger, "WRITE requiere exactamente 2 parámetros");
            success = false;
        } else {
            int address = atoi(context->current_instruction->parameters[0]);
            int value = atoi(context->current_instruction->parameters[1]);
            log_info(context->logger, "Escribiendo el valor %d en la dirección %d", value, address);
            
            if (write_memory(address, value) == -1) {
                log_error(context->logger, "Error al escribir en memoria");
                success = false;
            } else {
                log_info(context->logger, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %d", 
                    context->pid, address, value);
            }
        }
    }
    else if (strcmp(instruction_name, "READ") == 0) {
        if (context->current_instruction->cant_parameters != 2) {
            log_error(context->logger, "READ requiere exactamente 2 parámetros");
            success = false;
        } else {
            int address = atoi(context->current_instruction->parameters[0]);
            int size = atoi(context->current_instruction->parameters[1]);
            int value;
            log_info(context->logger, "Leyendo de la dirección %d, tamaño %d", address, size);
            
            if (read_memory(address, &value) == -1) {
                log_error(context->logger, "Error al leer de memoria");
                success = false;
            } else {
                log_info(context->logger, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %d", 
                    context->pid, address, value);
            }
        }
    }
    else if (strcmp(instruction_name, "GOTO") == 0) {
        if (context->current_instruction->cant_parameters != 1) {
            log_error(context->logger, "GOTO requiere exactamente 1 parámetro");
            success = false;
        } else {
            int target = atoi(context->current_instruction->parameters[0]);
            if (target < 0 || target >= list_size(context->instructions)) {
                log_error(context->logger, "GOTO: dirección inválida %d", target);
                success = false;
            } else {
                context->pc = target;
                log_info(context->logger, "Saltando a la instrucción %d", target);
            }
        }
    }
    else if (strcmp(instruction_name, "IO") == 0) {
        if (context->current_instruction->cant_parameters != 2) {
            log_error(context->logger, "IO requiere exactamente 2 parámetros");
            success = false;
        } else {
            char* device = context->current_instruction->parameters[0];
            int time = atoi(context->current_instruction->parameters[1]);
            log_info(context->logger, "Ejecutando IO en dispositivo %s por %d ms", device, time);
            // TODO: Implementar comunicación con IO
        }
    }
    else if (strcmp(instruction_name, "INIT_PROC") == 0) {
        if (context->current_instruction->cant_parameters != 2) {
            log_error(context->logger, "INIT_PROC requiere exactamente 2 parámetros");
            success = false;
        } else {
            char* file = context->current_instruction->parameters[0];
            int size = atoi(context->current_instruction->parameters[1]);
            log_info(context->logger, "Iniciando proceso con archivo %s, tamaño %d", file, size);
            
            // Crear paquete para enviar al Kernel
            int socket_dispatch = create_conection(ip_kernel, puerto_kernel_dispatch);
            if (socket_dispatch == -1) {
                log_error(context->logger, "Error al conectar con Kernel para INIT_PROC");
                success = false;
            } else {
                t_package* package = create_package(PACKAGE, INIT_PROCESS);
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
    }
    else if (strcmp(instruction_name, "DUMP_MEMORY") == 0) {
        log_info(context->logger, "Solicitando dump de memoria");
        
        // Crear paquete para enviar al Kernel
        int socket_dispatch = create_conection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(context->logger, "Error al conectar con Kernel para DUMP_MEMORY");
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
        log_info(context->logger, "Ejecutando EXIT, finalizando el proceso");
        
        // Crear paquete para enviar al Kernel
        int socket_dispatch = create_conection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(context->logger, "Error al conectar con Kernel para EXIT");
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
        log_error(context->logger, "Instrucción desconocida: %s", instruction_name);
        success = false;
    }

    if (success) {
        if (strcmp(instruction_name, "GOTO") != 0) {
            context->pc++; // Incrementamos el PC solo si no es GOTO
        }
    }

    free_instruction(context->current_instruction);
    context->state = FETCH; // cambiamos el estado a FETCH
    return success;
}

void handle_interrupt(cpu_context_t* context) { // se manejan las interrupciones
    context->interrupted = true;
    context->state = INTERRUPTED;
    log_info(context->logger, "## Llega interrupción al puerto Interrupt");
}

void run_cpu_cycle(cpu_context_t* context) {
    while (!context->interrupted) {
        switch (context->state) {
            case FETCH:
                log_info(context->logger, "Proceso %d - Se Inicio FETCH", context->pid);
                if (!fetch_instruction(context)) {
                    log_info(context->logger, "Proceso %d - FETCH falló o finalizó", context->pid);
                    return;
                }
                break;
            
            case DECODE:
                log_info(context->logger, "Proceso %d - Se inicio el DECODE", context->pid);
                if (!decode_instruction(context)) {
                    log_error(context->logger, "Proceso %d - El DECODE falló", context->pid);
                    return;
                }
                break;
            
            case EXECUTE:
                log_info(context->logger, "Proceso %d - Iniciando EXECUTE", context->pid);
                if (!execute_instruction(context)) {
                    log_error(context->logger, "Proceso %d - EXECUTE falló", context->pid);
                    return;
                }
                context->state = CHECK_INTERRUPT;
                break;

            case CHECK_INTERRUPT:
                log_info(context->logger, "Proceso %d - Verificando interrupciones", context->pid);
                // Verificar si hay interrupciones pendientes
                if (check_interrupt(context)) {
                    log_info(context->logger, "## Llega interrupción al puerto Interrupt");
                    context->state = INTERRUPTED;
                    return;
                }
                context->state = FETCH;
                break;
            
            case INTERRUPTED:
                log_info(context->logger, "Proceso %d , el estado INTERRUPTED fue detectado", context->pid);
                return;
        }
    }
    log_info(context->logger, "Proceso %d - Ciclo finalizado por interrupción", context->pid);
}

/*
  Verifica si hay interrupciones pendientes del Kernel
  Devuelve true si hay una interrupción pendiente, false en caso contrario
 */
bool check_interrupt(cpu_context_t* context) {
    // Verificar si hay conexión con el Kernel para interrupciones
    int socket_interrupt = create_conection(ip_kernel, puerto_kernel_interrupt);
    
    if (socket_interrupt == -1) {
        log_error(context->logger, "Error: No hay conexión con el Kernel para interrupciones");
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
        log_info(context->logger, "## Llega interrupción al puerto Interrupt");
        
        // Crear paquete para enviar respuesta al Kernel
        // Este paquete contiene el PID y PC actualizado
        int socket_dispatch = create_conection(ip_kernel, puerto_kernel_dispatch);
        if (socket_dispatch == -1) {
            log_error(context->logger, "Error al conectar con Kernel para enviar interrupción");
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