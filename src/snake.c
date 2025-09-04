#include "snake.h"
#include "gameobjects.h"
#include "constants.h"

void move_snake(Snake* snake) {
    if (!snake || snake->length <= 0) return;
    
    // Calculate new head position based on direction
    Point new_head = snake->segments[0];
    
    switch (snake->direction) {
        case DIR_UP:
            new_head.y--;
            break;
        case DIR_DOWN:
            new_head.y++;
            break;
        case DIR_LEFT:
            new_head.x--;
            break;
        case DIR_RIGHT:
            new_head.x++;
            break;
    }
    
    // Check boundaries
    if (new_head.x < 0 || new_head.x >= GRID_WIDTH ||
        new_head.y < 0 || new_head.y >= GRID_HEIGHT) {
        g_game.game_over = 1;
        return;
    }
    
    // Check self-collision
    for (int i = 0; i < snake->length; i++) {
        if (new_head.x == snake->segments[i].x && 
            new_head.y == snake->segments[i].y) {
            g_game.game_over = 1;
            return;
        }
    }
    
    // Move snake segments (shift all segments back)
    for (int i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }
    
    // Set new head position
    snake->segments[0] = new_head;
}

void grow_snake(Snake* snake) {
    if (!snake || snake->length >= MAX_SNAKE_LENGTH) return;
    
    // Add new segment at the tail
    // The new segment will be at the same position as the current tail
    // It will be moved to the correct position on the next move
    snake->segments[snake->length] = snake->segments[snake->length - 1];
    snake->length++;
}

BOOL check_food_collision(const Snake* snake, const Point* food) {
    if (!snake || !food || snake->length <= 0) return FALSE;
    
    // Check if snake head collides with food
    return (snake->segments[0].x == food->x && 
            snake->segments[0].y == food->y);
}