#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"

// Clear the screen and position the cursor at the top-left
static void clear_screen() {
    printf("\033[H\033[2J");
    fflush(stdout);
}

// Prompt the user for an integer with robust input validation
static int read_int_validated(const char *prompt, int min, int max, int *out_val) {
    char buffer[128];
    int val;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0; // EOF
        }
        
        // Remove trailing newline character
        buffer[strcspn(buffer, "\n")] = '\0';
        
        // Try parsing an integer
        if (sscanf(buffer, "%d", &val) == 1) {
            if (val >= min && val <= max) {
                *out_val = val;
                return 1;
            } else {
                printf("\033[1;31mError: Value must be in range [%d, %d]. Please try again.\033[0m\n", min, max);
            }
        } else {
            printf("\033[1;31mError: Invalid input. Please enter a valid integer.\033[0m\n");
        }
    }
}

// Display top logo/banner for the application
static void print_banner() {
    printf("\033[1;36m==================================================\033[0m\n");
    printf("\033[1;36m*             2D GRAPHICS EDITOR IN C            *\033[0m\n");
    printf("\033[1;36m==================================================\033[0m\n");
}

// Display shape list table in a formatted style
static void print_shapes_list(const ShapeList *list) {
    printf("\033[1;35m--- ACTIVE SHAPES IN CANVAS (%d/%d) ---\033[0m\n", list->count, MAX_OBJECTS);
    if (list->count == 0) {
        printf("\033[90m(The canvas is empty. Draw some shapes using the menu below)\033[0m\n");
        printf("----------------------------------------------------------------------\n");
        return;
    }
    
    printf("%-4s | %-10s | %-50s\n", "ID", "Type", "Parameters");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < list->count; i++) {
        const GraphicObject *obj = &list->objects[i];
        switch (obj->type) {
            case SHAPE_LINE:
                printf("\033[1;32m%-4d\033[0m | %-10s | Start: (%d, %d) -> End: (%d, %d)\n",
                       obj->id, "Line", obj->data.line.x1, obj->data.line.y1, obj->data.line.x2, obj->data.line.y2);
                break;
            case SHAPE_RECTANGLE:
                printf("\033[1;32m%-4d\033[0m | %-10s | Top-Left: (%d, %d), Size: %dx%d\n",
                       obj->id, "Rectangle", obj->data.rect.x, obj->data.rect.y, obj->data.rect.w, obj->data.rect.h);
                break;
            case SHAPE_CIRCLE:
                printf("\033[1;32m%-4d\033[0m | %-10s | Center: (%d, %d), Radius: %d\n",
                       obj->id, "Circle", obj->data.circle.cx, obj->data.circle.cy, obj->data.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                printf("\033[1;32m%-4d\033[0m | %-10s | V1: (%d,%d), V2: (%d,%d), V3: (%d,%d)\n",
                       obj->id, "Triangle", obj->data.triangle.x1, obj->data.triangle.y1,
                       obj->data.triangle.x2, obj->data.triangle.y2,
                       obj->data.triangle.x3, obj->data.triangle.y3);
                break;
        }
    }
    printf("----------------------------------------------------------------------\n");
}

static void handle_add_line(Canvas *canvas, ShapeList *list) {
    int x1, y1, x2, y2;
    printf("\n\033[1;33m--- Draw a Line ---\033[0m\n");
    if (!read_int_validated("Enter x1 (start x): ", 0, canvas->width - 1, &x1)) return;
    if (!read_int_validated("Enter y1 (start y): ", 0, canvas->height - 1, &y1)) return;
    if (!read_int_validated("Enter x2 (end x): ", 0, canvas->width - 1, &x2)) return;
    if (!read_int_validated("Enter y2 (end y): ", 0, canvas->height - 1, &y2)) return;
    
    int id = add_line(list, x1, y1, x2, y2);
    if (id != -1) {
        printf("\033[1;32mSuccess: Line added with ID %d!\033[0m\n", id);
    } else {
        printf("\033[1;31mError: Shape list is full!\033[0m\n");
    }
}

static void handle_add_rectangle(Canvas *canvas, ShapeList *list) {
    int x, y, w, h;
    printf("\n\033[1;33m--- Draw a Rectangle ---\033[0m\n");
    if (!read_int_validated("Enter top-left x coordinate: ", 0, canvas->width - 1, &x)) return;
    if (!read_int_validated("Enter top-left y coordinate: ", 0, canvas->height - 1, &y)) return;
    if (!read_int_validated("Enter width (>0): ", 1, canvas->width - x, &w)) return;
    if (!read_int_validated("Enter height (>0): ", 1, canvas->height - y, &h)) return;
    
    int id = add_rectangle(list, x, y, w, h);
    if (id != -1) {
        printf("\033[1;32mSuccess: Rectangle added with ID %d!\033[0m\n", id);
    } else {
        printf("\033[1;31mError: Shape list is full!\033[0m\n");
    }
}

