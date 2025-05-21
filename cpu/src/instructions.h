#include "globalCpu.h"

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

t_instruction* parse_instruction(char* instruction);
void free_instruction(t_instruction* instruction);

#endif 