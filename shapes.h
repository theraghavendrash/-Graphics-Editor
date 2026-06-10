#ifndef SHAPES_H
#define SHAPES_H

#include "canvas.h"

typedef enum {
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

typedef struct {
    int x1, y1;
    int x2, y2;
} LineData;

typedef struct {
    int x, y;
    int w, h;
} RectData;

typedef struct {
    int cx, cy;
    int radius;
} CircleData;

typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} TriData;

typedef struct {
    int id;
    ShapeType type;
    union {
        LineData line;
        RectData rect;
        CircleData circle;
        TriData triangle;
    } data;
} GraphicObject;

#define MAX_OBJECTS 100

typedef struct {
    GraphicObject objects[MAX_OBJECTS];
    int count;
    int next_id;
} ShapeList;

/**
 * Initializes the shape list structure.
 */
void init_shape_list(ShapeList *list);

/**
 * Add shape functions. Return the ID of the new shape, or -1 if the list is full.
 */
int add_line(ShapeList *list, int x1, int y1, int x2, int y2);
int add_rectangle(ShapeList *list, int x, int y, int w, int h);
int add_circle(ShapeList *list, int cx, int cy, int radius);
int add_triangle(ShapeList *list, int x1, int y1, int x2, int y2, int x3, int y3);

/**
 * Deletes a shape from the list by ID. Returns 1 if deleted, 0 if not found.
 */
int delete_shape(ShapeList *list, int id);

/**
 * Finds a shape by ID. Returns a pointer to it, or NULL if not found.
 */
GraphicObject* find_shape(ShapeList *list, int id);

/**
 * Clears the canvas and draws all active shapes in the list.
 */
void draw_shape_list(const ShapeList *list, Canvas *canvas);

#endif // SHAPES_H
