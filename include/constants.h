#ifndef CONSTANTS_H
#define CONSTANTS_H

// Window dimensions
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Game grid
#define GRID_SIZE 20
#define GRID_WIDTH (WINDOW_WIDTH / GRID_SIZE)
#define GRID_HEIGHT (WINDOW_HEIGHT / GRID_SIZE)

// Snake properties
#define MAX_SNAKE_LENGTH 100
#define INITIAL_SNAKE_LENGTH 3

// Game timing
#define GAME_SPEED 150  // milliseconds per frame

// Directions
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Colors (RGB values)
#define GAME_COLOR_BACKGROUND RGB(0, 0, 0)
#define GAME_COLOR_SNAKE RGB(0, 255, 0)
#define GAME_COLOR_FOOD RGB(255, 0, 0)
#define GAME_COLOR_TEXT RGB(255, 255, 255)

#endif // CONSTANTS_H