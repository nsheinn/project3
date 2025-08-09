#include "render.h"
#include "common.h"
#include <stdio.h>

void render_graph(const RPNNode* rpn) {
    char field[HEIGHT][WIDTH];
    
    // Initialize field with dots
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            field[y][x] = '.';
        }
    }
    
    // Calculate and plot points
    for (int col = 0; col < WIDTH; col++) {
        double x_val = (4 * PI) * col / (WIDTH - 1);
        double y_val = evaluate_rpn(rpn, x_val);
        
        // Skip invalid or out-of-range points
        if (isnan(y_val) || y_val < -1.0 || y_val > 1.0) {
            continue;
        }
        
        // Convert y to row index (origin at top, y = -1 -> bottom, y = 1 -> top)
        int row = (int)round((1.0 - y_val) * (HEIGHT - 1) / 2.0);
        
        // Ensure row is in bounds (должно быть, но на всякий случай)
        if (row >= 0 && row < HEIGHT) {
            field[row][col] = '*';
        }
    }
    
    // Print the field
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(field[y][x]);
        }
        putchar('\n');
    }
}