#ifndef PARSER_H
#define PARSER_H

#include "common.h"

typedef struct TokenNode {
    TokenType type;
    char op;
    char* func;
    double value;
    struct TokenNode* next;
} TokenNode;

TokenNode* parse_expression(const char* input);
void tokens_free(TokenNode* head);
int validate_expression(const TokenNode* head);

#endif