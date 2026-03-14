#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembly.h"

const int instructions_number =  12;

Instruction instructions[instructions_number] = {
    {"add", 0x01, 0},
    {"sub", 0x02, 0},
    {"mul", 0x03, 0},
    {"div", 0x04, 0},
    {"mod", 0x05, 0},
    {"inc", 0x06, 0},
    {"dec", 0x07, 0},
    {"push", 0x08, 1},
    {"print", 0x16, 0},
    {"movv", 0x1C, 2},
    {"movrs", 0x1F, 1},
    {"incr", 0x26, 1},
};


void assembly(const char *input_fn, const char *output_fn)
{
    FILE *prog = fopen(input_fn, "r");
    if (prog == NULL)
    {
        perror("Error when opening prog file");
        exit(-1);
    }
    FILE *binary = fopen(output_fn, "wb");
    if (binary == NULL)
    {
        perror("Error when opening binary file");
        exit(-1);
    }

    // Write header
    char magic_number[2] = "MC";
    uint16_t stack_size = 4;
    uint16_t ram_size = 64;
    char gmode = 1;
    fwrite(magic_number, sizeof(magic_number), 1, binary);
    fwrite(&stack_size, sizeof(stack_size), 1, binary);
    fwrite(&ram_size, sizeof(ram_size), 1, binary);
    fwrite(&gmode, sizeof(gmode), 1, binary);
    loop(prog, binary);

    fclose(prog);
    fclose(binary);
    if(prog == 0)
    {
        perror("Error when closing prog file");
        exit(-1);
    }
    if (binary == 0)
    {
        perror("Error when closing binary file");
        exit(-1);
    }
}

int get_opcode(const char *token)
{
    for (int i = 0; i < instructions_number; i++)
    {
        if (!strcmp(instructions[i].name, token)) return i;
    }
    return -1;
}

void loop(FILE *prog, FILE *binary)
{
    char line[256];
    while(fgets(line, sizeof(line), prog))
    {
        char *token = strtok(line, " \t\n,");
        if(token == NULL || token[0] == ';')
            continue;

        int op = get_opcode(token);
        if (op != -1)
            op2bin(op, binary);
    }
}

void op2bin(int op, FILE *binary)
{
    putc(instructions[op].opcode, binary);

    if (instructions[op].arg_count == 1)
    {
        char *arg = strtok(NULL, " \t\n,");
        if (arg != NULL)
        {
            if (arg[0] == 'r')
            {
                int reg_num = atoi(&arg[1]);
                putc((uint8_t)reg_num, binary);
            }
            else
            {
                uint32_t value = (uint32_t)strtol(arg, NULL, 0);
                fwrite(&value, sizeof(uint32_t), 1, binary);
            }
        }
        else
        {
            fprintf(stderr, "Error: expected argument for %s\n", instructions[op].name);
        }
    }
    else if (instructions[op].arg_count == 2)
    {
        char *arg1 = strtok(NULL, " \t\n,");
        char *arg2 = strtok(NULL, " \t\n,");
        if (arg1 != NULL && arg2 != NULL)
        {
            if (arg1[0] == 'r') putc((uint8_t)atoi(&arg1[1]), binary);
            else
            {
                uint32_t value = (uint32_t) strtol(arg1, NULL, 0);
                fwrite(&value, sizeof(uint32_t), 1, binary);
            }

            if (arg2[0] == 'r') putc((uint8_t)atoi(&arg2[1]), binary);
            else
            {
                uint32_t value = (uint32_t) strtol(arg2, NULL, 0);
                fwrite(&value, sizeof(uint32_t), 1, binary);
            }
        }
    }
}
