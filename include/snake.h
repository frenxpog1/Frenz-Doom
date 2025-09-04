#ifndef SNAKE_H
#define SNAKE_H

#include <windows.h>
#include "gameobjects.h"

// Function declarations
void move_snake(Snake* snake);
void grow_snake(Snake* snake);
BOOL check_food_collision(const Snake* snake, const Point* food);

#endif // SNAKE_H