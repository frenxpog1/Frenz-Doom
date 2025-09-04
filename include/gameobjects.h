#ifndef GAMEOBJECTS_H
#define GAMEOBJECTS_H

#include <windows.h>
#include "constants.h"

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point segments[MAX_SNAKE_LENGTH];
    int length;
    int direction;
} Snake;

typedef struct {
    Snake snake;
    Point food;
    int score;
    int game_over;
    int paused;
    HWND window;
    HDC hdc;
    HDC back_buffer;
    HBITMAP back_bitmap;
    HBITMAP old_bitmap;
} GameState;

// Global game state
extern GameState g_game;

// Function declarations
void init_snake(Snake* snake);
void init_game_state(GameState* game);
Point generate_food_position(const Snake* snake);

#endif // GAMEOBJECTS_H