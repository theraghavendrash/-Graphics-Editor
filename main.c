#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canvas.h"
#include "shapes.h"
#include "menu.h"

// Helper to prompt dimensions with default values
static int get_dimension_with_default(const char *prompt, int min, int max, int default_val) {
    char buffer[128];
    int val;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return default_val;
        }
        
        // Remove trailing newline character
        buffer[strcspn(buffer, "\n")] = '\0';
        
        // If user just pressed Enter, return the default value
        if (strlen(buffer) == 0) {
            return default_val;
        }
        
        if (sscanf(buffer, "%d", &val) == 1) {
            if (val >= min && val <= max) {
                return val;
            } else {
                printf("\033[1;31mError: Value must be in range [%d, %d]. Please try again.\033[0m\n", min, max);
            }
        } else {
            printf("\033[1;31mError: Invalid number format. Enter an integer or press [Enter] for default.\033[0m\n");
        }
    }
}

int main(void) {
    // Print stylish startup screen
    printf("\033[1;36m==================================================\033[0m\n");
    printf("\033[1;32m       Welcome to 2D Graphics Editor (in C)       \033[0m\n");
    printf("\033[1;36m==================================================\033[0m\n");
    printf("Please configure your canvas properties below.\n");
    printf("You can press [Enter] to accept default values.\n\n");
    
    int width = get_dimension_with_default("Enter canvas width (10 to 120) [default: 80]: ", 10, 120, 80);
    int height = get_dimension_with_default("Enter canvas height (5 to 50)  [default: 25]: ", 5, 50, 25);
    
    printf("\nInitializing Canvas of size %d x %d...\n", width, height);
    
    Canvas *canvas = create_canvas(width, height);
    if (!canvas) {
        printf("\033[1;31mFatal error: Could not allocate memory for canvas.\033[0m\n");
        return 1;
    }
    
    ShapeList list;
    init_shape_list(&list);
    
    // Start main application loop
    run_menu_loop(&canvas, &list);
    
    // Cleanup allocated canvas memory before exiting
    free_canvas(canvas);
    
    return 0;
}
