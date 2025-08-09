#include "stack.h"
#include <stdlib.h>
#include <string.h>

StackNode* stack_push(StackNode* top, TokenType type, char op, char* func, double value) {
    StackNode* new_node = (StackNode*)malloc(sizeof(StackNode));
    new_node->type = type;
    new_node->op = op;
    new_node->func = func ? strdup(func) : NULL;
    new_node->value = value;
    new_node->next = top;
    return new_node;
}

StackNode* stack_pop(StackNode* top) {
    if (!top) return NULL;
    StackNode* next = top->next;
    if (top->func) free(top->func);
    free(top);
    return next;
}

void stack_free(StackNode* top) {
    while (top) {
        top = stack_pop(top);
    }
}