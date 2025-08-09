#include "parser.h"
#include "stack.h"
#include <stdlib.h>
#include <string.h>

static TokenNode* add_token(TokenNode* last, TokenType type, char op, const char* func, double value) {
    TokenNode* new_node = (TokenNode*)malloc(sizeof(TokenNode));
    new_node->type = type;
    new_node->op = op;
    new_node->func = func ? strdup(func) : NULL;
    new_node->value = value;
    new_node->next = NULL;
    
    if (last) last->next = new_node;
    return new_node;
}

TokenNode* parse_expression(const char* input) {
    if (!input || !*input) return NULL;
    
    TokenNode* head = NULL;
    TokenNode* last = NULL;
    StackNode* stack = NULL;
    
    while (*input) {
        if (is_space(*input)) {
            input++;
            continue;
        }
        
        if (*input == 'x') {
            last = add_token(last, TOK_VARIABLE, '\0', NULL, 0.0);
            if (!head) head = last;
            input++;
        }
        else if (is_digit(*input) || *input == '.') {
            char* end;
            double value = strtod(input, &end);
            last = add_token(last, TOK_NUMBER, '\0', NULL, value);
            if (!head) head = last;
            input = end;
        }
        else if (*input == '(') {
            last = add_token(last, TOK_LPAREN, '(', NULL, 0.0);
            if (!head) head = last;
            input++;
        }
        else if (*input == ')') {
            last = add_token(last, TOK_RPAREN, ')', NULL, 0.0);
            if (!head) head = last;
            input++;
        }
        else if (strchr("+-*/", *input)) {
            last = add_token(last, TOK_OPERATOR, *input, NULL, 0.0);
            if (!head) head = last;
            input++;
        }
        else if (is_alpha(*input)) {
            const char* start = input;
            while (is_alpha(*input)) input++;
            
            char* func = strndup(start, input - start);
            last = add_token(last, TOK_FUNCTION, '\0', func, 0.0);
            if (!head) head = last;
            free(func);
        }
        else {
            tokens_free(head);
            return NULL;
        }
    }
    
    stack_free(stack);
    return head;
}

int validate_expression(const TokenNode* head) {
    StackNode* stack = NULL;
    const TokenNode* current = head;
    
    while (current) {
        if (current->type == TOK_LPAREN) {
            stack = stack_push(stack, current->type, current->op, current->func, current->value);
        }
        else if (current->type == TOK_RPAREN) {
            if (!stack || stack->type != TOK_LPAREN) {
                stack_free(stack);
                return 0;
            }
            stack = stack_pop(stack);
        }
        current = current->next;
    }
    
    int valid = (stack == NULL);
    stack_free(stack);
    return valid;
}

void tokens_free(TokenNode* head) {
    while (head) {
        TokenNode* next = head->next;
        if (head->func) free(head->func);
        free(head);
        head = next;
    }
}