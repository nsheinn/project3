#include "rpn.h"
#include "stack.h"
#include <stdlib.h>
#include <string.h>

static int get_precedence(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        default: return 0;
    }
}

RPNNode* shunting_yard(const TokenNode* infix) {
    StackNode* stack = NULL;
    RPNNode* output_head = NULL;
    RPNNode* output_tail = NULL;
    
    const TokenNode* current = infix;
    while (current) {
        if (current->type == TOK_NUMBER || current->type == TOK_VARIABLE) {
            RPNNode* new_node = (RPNNode*)malloc(sizeof(RPNNode));
            *new_node = (RPNNode){
                .type = current->type,
                .op = current->op,
                .func = current->func ? strdup(current->func) : NULL,
                .value = current->value,
                .next = NULL
            };
            
            if (!output_head) output_head = new_node;
            if (output_tail) output_tail->next = new_node;
            output_tail = new_node;
        }
        else if (current->type == TOK_FUNCTION) {
            stack = stack_push(stack, current->type, current->op, current->func, current->value);
        }
        else if (current->type == TOK_OPERATOR) {
            while (stack && stack->type == TOK_OPERATOR && 
                   get_precedence(stack->op) >= get_precedence(current->op)) {
                RPNNode* new_node = (RPNNode*)malloc(sizeof(RPNNode));
                *new_node = (RPNNode){
                    .type = stack->type,
                    .op = stack->op,
                    .func = NULL,
                    .value = 0,
                    .next = NULL
                };
                
                if (!output_head) output_head = new_node;
                if (output_tail) output_tail->next = new_node;
                output_tail = new_node;
                
                stack = stack_pop(stack);
            }
            stack = stack_push(stack, current->type, current->op, NULL, 0);
        }
        else if (current->type == TOK_LPAREN) {
            stack = stack_push(stack, current->type, current->op, NULL, 0);
        }
        else if (current->type == TOK_RPAREN) {
            while (stack && stack->type != TOK_LPAREN) {
                RPNNode* new_node = (RPNNode*)malloc(sizeof(RPNNode));
                *new_node = (RPNNode){
                    .type = stack->type,
                    .op = stack->op,
                    .func = stack->func ? strdup(stack->func) : NULL,
                    .value = 0,
                    .next = NULL
                };
                
                if (!output_head) output_head = new_node;
                if (output_tail) output_tail->next = new_node;
                output_tail = new_node;
                
                stack = stack_pop(stack);
            }
            if (!stack) {
                rpn_free(output_head);
                stack_free(stack);
                return NULL;
            }
            stack = stack_pop(stack);
        }
        
        current = current->next;
    }
    
    while (stack) {
        if (stack->type == TOK_LPAREN) {
            rpn_free(output_head);
            stack_free(stack);
            return NULL;
        }
        
        RPNNode* new_node = (RPNNode*)malloc(sizeof(RPNNode));
        *new_node = (RPNNode){
            .type = stack->type,
            .op = stack->op,
            .func = stack->func ? strdup(stack->func) : NULL,
            .value = 0,
            .next = NULL
        };
        
        if (!output_head) output_head = new_node;
        if (output_tail) output_tail->next = new_node;
        output_tail = new_node;
        
        stack = stack_pop(stack);
    }
    
    return output_head;
}

double evaluate_rpn(const RPNNode* rpn, double x) {    StackNode* stack = NULL;
    const RPNNode* current = rpn;
    
    while (current) {
        if (current->type == TOK_NUMBER) {
            stack = stack_push(stack, current->type, '\0', NULL, current->value);
        }
        else if (current->type == TOK_VARIABLE) {
            stack = stack_push(stack, current->type, '\0', NULL, x);
        }
        else if (current->type == TOK_OPERATOR) {
            if (!stack || !stack->next) return NAN;
            
            double b = stack->value;
            stack = stack_pop(stack);
            double a = stack->value;
            stack = stack_pop(stack);
            
            double result;
            switch (current->op) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                default: return NAN;
            }
            stack = stack_push(stack, TOK_NUMBER, '\0', NULL, result);
        }
        else if (current->type == TOK_FUNCTION) {
            if (!stack) return NAN;
            
            double a = stack->value;
            stack = stack_pop(stack);
            
            double result;
            if (strcmp(current->func, "sin") == 0) result = sin(a);
            else if (strcmp(current->func, "cos") == 0) result = cos(a);
            else if (strcmp(current->func, "tan") == 0) result = tan(a);
            else if (strcmp(current->func, "ctg") == 0) result = 1 /tan(a);
            else if (strcmp(current->func, "sqrt") == 0) result = sqrt(a);
			else if (strcmp(current->func, "ln") == 0) result = log(a);
            else return NAN;
            
            stack = stack_push(stack, TOK_NUMBER, '\0', NULL, result);
        }
        
        current = current->next;
    }
    
    if (!stack || stack->next) {
        stack_free(stack);
        return NAN;
    }
    
    double result = stack->value;
    stack_free(stack);
    return result;
}

void rpn_free(RPNNode* head) {
    while (head) {
        RPNNode* next = head->next;
        if (head->func) free(head->func);
        free(head);
        head = next;
    }
}