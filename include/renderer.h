#ifndef RENDERER_H
#define RENDERER_H

#include <windows.h>
#include "gameobjects.h"

// Function declarations
BOOL init_renderer(void);
void render_frame(void);
void cleanup_renderer(void);

// Drawing functions
void draw_snake(const Snake* snake);
void draw_food(const Point* food);
void draw_score(int score);
void draw_game_over_message(void);
void draw_pause_message(void);

// Utility functions
void draw_rectangle(int grid_x, int grid_y, COLORREF color);
void draw_text(const char* text, int x, int y, COLORREF color);

#endif // RENDERER_H