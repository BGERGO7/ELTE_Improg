#ifndef ASTEROID_H
#define ASTEROID_H

typedef struct Asteroid
{
    int x;
    int y;
    int speed;
    char c;
} Asteroid;

typedef struct Asteroids
{
    Asteroid* asteroids;
    int count;
    int capacity;
} Asteroids;

Asteroids* init_asteroids();
void destroy_asteroids(Asteroids** as);
Asteroids* move_draw_asteroids(Asteroids* as, int height);
Asteroids* update_asteroids(Asteroids* as, int width, int height);

#endif