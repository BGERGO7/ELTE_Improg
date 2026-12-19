#include "falcon.h"
#include "terminal_draw.h"
#include "keyboard_listener.h"
#include "asteroid.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>


void draw_mfalcon(Ship * falcon)
{
    char thrust = (rand() % 2 == 0 ) ? 94 : 'A';
    Color thrustcolor = (rand() % 2 == 0 ) ? YELLOW : RED;

    draw_char(falcon->position.x + 1, falcon->position.y - 4, '/', BLUE);
    draw_char(falcon->position.x + 2, falcon->position.y - 4, 'H', BLUE);
    draw_char(falcon->position.x + 3, falcon->position.y - 4, '\\', BLUE);

    draw_char(falcon->position.x + 2, falcon->position.y - 3, 'O', BLUE);

    draw_char(falcon->position.x, falcon->position.y - 3, '/', BLUE);
    draw_char(falcon->position.x + 4, falcon->position.y - 3, '\\', BLUE);

    draw_char(falcon->position.x, falcon->position.y - 2, '\\', BLUE);
    draw_char(falcon->position.x + 4, falcon->position.y - 2, '/', BLUE);
    draw_char(falcon->position.x + 1, falcon->position.y - 2, '_', BLUE);
    draw_char(falcon->position.x + 2, falcon->position.y - 2, '_', BLUE);
    draw_char(falcon->position.x + 3, falcon->position.y - 2, '_', BLUE);

    draw_char(falcon->position.x + 1, falcon->position.y - 1, thrust, thrustcolor);
    draw_char(falcon->position.x + 3, falcon->position.y - 1, thrust, thrustcolor);
}

int move_ship(int x, Action* a, int width){

    if(*a == MoveLeft){
        
        if(x < 1){
            return 0;
        }else{
            return -1;
        }
    }else if(*a == MoveRight){
        if(x > width - 6){
            return 0;
        }else{
            return 1;
        }
        
    }

    return 0;
    
}

int check_collision(Ship* falcon, Asteroids* as){
    if(falcon == NULL || as == NULL){
        return 0;
    }

    int left = falcon->position.x;
    int right = left + 4;
    int top = falcon->position.y - 4;
    int bottom = falcon->position.y;

    for(int i = 0; i < as->count; i++){
        Asteroid* asteroid = &as->asteroids[i];
        if(asteroid->speed == 0){
            continue;
        }

        if(asteroid->x >= left && asteroid->x <= right &&
           asteroid->y >= top && asteroid->y <= bottom){
            return 1;
        }
    }

    return 0;
    
}

int main(void){
    
    srand(time(NULL));
    Action* action = malloc(sizeof(Action));
    if(action == NULL){
        return -1;
    }
    
    int width;
    int height;

    get_screen_size(&width, &height);

    Ship s = {{width/2, height}};
    *action = None;

    Asteroids* asteroids = init_asteroids();
    if (asteroids == NULL) {
        fprintf(stderr, "Az aszteroidak inicializalasa nem sikerult.\n");
        free(action);
        return 1;
    }

    start_keyboard_listener_async(action);
    while (1) {
        Action pressed = *action;

        if (pressed == QUIT) {
            break;
        }

        clear_screen();

        if (pressed == MoveLeft || pressed == MoveRight) {
            s.position.x += move_ship(s.position.x, &pressed, width);
        }

        if (pressed != None) {
            *action = None;
        }

        Asteroids* updated = update_asteroids(asteroids, width, height);
        if (updated != NULL) {
            asteroids = updated;
        }

        draw_mfalcon(&s);

        if (check_collision(&s, asteroids)) {
            break;
        }

        sleep_ms(20);
    }

    destroy_asteroids(&asteroids);
    free(action);
        
    return 0;
    
}
