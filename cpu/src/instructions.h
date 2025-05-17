#include <stdbool.h>

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H
// Estructura para una instrucción parseada
typedef struct {
    char* name;
    char** parameters;
    int cant_parameters;
} t_instruction;

// Funciones básicas para el manejo de instrucciones
t_instruction* parse_instruction(char* instruction);
void free_instruction(t_instruction* instruction);

#endif // INSTRUCTIONS_H 