static void handle_add_circle(Canvas *canvas, ShapeList *list) {
    int cx, cy, radius;
    printf("\n\033[1;33m--- Draw a Circle ---\033[0m\n");
    if (!read_int_validated("Enter center cx: ", 0, canvas->width - 1, &cx)) return;
    if (!read_int_validated("Enter center cy: ", 0, canvas->height - 1, &cy)) return;
    
    // A sensible maximum radius to prevent extreme draw values
    int max_radius = canvas->width > canvas->height ? canvas->width : canvas->height;
    if (!read_int_validated("Enter radius (>=0): ", 0, max_radius, &radius)) return;
    
    int id = add_circle(list, cx, cy, radius);
    if (id != -1) {
        printf("\033[1;32mSuccess: Circle added with ID %d!\033[0m\n", id);
    } else {
        printf("\033[1;31mError: Shape list is full!\033[0m\n");
    }
}

static void handle_add_triangle(Canvas *canvas, ShapeList *list) {
    int x1, y1, x2, y2, x3, y3;
    printf("\n\033[1;33m--- Draw a Triangle ---\033[0m\n");
    if (!read_int_validated("Enter x1 (vertex 1): ", 0, canvas->width - 1, &x1)) return;
    if (!read_int_validated("Enter y1 (vertex 1): ", 0, canvas->height - 1, &y1)) return;
    if (!read_int_validated("Enter x2 (vertex 2): ", 0, canvas->width - 1, &x2)) return;
    if (!read_int_validated("Enter y2 (vertex 2): ", 0, canvas->height - 1, &y2)) return;
    if (!read_int_validated("Enter x3 (vertex 3): ", 0, canvas->width - 1, &x3)) return;
    if (!read_int_validated("Enter y3 (vertex 3): ", 0, canvas->height - 1, &y3)) return;
    
    int id = add_triangle(list, x1, y1, x2, y2, x3, y3);
    if (id != -1) {
        printf("\033[1;32mSuccess: Triangle added with ID %d!\033[0m\n", id);
    } else {
        printf("\033[1;31mError: Shape list is full!\033[0m\n");
    }
}

static void handle_modify_shape(Canvas *canvas, ShapeList *list) {
    if (list->count == 0) {
        printf("\n\033[1;31mError: No shapes currently exist to modify.\033[0m\n");
        return;
    }
    
    int id;
    printf("\n\033[1;33m--- Modify Shape ---\033[0m\n");
    if (!read_int_validated("Enter the ID of the shape to modify: ", 1, list->next_id - 1, &id)) return;
    
    GraphicObject *obj = find_shape(list, id);
    if (!obj) {
        printf("\033[1;31mError: Shape with ID %d not found.\033[0m\n", id);
        return;
    }
    
    printf("Modifying shape ID %d (Type: %s)...\n", obj->id, 
           obj->type == SHAPE_LINE ? "Line" :
           obj->type == SHAPE_RECTANGLE ? "Rectangle" :
           obj->type == SHAPE_CIRCLE ? "Circle" : "Triangle");
    
    switch (obj->type) {
        case SHAPE_LINE: {
            int x1, y1, x2, y2;
            if (!read_int_validated("Enter new x1: ", 0, canvas->width - 1, &x1)) return;
            if (!read_int_validated("Enter new y1: ", 0, canvas->height - 1, &y1)) return;
            if (!read_int_validated("Enter new x2: ", 0, canvas->width - 1, &x2)) return;
            if (!read_int_validated("Enter new y2: ", 0, canvas->height - 1, &y2)) return;
            obj->data.line.x1 = x1;
            obj->data.line.y1 = y1;
            obj->data.line.x2 = x2;
            obj->data.line.y2 = y2;
            break;
        }
        case SHAPE_RECTANGLE: {
            int x, y, w, h;
            if (!read_int_validated("Enter new top-left x: ", 0, canvas->width - 1, &x)) return;
            if (!read_int_validated("Enter new top-left y: ", 0, canvas->height - 1, &y)) return;
            if (!read_int_validated("Enter new width (>0): ", 1, canvas->width - x, &w)) return;
            if (!read_int_validated("Enter new height (>0): ", 1, canvas->height - y, &h)) return;
            obj->data.rect.x = x;
            obj->data.rect.y = y;
            obj->data.rect.w = w;
            obj->data.rect.h = h;
            break;
        }
        case SHAPE_CIRCLE: {
            int cx, cy, r;
            if (!read_int_validated("Enter new center cx: ", 0, canvas->width - 1, &cx)) return;
            if (!read_int_validated("Enter new center cy: ", 0, canvas->height - 1, &cy)) return;
            int max_radius = canvas->width > canvas->height ? canvas->width : canvas->height;
            if (!read_int_validated("Enter new radius (>=0): ", 0, max_radius, &r)) return;
            obj->data.circle.cx = cx;
            obj->data.circle.cy = cy;
            obj->data.circle.radius = r;
            break;
        }
        case SHAPE_TRIANGLE: {
            int x1, y1, x2, y2, x3, y3;
            if (!read_int_validated("Enter new x1: ", 0, canvas->width - 1, &x1)) return;
            if (!read_int_validated("Enter new y1: ", 0, canvas->height - 1, &y1)) return;
            if (!read_int_validated("Enter new x2: ", 0, canvas->width - 1, &x2)) return;
            if (!read_int_validated("Enter new y2: ", 0, canvas->height - 1, &y2)) return;
            if (!read_int_validated("Enter new x3: ", 0, canvas->width - 1, &x3)) return;
            if (!read_int_validated("Enter new y3: ", 0, canvas->height - 1, &y3)) return;
            obj->data.triangle.x1 = x1;
            obj->data.triangle.y1 = y1;
            obj->data.triangle.x2 = x2;
            obj->data.triangle.y2 = y2;
            obj->data.triangle.x3 = x3;
            obj->data.triangle.y3 = y3;
            break;
        }
    }
    printf("\033[1;32mSuccess: Shape modified successfully!\033[0m\n");
}

