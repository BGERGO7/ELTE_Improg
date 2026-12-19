#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"

#define BUFFER 64

color_e color_converter(char* color_s){
    if(color_s == NULL){
        fprintf(stderr, "Hianyzik a hatterszin neve\n");
        return COLOR_WHITE;
    }

    if (strcmp(color_s, "black") == 0) {
        return COLOR_BLACK;
    } else if (strcmp(color_s, "blue") == 0) {
        return COLOR_BLUE;
    } else if (strcmp(color_s, "red") == 0) {
        return COLOR_RED;
    } else if (strcmp(color_s, "magenta") == 0) {
        return COLOR_MAGENTA;
    } else if (strcmp(color_s, "green") == 0) {
        return COLOR_GREEN;
    } else if (strcmp(color_s, "cyan") == 0) {
        return COLOR_CYAN;
    } else if (strcmp(color_s, "yellow") == 0) {
        return COLOR_YELLOW;
    } else if (strcmp(color_s, "white") == 0) {
        return COLOR_WHITE;
    }

    fprintf(stderr, "Ismeretlen hatterszin: %s\n", color_s);
    return COLOR_WHITE;
}

canvas* canvas_init(int width, int height, color_e color){
    canvas* canvas = malloc(sizeof(*canvas));

    if(canvas == NULL){
        //error
        return NULL;
    }
    canvas->width = width;
    canvas->height = height;
    canvas->pixels = malloc(height * sizeof(*canvas->pixels));

    if(canvas->pixels == NULL){
        free(canvas);
        return NULL;
    }

    for (int y = 0; y < height; y++)
    {
        canvas->pixels[y] = malloc(width * sizeof(*canvas->pixels[y]));
        if(canvas->pixels[y] == NULL){
            for(int i = 0; i < y; i++){
                free(canvas->pixels[i]);
            }
            free(canvas->pixels);
            free(canvas);
            // HIBAUZENET
            return NULL;
        }

        for (int x = 0; x < width; x++)
        {
            canvas->pixels[y][x] = color;
        }
    }

    return canvas;
    
}

void canvas_print(canvas* c){
    terminal_clear();
    for (int y = 0; y < c->height; y++)
    {
        for (int x = 0; x < c->width; x++)
        {
            print_in_color(c->pixels[y][x]);
        }
        printf("\n");
        
    }
    
}

canvas* canvas_fill(canvas* c, rectangle* r){
    if(c == NULL || r == NULL){
        //hiba
        return NULL;
    }

    for (int y = 0; y < c->height; y++)
    {
        for (int x = 0; x < c->width; x++)
        {
            if(x >= r->top_x && y >= r->top_y && x <= r->bottom_x && y <= r->bottom_y){
                c->pixels[y][x] = r->color;
            }
        }
        
    }

    return c;
    
}

canvas* canvas_load_from_file(char* fn){
    FILE* fp = fopen(fn, "r");
    if(fp == NULL){
        fprintf(stderr, "Fajl megnyitasa nem sikerult: %s\n", fn);
        return NULL;
    }

    int width;
    int height;
    char color_name[BUFFER];
    if(fscanf(fp, "%d %d %s", &width, &height, color_name) != 3){
        fprintf(stderr,"Hiba: az elso sor nem tartalmaz 3 erteket!\n");
        fclose(fp);
        return NULL;
    }

    color_e color = color_converter(color_name);

    canvas* c = canvas_init(width, height, color);
    if(c == NULL){
        fprintf(stderr, "HIba a canvas letrehozasakor\n");
        fclose(fp);
        return NULL;
    }

    int x1, x2, y1, y2;
    while (fscanf(fp, "%d %d %d %d %s", &x1, &y1, &x2, &y2, color_name) == 5) {
        rectangle r = {
            .top_x = x1,
            .top_y = y1,
            .bottom_x = x2,
            .bottom_y = y2,
            .color = color_converter(color_name)
        };
        canvas_fill(c, &r);
    }

    fclose(fp);
    

    return c;
}

int main(int argc, char* argv[]){
    
    if(argc == 2){
        canvas* c = canvas_load_from_file(argv[1]);

        if(c == NULL){
            //hiba
            return 1;
        }
        canvas_print(c);

        for (int y = 0; y < c->height; y++)
        {
            free(c->pixels[y]);   
        }
        free(c->pixels);
        free(c);
    }else if(argc == 4){
        int width = atoi(argv[1]);
        int height = atoi(argv[2]);
        color_e color = color_converter(argv[3]);
        canvas* c = canvas_init(width, height, color);

        if(c == NULL){
            //hiba
            return 1;
        }
        canvas_print(c);

        for (int y = 0; y < c->height; y++)
        {
            free(c->pixels[y]);   
        }
        free(c->pixels);
        free(c);
    }else{
        fprintf(stderr,"Tul keves vagy sok argumentum! Hasznalat: ./canvas.out SZELESSEG MAGASSAG SZIN vagy ./canvas.out FILE_NEV\n");
        return 1;
    }
    return 0;
}
