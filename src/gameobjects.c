#include "gameobjects.h"
#include <stdlib.h>
#include <time.h>

// Global game state
GameState g_game;

void init_snake(Snake* snake) {
    if (!snake) return;
    
    // Initialize snake in the center of the grid
    int center_x = GRID_WIDTH / 2;
    int center_y = GRID_HEIGHT / 2;
    
    snake->length = INITIAL_SNAKE_LENGTH;
    snake->direction = DIR_RIGHT;
    
    // Create initial snake segments (horizontal line)
    for (int i = 0; i < INITIAL_SNAKE_LENGTH; i++) {
        snake->segments[i].x = center_x - i;
        snake->segments[i].y = center_y;
    }
}

void init_game_state(GameState* game) {
    if (!game) return;
    
    // Initialize snake
    init_snake(&game->snake);
    
    // Generate initial food position
    game->food = generate_food_position(&game->snake);
    
    // Initialize game variables
    game->score = 0;
    game->game_over = 0;
    game->paused = 0;
    
    // Initialize graphics handles (will be set up later)
    game->window = NULL;
    game->hdc = NULL;
    game->back_buffer = NULL;
    game->back_bitmap = NULL;
    game->old_bitmap = NULL;
}

Point generate_food_position(const Snake* snake) {
    Point food;
    int valid_position;
    
    // Seed random number generator
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    
    do {
        valid_position = 1;
        
        // Generate random position within grid
        food.x = rand() % GRID_WIDTH;
        food.y = rand() % GRID_HEIGHT;
        
        // Check if food position conflicts with snake segments
        for (int i = 0; i < snake->length; i++) {
            if (food.x == snake->segments[i].x && food.y == snake->segments[i].y) {
                valid_position = 0;
                break;
            }
        }
    } while (!valid_position);
    
    return food;
}