static void handle_delete_shape(Canvas *canvas, ShapeList *list) {
    (void)canvas; // unused parameter warning mitigation
    if (list->count == 0) {
        printf("\n\033[1;31mError: No shapes currently exist to delete.\033[0m\n");
        return;
    }
    
    int id;
    printf("\n\033[1;33m--- Delete Shape ---\033[0m\n");
    if (!read_int_validated("Enter the ID of the shape to delete: ", 1, list->next_id - 1, &id)) return;
    
    if (delete_shape(list, id)) {
        printf("\033[1;32mSuccess: Shape ID %d deleted successfully!\033[0m\n", id);
    } else {
        printf("\033[1;31mError: Shape with ID %d not found.\033[0m\n", id);
    }
}

static void handle_resize_canvas(Canvas **canvas, ShapeList *list) {
    (void)list;
    int w, h;
    printf("\n\033[1;33m--- Resize Canvas ---\033[0m\n");
    printf("Current canvas dimensions: %d columns x %d rows.\n", (*canvas)->width, (*canvas)->height);
    if (!read_int_validated("Enter new width (10 to 120): ", 10, 120, &w)) return;
    if (!read_int_validated("Enter new height (5 to 50): ", 5, 50, &h)) return;
    
    Canvas *new_canvas = create_canvas(w, h);
    if (!new_canvas) {
        printf("\033[1;31mError: Could not allocate memory for new canvas size.\033[0m\n");
        return;
    }
    
    free_canvas(*canvas);
    *canvas = new_canvas;
    printf("\033[1;32mSuccess: Canvas resized to %d x %d!\033[0m\n", w, h);
}

void run_menu_loop(Canvas **canvas, ShapeList *list) {
    int choice;
    char press_enter_buf[16];
    
    while (1) {
        clear_screen();
        print_banner();
        
        // Re-rasterize shapes onto canvas and display it
        draw_shape_list(list, *canvas);
        display_canvas(*canvas);
        
        printf("\n");
        print_shapes_list(list);
        
        printf("\n\033[1;34m--- Operations Menu ---\033[0m\n");
        printf("1. Draw Line\n");
        printf("2. Draw Rectangle\n");
        printf("3. Draw Circle\n");
        printf("4. Draw Triangle\n");
        printf("5. Modify Shape (by ID)\n");
        printf("6. Delete Shape (by ID)\n");
        printf("7. Clear All Shapes\n");
        printf("8. Resize Canvas\n");
        printf("9. Exit Editor\n");
        printf("-----------------------\n");
        
        if (!read_int_validated("\033[1;36mSelect an option (1-9): \033[0m", 1, 9, &choice)) {
            break; // EOF or input error, break and clean exit
        }
        
        if (choice == 9) {
            printf("\nThank you for using 2D Graphics Editor. Goodbye!\n");
            break;
        }
        
        switch (choice) {
            case 1:
                handle_add_line(*canvas, list);
                break;
            case 2:
                handle_add_rectangle(*canvas, list);
                break;
            case 3:
                handle_add_circle(*canvas, list);
                break;
            case 4:
                handle_add_triangle(*canvas, list);
                break;
            case 5:
                handle_modify_shape(*canvas, list);
                break;
            case 6:
                handle_delete_shape(*canvas, list);
                break;
            case 7:
                init_shape_list(list);
                printf("\033[1;32mAll shapes cleared successfully!\033[0m\n");
                break;
            case 8:
                handle_resize_canvas(canvas, list);
                break;
        }
        
        printf("\nPress [Enter] to continue...");
        fgets(press_enter_buf, sizeof(press_enter_buf), stdin);
    }
}
