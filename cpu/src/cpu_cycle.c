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

    // Validar que la instrucción sea válida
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

    if (strcmp(instruction_name, "NO_OP") == 0) {
        log_info(context->logger, "Ejecutando NO_OP");
        // No hace nada
    }
    else if (strcmp(instruction_name, "IO") == 0) {
        log_info(context->logger, "Ejecutando IO");
       
        // TODO: Implementar comunicación con I/O
    }
    else if (strcmp(instruction_name, "EXIT") == 0) {
        log_info(context->logger, "Ejecutando EXIT , finalizando el proceso");
        context->interrupted = true;  // Marcar como interrumpido para terminar el ciclo
        success = true;  // La instrucción se ejecutó correctamente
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
    else if (strcmp(instruction_name, "WRITE") == 0) {
        if (context->current_instruction->cant_parameters != 2) {
            log_error(context->logger, "WRITE requiere exactamente 2 parámetros");
            success = false;
        } else {
            int address = atoi(context->current_instruction->parameters[0]);
            int value = atoi(context->current_instruction->parameters[1]);
            log_info(context->logger, "Escribiendo el valor %d en la dirección %d", value, address);
            // TODO: Implementar comunicación con memoria 
        }
    }
    else if (strcmp(instruction_name, "READ") == 0) {
        if (context->current_instruction->cant_parameters != 1) {
            log_error(context->logger, "READ requiere exactamente 1 parámetro");
            success = false;
        } else {
            int address = atoi(context->current_instruction->parameters[0]);
            log_info(context->logger, "Leyendo de la dirección %d", address);
            // TODO: Implementar comunicación con memoria
        }
    }

    if (success) {
        if (strcmp(instruction_name, "GOTO") != 0) {
            context->pc++; // incrementamos el PC solo si no es GOTO
        }
    }

    free_instruction(context->current_instruction);
    context->state = FETCH; // cambiamos el estado a FETCH
    return success;
}

void handle_interrupt(cpu_context_t* context) { // se manejan las interrupciones
    context->interrupted = true;
    context->state = INTERRUPTED;
    log_info(context->logger, "Proceso %d fue  interrumpido", context->pid);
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
                break;
            
            case INTERRUPTED:
                log_info(context->logger, "Proceso %d , el estado INTERRUPTED fue detectado", context->pid);
                return;
        }
    }
    log_info(context->logger, "Proceso %d , ciclo finalizado por interrupción", context->pid);
} 