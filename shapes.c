#include <stdio.h>
#include "shapes.h"

void init_shape_list(ShapeList *list) {
    if (!list) return;
    list->count = 0;
    list->next_id = 1;
}

int add_line(ShapeList *list, int x1, int y1, int x2, int y2) {
    if (!list || list->count >= MAX_OBJECTS) return -1;
    
    int id = list->next_id++;
    GraphicObject *obj = &list->objects[list->count++];
    obj->id = id;
    obj->type = SHAPE_LINE;
    obj->data.line.x1 = x1;
    obj->data.line.y1 = y1;
    obj->data.line.x2 = x2;
    obj->data.line.y2 = y2;
    
    return id;
}

int add_rectangle(ShapeList *list, int x, int y, int w, int h) {
    if (!list || list->count >= MAX_OBJECTS) return -1;
    
    int id = list->next_id++;
    GraphicObject *obj = &list->objects[list->count++];
    obj->id = id;
    obj->type = SHAPE_RECTANGLE;
    obj->data.rect.x = x;
    obj->data.rect.y = y;
    obj->data.rect.w = w;
    obj->data.rect.h = h;
    
    return id;
}

int add_circle(ShapeList *list, int cx, int cy, int radius) {
    if (!list || list->count >= MAX_OBJECTS) return -1;
    
    int id = list->next_id++;
    GraphicObject *obj = &list->objects[list->count++];
    obj->id = id;
    obj->type = SHAPE_CIRCLE;
    obj->data.circle.cx = cx;
    obj->data.circle.cy = cy;
    obj->data.circle.radius = radius;
    
    return id;
}

int add_triangle(ShapeList *list, int x1, int y1, int x2, int y2, int x3, int y3) {
    if (!list || list->count >= MAX_OBJECTS) return -1;
    
    int id = list->next_id++;
    GraphicObject *obj = &list->objects[list->count++];
    obj->id = id;
    obj->type = SHAPE_TRIANGLE;
    obj->data.triangle.x1 = x1;
    obj->data.triangle.y1 = y1;
    obj->data.triangle.x2 = x2;
    obj->data.triangle.y2 = y2;
    obj->data.triangle.x3 = x3;
    obj->data.triangle.y3 = y3;
    
    return id;
}

int delete_shape(ShapeList *list, int id) {
    if (!list) return 0;
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->objects[i].id == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return 0; // Not found
    
    // Shift remaining elements left
    for (int i = index; i < list->count - 1; i++) {
        list->objects[i] = list->objects[i + 1];
    }
    list->count--;
    
    return 1;
}

GraphicObject* find_shape(ShapeList *list, int id) {
    if (!list) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->objects[i].id == id) {
            return &list->objects[i];
        }
    }
    
    return NULL;
}

void draw_shape_list(const ShapeList *list, Canvas *canvas) {
    if (!list || !canvas) return;
    
    // Clear canvas to '_' first
    clear_canvas(canvas);
    
    // Draw all active shapes on top of canvas
    for (int i = 0; i < list->count; i++) {
        const GraphicObject *obj = &list->objects[i];
        switch (obj->type) {
            case SHAPE_LINE:
                draw_line(canvas, obj->data.line.x1, obj->data.line.y1, obj->data.line.x2, obj->data.line.y2, '*');
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(canvas, obj->data.rect.x, obj->data.rect.y, obj->data.rect.w, obj->data.rect.h, '*');
                break;
            case SHAPE_CIRCLE:
                draw_circle(canvas, obj->data.circle.cx, obj->data.circle.cy, obj->data.circle.radius, '*');
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(canvas, obj->data.triangle.x1, obj->data.triangle.y1, obj->data.triangle.x2, obj->data.triangle.y2, obj->data.triangle.x3, obj->data.triangle.y3, '*');
                break;
        }
    }
}
