#ifndef MENU_H
#define MENU_H

#include "canvas.h"
#include "shapes.h"

/**
 * Runs the main interactive menu loop, refreshing the screen, 
 * displaying the canvas, listing shapes, and handling user inputs.
 * Accepts double pointer to Canvas to allow resizing.
 */
void run_menu_loop(Canvas **canvas, ShapeList *list);

#endif // MENU_H
