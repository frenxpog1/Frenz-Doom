#include "renderer.h"
#include "gameobjects.h"
#include "constants.h"
#include <stdio.h>
#include <string.h>

BOOL init_renderer(void) {
    if (!g_game.window) {
        return FALSE;
    }
    
    // Get device context for the window
    g_game.hdc = GetDC(g_game.window);
    if (!g_game.hdc) {
        return FALSE;
    }
    
    // Create back buffer for double buffering
    g_game.back_buffer = CreateCompatibleDC(g_game.hdc);
    if (!g_game.back_buffer) {
        ReleaseDC(g_game.window, g_game.hdc);
        g_game.hdc = NULL;
        return FALSE;
    }
    
    // Create bitmap for back buffer
    g_game.back_bitmap = CreateCompatibleBitmap(g_game.hdc, WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!g_game.back_bitmap) {
        DeleteDC(g_game.back_buffer);
        ReleaseDC(g_game.window, g_game.hdc);
        g_game.back_buffer = NULL;
        g_game.hdc = NULL;
        return FALSE;
    }
    
    // Select bitmap into back buffer and store old bitmap
    g_game.old_bitmap = (HBITMAP)SelectObject(g_game.back_buffer, g_game.back_bitmap);
    
    // Set up back buffer properties
    SetBkMode(g_game.back_buffer, TRANSPARENT);
    
    return TRUE;
}

void render_frame(void) {
    if (!g_game.back_buffer || !g_game.hdc) {
        return;
    }
    
    // Clear back buffer with background color
    HBRUSH bg_brush = CreateSolidBrush(GAME_COLOR_BACKGROUND);
    RECT client_rect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
    FillRect(g_game.back_buffer, &client_rect, bg_brush);
    DeleteObject(bg_brush);
    
    // Draw game objects
    draw_snake(&g_game.snake);
    draw_food(&g_game.food);
    draw_score(g_game.score);
    
    // Display game over or pause message if needed
    if (g_game.game_over) {
        draw_game_over_message();
    } else if (g_game.paused) {
        draw_pause_message();
    }
    
    // Copy back buffer to front buffer (swap buffers)
    BitBlt(g_game.hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, 
           g_game.back_buffer, 0, 0, SRCCOPY);
}

void draw_snake(const Snake* snake) {
    if (!snake || snake->length <= 0) return;
    
    // Draw all snake segments
    for (int i = 0; i < snake->length; i++) {
        // Make head slightly different color (brighter)
        COLORREF color = (i == 0) ? RGB(0, 255, 100) : GAME_COLOR_SNAKE;
        draw_rectangle(snake->segments[i].x, snake->segments[i].y, color);
    }
}

void draw_food(const Point* food) {
    if (!food) return;
    
    // Draw food as a filled circle (approximated with a rectangle for now)
    draw_rectangle(food->x, food->y, GAME_COLOR_FOOD);
    
    // Add a small border to make food more visible
    int pixel_x = food->x * GRID_SIZE;
    int pixel_y = food->y * GRID_SIZE;
    
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0)); // Yellow border
    HPEN old_pen = (HPEN)SelectObject(g_game.back_buffer, pen);
    
    Rectangle(g_game.back_buffer, pixel_x + 2, pixel_y + 2, 
              pixel_x + GRID_SIZE - 2, pixel_y + GRID_SIZE - 2);
    
    SelectObject(g_game.back_buffer, old_pen);
    DeleteObject(pen);
}

void draw_score(int score) {
    // TODO: Implement score drawing
    char score_text[32];
    sprintf(score_text, "Score: %d", score);
    draw_text(score_text, 10, 10, GAME_COLOR_TEXT);
}

void draw_game_over_message(void) {
    // TODO: Implement game over message
    draw_text("GAME OVER - Press SPACE to restart", WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2, GAME_COLOR_TEXT);
}

void draw_pause_message(void) {
    // TODO: Implement pause message
    draw_text("PAUSED - Press SPACE to continue", WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2, GAME_COLOR_TEXT);
}

void draw_rectangle(int grid_x, int grid_y, COLORREF color) {
    // Convert grid coordinates to pixel coordinates
    int pixel_x = grid_x * GRID_SIZE;
    int pixel_y = grid_y * GRID_SIZE;
    
    // Create brush and draw rectangle
    HBRUSH brush = CreateSolidBrush(color);
    RECT rect = {pixel_x, pixel_y, pixel_x + GRID_SIZE, pixel_y + GRID_SIZE};
    FillRect(g_game.back_buffer, &rect, brush);
    DeleteObject(brush);
}

void draw_text(const char* text, int x, int y, COLORREF color) {
    if (!text || !g_game.back_buffer) return;
    
    // Set text color
    SetTextColor(g_game.back_buffer, color);
    
    // Draw text
    TextOut(g_game.back_buffer, x, y, text, strlen(text));
}

void cleanup_renderer(void) {
    // Cleanup is handled in cleanup_window()
    // This function exists for consistency
}