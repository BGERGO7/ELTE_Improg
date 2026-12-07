#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"

#define BUFFER256 256

static char *next_token(char **text)
{
    while (isspace((unsigned char)**text)) {
        (*text)++;
    }

    if (**text == '\0') {
        return NULL;
    }

    char *token = *text;
    while (**text != '\0' && !isspace((unsigned char)**text)) {
        (*text)++;
    }

    if (**text != '\0') {
        **text = '\0';
        (*text)++;
    }

    return token;
}

color_e color_converter(const char *name)
{
    if (name == NULL) {
        fprintf(stderr, "Hianyzik a hatterszin neve\n");
        exit(EXIT_FAILURE);
    }

    if (strcmp(name, "black") == 0) {
        return COLOR_BLACK;
    } else if (strcmp(name, "blue") == 0) {
        return COLOR_BLUE;
    } else if (strcmp(name, "red") == 0) {
        return COLOR_RED;
    } else if (strcmp(name, "magenta") == 0) {
        return COLOR_MAGENTA;
    } else if (strcmp(name, "green") == 0) {
        return COLOR_GREEN;
    } else if (strcmp(name, "cyan") == 0) {
        return COLOR_CYAN;
    } else if (strcmp(name, "yellow") == 0) {
        return COLOR_YELLOW;
    } else if (strcmp(name, "white") == 0) {
        return COLOR_WHITE;
    }

    fprintf(stderr, "Ismeretlen hatterszin: %s\n", name);
    return BACKGROUND_COLOR_DEFAULT;
}

canvas* canvas_init(int width, int height, color_e color){
    if(width <= 0 || height <= 0){
        printf("A magassag es szelesseg nem lehet negativ");
        return NULL;
    }

    canvas *c = malloc(sizeof *c);
    if (c == NULL) {
        return NULL;
    }

    c->width = width;
    c->height = height;
    c->pixels = malloc(height * sizeof(*c->pixels));
    if(c->pixels == NULL){
        free(c);
        // HIBAUZENET
        return NULL;
    }

    for(int y = 0; y < height; y++){
        c->pixels[y] = malloc(width * sizeof(*c->pixels[y]));
        if(c->pixels[y] == NULL){
            for(int i = 0; i < y; i++){
                free(c->pixels[i]);
            }
            free(c->pixels);
            free(c);
            // HIBAUZENET
            return NULL;
        }

        for (int x = 0; x < width; x++)
        {
            c->pixels[y][x] = color;
        }
        
    }

    return c;

}

void canvas_free(canvas* canvas){
    
    if (canvas == NULL) {
        // HIBAUZENET
        return;
    }

    for (int y = 0; y < canvas->height; y++) {
        free(canvas->pixels[y]);
    }

    free(canvas->pixels);
    free(canvas);
    
}

void canvas_print(canvas* canvas){
    if(canvas == NULL){
        // HIBAUZENET
        terminal_clear();
        return;
    }

    for (int y = 0; y < canvas->height; y++)
    {
        for (int x = 0; x < canvas->width; x++)
        {
            print_in_color(canvas->pixels[y][x]);
            
        }
        printf("\n");  
    }
}

canvas* canvas_fill(canvas* canvas, rectangle* rectangle){


    if(canvas == NULL || rectangle == NULL){
        // HIBAUZENET
        return NULL;
    }

    for (int y = 0; y < canvas->height; y++)
    {
        for (int x = 0; x < canvas->width; x++)
        {
            if((x>=rectangle->top_left_x && x <= rectangle->bottom_right_x ) && (y>= rectangle->top_left_y && y <= rectangle->bottom_right_y)){
                canvas->pixels[y][x] = rectangle->color;
            }
        }
        
    }

    return canvas;
    

}

canvas* canvas_load_from_file(char *file_name){
    FILE* fin = fopen(file_name, "r");

    if(fin == NULL){
        printf("Az allomany nem letezik!\n");
        return NULL;
    }

    char line[BUFFER256];
    while (fgets(line, BUFFER256, fin))
    {
        
    }
    

    fclose(fin);
}

int main (int argc, char *argv[]){
    canvas *c;
    if (argc == 2) {
        c = canvas_load_from_file(argv[1]);
    } else if (argc == 4) {
        int width = atoi(argv[1]);
        int height = atoi(argv[2]);
        color_e color = color_converter(argv[3]);
        c = canvas_init(width, height, color);
    } else {
        fprintf(stderr, "Hasznalat: ./canvas FILENAME vagy ./canvas WIDTH HEIGHT COLOR\n");
        return 1;
    }

    if (c == NULL) {
        return 1;
    }

    canvas_print(c);

    canvas_free(c);

    return 0;
}