#include <windows.h>
#include <stdio.h>
#include "gameobjects.h"
#include "window.h"
#include "game.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Initialize game
    if (!init_game()) {
        MessageBox(NULL, "Failed to initialize game", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    // Create game window
    if (!create_game_window(hInstance, nCmdShow)) {
        MessageBox(NULL, "Failed to create game window", "Error", MB_OK | MB_ICONERROR);
        cleanup_game();
        return 1;
    }
    
    // Start game loop
    game_loop();
    
    // Cleanup
    cleanup_game();
    cleanup_window();
    
    return 0;
}