#include "instructions.h"
#include <stdlib.h>
#include <string.h>

// Función auxiliar para contar espacios en una cadena
int count_spaces(const char* string) {
    int spaces = 0;
    for(int i = 0; string[i] != '\0'; i++) {
        if(string[i] == ' ') spaces++;
    }
    return spaces;
}

// Función auxiliar para obtener una palabra desde una posición
char* get_word(const char* string, int start) {
    int i = start;
    // Avanzar hasta encontrar un espacio o el final
    while(string[i] != ' ' && string[i] != '\0') {
        i++;
    }
    
    // Calcular longitud de la palabra
    int length = i - start;
    
    // Reservar memoria para la palabra + el '\0'
    char* word = malloc(length + 1);
    
    // Copiar la palabra
    for(int j = 0; j < length; j++) {
        word[j] = string[start + j];
    }
    word[length] = '\0';
    
    return word;
}

t_instruction* parse_instruction(char* instruction) {
    // Crear la estructura para la instrucción
    t_instruction* parsed_instruction = malloc(sizeof(t_instruction));
    
    // Contar cuántos parámetros tendrá (número de espacios)
    int num_parameters = count_spaces(instruction);
    
    // Reservar memoria para los parámetros
    parsed_instruction->parameters = malloc(sizeof(char*) * num_parameters);
    parsed_instruction->cant_parameters = 0;
    
    // Obtener el nombre de la instrucción (primera palabra)
    parsed_instruction->name = get_word(instruction, 0);
    
    // Obtener los parámetros
    int position = strlen(parsed_instruction->name) + 1; // +1 para saltar el espacio
    
    while(position < strlen(instruction)) {
        // Saltar espacios
        while(instruction[position] == ' ') position++;
        
        // Si llegamos al final, terminar
        if(instruction[position] == '\0') break;
        
        // Obtener el parámetro
        parsed_instruction->parameters[parsed_instruction->cant_parameters] = get_word(instruction, position);
        parsed_instruction->cant_parameters++;
        
        // Avanzar la posición
        position += strlen(parsed_instruction->parameters[parsed_instruction->cant_parameters - 1]) + 1;
    }
    
    return parsed_instruction;
}

void free_instruction(t_instruction* instruction) {
    if (instruction == NULL) return;
    
    // Liberar el nombre
    free(instruction->name);
    
    // Liberar cada parámetro
    for (int i = 0; i < instruction->cant_parameters; i++) {
        free(instruction->parameters[i]);
    }
    
    
    free(instruction->parameters);
    
   
    free(instruction);
} 