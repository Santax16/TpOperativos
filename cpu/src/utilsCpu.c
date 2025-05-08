#include "main.h"

// Función para parsear una instrucción en sus componentes
t_instruction* parse_instruction(char* instruction) {
    t_instruction* parsed_instruction = malloc(sizeof(t_instruction));
    
    // Separar la instrucción en tokens
    char* token = strtok(instruction, " ");
    parsed_instruction1->name = strdup(token); // reserva memoria para una cadena y copia el contenido de la cadena a esa nueva memoria
    // Si no perdemos el token cuando strtok modifique la cadena
    
    // Contar y guardar los parámetros
    parsed_instruction->parameters = malloc(sizeof(char*) * 3); // Máximo 3 parámetros
    parsed_instruction->cant_parameters = 0;
    
    while ((token = strtok(NULL, " ")) != NULL) {
        parsed_instruction->parameters[parsed_instruction->cant_parameters] = strdup(token);
        parsed_instruction->cant_parameters++;
    }
    
    return parsed_instruction;
}

// Función para ejecutar una instrucción
void execute_instruction(t_instruction* instruction, pcb_t* pcb) {
    printf("## PID: %d - Ejecutando: %s", pcb->pid, instruction->name);
    for (int i = 0; i < instruction->cant_parameters; i++) {
        printf(" %s", instruction->parameters[i]);
    }
    printf("\n");
    
    if (strcmp(instruction->name, "NO_OP") == 0) {
        sleep(1);
    }
    else if (strcmp(instruction->name, "IO") == 0) {
        printf("## PID: %d - Bloqueado por IO: %s %s\n", 
               pcb->pid, 
               instruction->parameters[0], 
               instruction->parameters[1]);
    }
    else if (strcmp(instruction->name, "EXIT") == 0) {
        printf("## PID: %d - Finalizado\n", pcb->pid);
    }
    else if (strcmp(instruction->name, "GOTO") == 0) {
        pcb->programcounter = atoi(instruction->parameters[0]);
        return; // No incrementamos el PC porque ya lo actualizamos
    }
    else if (strcmp(instruction->name, "WRITE") == 0) {
        printf("## PID: %d - Acción: ESCRIBIR - Dirección: %s - Valor: %s\n",
               pcb->pid,
               instruction->parameters[0],
               instruction->parameters[1]);
    }
    else if (strcmp(instruction->name, "READ") == 0) {
        printf("## PID: %d - Acción: LEER - Dirección: %s - Tamaño: %s\n",
               pcb->pid,
               instruction->parameters[0],
               instruction->parameters[1]);
    }
    
    pcb->programcounter++;
}

void execute_cycle(pcb_t* pcb, char** instructions) {
    char* instruction;
    while ((instruction = instructions[pcb->programcounter]) != NULL) {
        printf("## PID: %d - FETCH - Program Counter: %d\n", pcb->pid, pcb->programcounter);
        
        t_instruction* parsed_instruction = parse_instruction(instruction);
        execute_instruction(parsed_instruction, pcb);
        
        // Liberar memoria de la instrucción parseada
        free(parsed_instruction->name);
        for (int i = 0; i < parsed_instruction->cant_parameters; i++) {
            free(parsed_instruction->parameters[i]);
        }
        free(parsed_instruction->parameters);
        free(parsed_instruction);
        
        // Si es EXIT, terminamos el ciclo
        if (strcmp(instruction, "EXIT") == 0) {
            break;
        }
    }
}

void connect_dispatch_kernel(char * ip_kernel, char *dispatch_port, char* identifier){
    socket_dispatch = create_conection(ip_kernel, dispatch_port);
    
    if (socket_dispatch == -1) {
        printf("No se pudo conectar al Kernel desde Dispatch \n");
        return 1;
    }

    // Enviar handshake
    ID handshakeDispatch = HANDSHAKE_CPU;
    send(socket_dispatch, &handshakeDispatch, sizeof(ID), 0);
    
    // Enviar identificador
    send(socket_dispatch, identifier, strlen(identifier) + 1, 0);
    
    printf("Dispatch conectado al Kernel con identificador %s\n", identifier);
    
    close(socket_dispatch);
    return 0;
}

void connect_interrupt_kernel(char * ip_kernel, char *interrupt_port, char* identifier){
    socket_interrupt = create_conection(ip_kernel, interrupt_port);
    
    if (socket_interrupt == -1) {
        printf("No se pudo conectar al Kernel desde Interrupt \n");
        return 1;
    }

    // Enviar handshake
    ID handshakeInterrupt = HANDSHAKE_CPU;
    send(socket_interrupt, &handshakeInterrupt, sizeof(ID), 0);
    
    // Enviar identificador
    send(socket_interrupt, identifier, strlen(identifier) + 1, 0);
    
    printf("Interrupt conectado al Kernel con identificador %s\n", identifier);
    
    close(socket_interrupt);
    return 0;
}

void connect_cpu_memory(char *ip, char *port){
    int socket_memoria = create_conection(ip , port);

    if (socket_memoria == -1) {
        printf("No se pudo conectar a Memoria\n");
        return 1;
    }
    ID handshake = HANDSHAKE_CPU;
    send(socket_memoria, &handshake, sizeof(ID), 0);

    printf("Handshake CPU enviado a Memoria\n");

    close(socket_memoria);
    return 0;
}