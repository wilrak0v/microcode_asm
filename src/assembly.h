#ifndef ASSEMBLY_H
#define ASSEMBLY_H

#include <stdint.h>
#include <stdio.h>

extern const int instructions_number;

typedef struct {
    const char *name;
    uint8_t opcode;
    int arg_count;
} Instruction;

extern Instruction instructions[];

void assembly(const char *input_fn, const char *output_fn);
int get_opcode(const char *token);
void loop(FILE *prog, FILE *binary);
void op2bin(int op, FILE *binary);

#endif
