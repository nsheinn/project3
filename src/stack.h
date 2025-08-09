#ifndef STACK_H
#define STACK_H

#include "common.h"

typedef struct StackNode {
    TokenType type;
    char op;
    char* func;
    double value;
    struct StackNode* next;
} StackNode;

StackNode* stack_push(StackNode* top, TokenType type, char op, char* func, double value);
StackNode* stack_pop(StackNode* top);
void stack_free(StackNode* top);

#endif