#include "game.h"
#include "gameobjects.h"
#include "renderer.h"
#include "snake.h"
#include <windows.h>

BOOL init_game(void) {
    // Initialize game state
    init_game_state(&g_game);
    return TRUE;
}

void cleanup_game(void) {
    // Cleanup renderer resources
    cleanup_renderer();
}

void game_loop(void) {
    MSG msg;
    DWORD last_update = GetTickCount();
    
    // Initialize renderer after window is created
    if (!init_renderer()) {
        MessageBox(NULL, "Failed to initialize renderer", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    // Main game loop
    while (TRUE) {
        // Process Windows messages
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        
        // Update game logic at fixed intervals
        DWORD current_time = GetTickCount();
        if (current_time - last_update >= GAME_SPEED) {
            if (!g_game.paused && !g_game.game_over) {
                update_game();
            }
            last_update = current_time;
        }
        
        // Render frame
        render_frame();
        
        // Small sleep to prevent 100% CPU usage
        Sleep(1);
    }
}

void update_game(void) {
    if (g_game.game_over || g_game.paused) return;
    
    // Move snake
    move_snake(&g_game.snake);
    
    // Check if game over (handled in move_snake)
    if (g_game.game_over) return;
    
    // Check food collision
    if (check_food_collision(&g_game.snake, &g_game.food)) {
        // Grow snake
        grow_snake(&g_game.snake);
        
        // Increase score
        g_game.score += 10;
        
        // Generate new food
        g_game.food = generate_food_position(&g_game.snake);
    }
}

void render_game(void) {
    // This function is called by render_frame()
    // Actual rendering is handled in renderer.c
}

void reset_game(void) {
    // Reset game to initial state
    init_game_state(&g_game);
}