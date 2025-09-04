#include "input.h"
#include "gameobjects.h"
#include "constants.h"
#include "game.h"

void process_input(WPARAM key) {
    // Convert Windows virtual key codes to our game actions
    switch (key) {
        case VK_UP:
        case 'W':
            handle_key_press(DIR_UP);
            break;
        case VK_DOWN:
        case 'S':
            handle_key_press(DIR_DOWN);
            break;
        case VK_LEFT:
        case 'A':
            handle_key_press(DIR_LEFT);
            break;
        case VK_RIGHT:
        case 'D':
            handle_key_press(DIR_RIGHT);
            break;
        case VK_SPACE:
        case VK_RETURN:
            // Primary game action (restart if game over, unpause if paused)
            if (g_game.game_over) {
                reset_game();
            } else if (g_game.paused) {
                g_game.paused = 0;
            }
            break;
        case VK_ESCAPE:
            // Pause/unpause game
            if (!g_game.game_over) {
                g_game.paused = !g_game.paused;
            }
            break;
    }
}

void handle_key_press(int direction) {
    // Ignore input if game is over or paused
    if (g_game.game_over || g_game.paused) {
        return;
    }
    
    // Prevent snake from reversing into itself
    int current_dir = g_game.snake.direction;
    if ((current_dir == DIR_UP && direction == DIR_DOWN) ||
        (current_dir == DIR_DOWN && direction == DIR_UP) ||
        (current_dir == DIR_LEFT && direction == DIR_RIGHT) ||
        (current_dir == DIR_RIGHT && direction == DIR_LEFT)) {
        return; // Invalid move
    }
    
    // Set new direction
    g_game.snake.direction = direction;
}