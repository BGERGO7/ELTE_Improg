#ifndef CANVAS_H
#define CANVAS_H

#include "colors.h"

typedef struct Canvas{
    color_e** pixels;
    int width;
    int height;
} canvas;

typedef struct Rectangle{
    int top_x;
    int top_y;
    int bottom_x;
    int bottom_y;
    color_e color;
} rectangle;

canvas* canvas_init(int width, int height, color_e color);
void canvas_print(canvas* c);
color_e color_converter(char* color_s);
canvas* canvas_fill(canvas* c, rectangle* r);

#endif