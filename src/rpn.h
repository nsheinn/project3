#ifndef RPN_H
#define RPN_H

#include "parser.h"

typedef struct RPNNode {
    TokenType type;
    char op;
    char* func;
    double value;
    struct RPNNode* next;
} RPNNode;

RPNNode* shunting_yard(const TokenNode* infix);
double evaluate_rpn(const RPNNode* rpn, double x);
void rpn_free(RPNNode* head);

#endif