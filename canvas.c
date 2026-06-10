#include <stdio.h>
#include <stdlib.h>
#include "canvas.h"

Canvas* create_canvas(int width, int height) {
    if (width <= 0 || height <= 0) return NULL;
    
    Canvas *canvas = (Canvas*)malloc(sizeof(Canvas));
    if (!canvas) return NULL;
    
    canvas->width = width;
    canvas->height = height;
    canvas->grid = (char**)malloc(height * sizeof(char*));
    if (!canvas->grid) {
        free(canvas);
        return NULL;
    }
    
    for (int i = 0; i < height; i++) {
        canvas->grid[i] = (char*)malloc(width * sizeof(char));
        if (!canvas->grid[i]) {
            for (int j = 0; j < i; j++) {
                free(canvas->grid[j]);
            }
            free(canvas->grid);
            free(canvas);
            return NULL;
        }
    }
    
    clear_canvas(canvas);
    return canvas;
}

void free_canvas(Canvas *canvas) {
    if (!canvas) return;
    for (int i = 0; i < canvas->height; i++) {
        free(canvas->grid[i]);
    }
    free(canvas->grid);
    free(canvas);
}

void clear_canvas(Canvas *canvas) {
    if (!canvas) return;
    for (int i = 0; i < canvas->height; i++) {
        for (int j = 0; j < canvas->width; j++) {
            canvas->grid[i][j] = '_';
        }
    }
}

void set_pixel(Canvas *canvas, int x, int y, char ch) {
    if (!canvas) return;
    if (x >= 0 && x < canvas->width && y >= 0 && y < canvas->height) {
        canvas->grid[y][x] = ch;
    }
}

void draw_line(Canvas *canvas, int x1, int y1, int x2, int y2, char ch) {
    if (!canvas) return;
    
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        set_pixel(canvas, x1, y1, ch);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_rectangle(Canvas *canvas, int x, int y, int w, int h, char ch) {
    if (!canvas || w <= 0 || h <= 0) return;
    
    // Draw 4 border segments
    draw_line(canvas, x, y, x + w - 1, y, ch);                 // Top
    draw_line(canvas, x, y + h - 1, x + w - 1, y + h - 1, ch); // Bottom
    draw_line(canvas, x, y, x, y + h - 1, ch);                 // Left
    draw_line(canvas, x + w - 1, y, x + w - 1, y + h - 1, ch); // Right
}

void draw_circle(Canvas *canvas, int cx, int cy, int radius, char ch) {
    if (!canvas || radius < 0) return;
    
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    while (x <= y) {
        // Draw 8 symmetric octant points
        set_pixel(canvas, cx + x, cy + y, ch);
        set_pixel(canvas, cx - x, cy + y, ch);
        set_pixel(canvas, cx + x, cy - y, ch);
        set_pixel(canvas, cx - x, cy - y, ch);
        set_pixel(canvas, cx + y, cy + x, ch);
        set_pixel(canvas, cx - y, cy + x, ch);
        set_pixel(canvas, cx + y, cy - x, ch);
        set_pixel(canvas, cx - y, cy - x, ch);

        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

void draw_triangle(Canvas *canvas, int x1, int y1, int x2, int y2, int x3, int y3, char ch) {
    if (!canvas) return;
    
    // Draw 3 border segments
    draw_line(canvas, x1, y1, x2, y2, ch);
    draw_line(canvas, x2, y2, x3, y3, ch);
    draw_line(canvas, x3, y3, x1, y1, ch);
}

void display_canvas(const Canvas *canvas) {
    if (!canvas) return;
    
    // Calculate size of string buffer needed:
    // Top border: 1 ('+') + width + 1 ('+') + 1 ('\n') = width + 3 chars
    // Bottom border: 1 ('+') + width + 1 ('+') + 1 ('\n') = width + 3 chars
    // Grid rows: height * (1 ('|') + width + 1 ('|') + 1 ('\n')) = height * (width + 3) chars
    // Total size = (height + 2) * (width + 3) chars + 1 for null-terminator
    int row_len = canvas->width + 3;
    int buffer_size = (canvas->height + 2) * row_len + 1;
    
    char *buffer = (char*)malloc(buffer_size);
    if (!buffer) {
        // Fallback to safe character-by-character/line-by-line printing if allocation fails
        printf("+");
        for (int j = 0; j < canvas->width; j++) {
            putchar('-');
        }
        printf("+\n");
        for (int i = 0; i < canvas->height; i++) {
            putchar('|');
            for (int j = 0; j < canvas->width; j++) {
                putchar(canvas->grid[i][j]);
            }
            printf("|\n");
        }
        printf("+");
        for (int j = 0; j < canvas->width; j++) {
            putchar('-');
        }
        printf("+\n");
        return;
    }
    
    char *ptr = buffer;
    
    // Top border
    *ptr++ = '+';
    for (int j = 0; j < canvas->width; j++) {
        *ptr++ = '-';
    }
    *ptr++ = '+';
    *ptr++ = '\n';
    
    // Grid rows
    for (int i = 0; i < canvas->height; i++) {
        *ptr++ = '|';
        for (int j = 0; j < canvas->width; j++) {
            *ptr++ = canvas->grid[i][j];
        }
        *ptr++ = '|';
        *ptr++ = '\n';
    }
    
    // Bottom border
    *ptr++ = '+';
    for (int j = 0; j < canvas->width; j++) {
        *ptr++ = '-';
    }
    *ptr++ = '+';
    *ptr++ = '\n';
    
    *ptr = '\0';
    
    // Output everything in a single fast call
    fputs(buffer, stdout);
    free(buffer);
}
