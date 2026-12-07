#ifndef CANVAS_H
#define CANVAS_H

#include "colors.h"

typedef struct Canvas{
    int width;
    int height;
    color_e **pixels;
} canvas;


typedef struct Rectangle{
    int top_left_x;
    int top_left_y;
    int bottom_right_x;
    int bottom_right_y;
    color_e color;
} rectangle;

canvas* canvas_init(int width, int height, color_e color);
void canvas_free(canvas* canvas);
void canvas_print(canvas* canvas);
canvas* canvas_fill(canvas* canvas, rectangle* rectangle);
canvas* canvas_load_from_file(char *file_name);

#endif