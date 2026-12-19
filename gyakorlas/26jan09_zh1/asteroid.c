#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "asteroid.h"
#include "terminal_draw.h"

#define ASTEROID_INITIAL_CAPACITY 10
#define ASTEROID_CAPACITY_STEP 10
#define ASTEROID_SPAWN_PERCENT 40

Asteroids* init_asteroids(){
    Asteroids* as = malloc(sizeof(*as));

    if(as == NULL){
        return NULL;
    }

    as->count = 0;
    as->capacity = ASTEROID_INITIAL_CAPACITY;

    as->asteroids = malloc(as->capacity * sizeof(*as->asteroids));

    if(as->asteroids == NULL){
        free(as);
        return NULL;
    }

    return as;
}

void destroy_asteroids(Asteroids** as){
    if(as == NULL || *as == NULL){
        return;
    }
    
    free((*as)->asteroids);
    free(*as);
    *as = NULL;
}

Asteroids* move_draw_asteroids(Asteroids* as, int height)
{
    if (as == NULL) {
        return NULL;
    }

    for (int i = 0; i < as->count; i++) {
        Asteroid* a = &as->asteroids[i];

        if (a->speed == 0) {
            continue; 
        }

        a->y += a->speed;

        if (a->y >= height) {
            a->speed = 0;
            continue;
        }

        draw_char(a->x, a->y, a->c, WHITE);
    }

    return as;
}

Asteroids* update_asteroids(Asteroids* as, int width, int height){
    if(as == NULL || width <= 0 || height <= 0){
        return NULL;
    }

    move_draw_asteroids(as, height);

    if(rand() % 100 >= ASTEROID_SPAWN_PERCENT){
        return as;
    }

    int slot = -1;
    for(int i = 0; i < as->count; i++){
        if(as->asteroids[i].speed == 0){
            slot = i;
            break;
        }
    }

    bool needs_new_slot = (slot == -1);
    int append = needs_new_slot;
    if(append){
        if(as->count == as->capacity){
            int new_capacity = as->capacity + ASTEROID_CAPACITY_STEP;
            Asteroid* new_asteroids =
                realloc(as->asteroids, new_capacity * sizeof(*as->asteroids));

            if(new_asteroids == NULL){
                fprintf(stderr, "Az aszteroidatomb bovitse nem sikerult.\n");
                return NULL;
            }

            as->asteroids = new_asteroids;
            as->capacity = new_capacity;
        }

        slot = as->count;
    }

    char c = '0';
    as->asteroids[slot] = (Asteroid){
        .x = rand() % width,
        .y = 0,
        .speed = 1,
        .c = c
    };

    if(append){
        as->count++;
    }

    return as;
}