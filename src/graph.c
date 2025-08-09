
#include "parser.h"
#include "rpn.h"
#include "render.h"
#include <stdio.h>

int main() {
    char input[256];
    printf("Enter function: ");
    if (!fgets(input, sizeof(input), stdin)) {
        printf("n/a\n");
        return 1;
    }
    
    // Remove newline
    input[strcspn(input, "\n")] = '\0';
    
    // Parse and validate
    TokenNode* tokens = parse_expression(input);
    if (!tokens || !validate_expression(tokens)) {
        printf("n/a\n");
        tokens_free(tokens);
        return 1;
    }
    
    // Convert to RPN
    RPNNode* rpn = shunting_yard(tokens);
    if (!rpn) {
        printf("n/a\n");
        tokens_free(tokens);
        return 1;
    }
    
    // Render graph
    render_graph(rpn);
    
    // Cleanup
    tokens_free(tokens);
    rpn_free(rpn);
    return 0;
}