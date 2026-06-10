#ifndef CANVAS_H
#define CANVAS_H

typedef struct {
    int width;
    int height;
    char **grid;
} Canvas;

/**
 * Creates a canvas of size width x height, dynamically allocating memory.
 * Returns a pointer to the created Canvas, or NULL on failure.
 */
Canvas* create_canvas(int width, int height);

/**
 * Frees all dynamically allocated memory for the canvas.
 */
void free_canvas(Canvas *canvas);

/**
 * Fills the canvas grid with the background character '_'.
 */
void clear_canvas(Canvas *canvas);

/**
 * Sets a character at (x, y) if it is within canvas bounds.
 */
void set_pixel(Canvas *canvas, int x, int y, char ch);

/**
 * Draws a line from (x1, y1) to (x2, y2) using Bresenham's Line Algorithm.
 */
void draw_line(Canvas *canvas, int x1, int y1, int x2, int y2, char ch);

/**
 * Draws the outline of a rectangle starting at top-left (x, y) with width w and height h.
 */
void draw_rectangle(Canvas *canvas, int x, int y, int w, int h, char ch);

/**
 * Draws the outline of a circle centered at (cx, cy) with radius r using Midpoint Circle Algorithm.
 */
void draw_circle(Canvas *canvas, int cx, int cy, int radius, char ch);

/**
 * Draws a triangle outline connecting vertices (x1,y1), (x2,y2), and (x3,y3).
 */
void draw_triangle(Canvas *canvas, int x1, int y1, int x2, int y2, int x3, int y3, char ch);

/**
 * Outputs the canvas to the terminal.
 */
void display_canvas(const Canvas *canvas);

#endif // CANVAS_H
