#include "window.h"
#include "gameobjects.h"
#include "input.h"

BOOL create_game_window(HINSTANCE hInstance, int nCmdShow) {
    WNDCLASSEX wc;
    
    // Register window class
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = WINDOW_CLASS_NAME;
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    
    if (!RegisterClassEx(&wc)) {
        return FALSE;
    }
    
    // Calculate window size to account for borders and title bar
    RECT rect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    
    int window_width = rect.right - rect.left;
    int window_height = rect.bottom - rect.top;
    
    // Create window
    g_game.window = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        WINDOW_CLASS_NAME,
        "Snake Game",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, // Fixed size window
        CW_USEDEFAULT, CW_USEDEFAULT,
        window_width, window_height,
        NULL, NULL, hInstance, NULL
    );
    
    if (!g_game.window) {
        return FALSE;
    }
    
    // Show and update window
    ShowWindow(g_game.window, nCmdShow);
    UpdateWindow(g_game.window);
    
    return TRUE;
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            // Window created successfully
            return 0;
            
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            // Painting will be handled by the game renderer
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        case WM_KEYDOWN:
            // Handle keyboard input
            process_input(wParam);
            return 0;
            
        case WM_ACTIVATE:
            // Handle window focus changes
            if (LOWORD(wParam) == WA_INACTIVE) {
                // Window lost focus - pause game if running
                if (!g_game.game_over) {
                    g_game.paused = 1;
                }
            }
            return 0;
            
        case WM_KILLFOCUS:
            // Window lost keyboard focus - pause game
            if (!g_game.game_over) {
                g_game.paused = 1;
            }
            return 0;
            
        case WM_SETFOCUS:
            // Window gained keyboard focus - can resume if not game over
            // Note: We don't auto-resume, player must press a key
            return 0;
            
        case WM_CLOSE:
            // User clicked close button
            DestroyWindow(hwnd);
            return 0;
            
        case WM_DESTROY:
            // Window is being destroyed
            PostQuitMessage(0);
            return 0;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

void cleanup_window(void) {
    // Clean up graphics resources first
    if (g_game.back_bitmap && g_game.back_buffer) {
        SelectObject(g_game.back_buffer, g_game.old_bitmap);
        DeleteObject(g_game.back_bitmap);
        g_game.back_bitmap = NULL;
        g_game.old_bitmap = NULL;
    }
    
    if (g_game.back_buffer) {
        DeleteDC(g_game.back_buffer);
        g_game.back_buffer = NULL;
    }
    
    if (g_game.hdc) {
        ReleaseDC(g_game.window, g_game.hdc);
        g_game.hdc = NULL;
    }
    
    // Destroy window
    if (g_game.window) {
        DestroyWindow(g_game.window);
        g_game.window = NULL;
    }
    
    // Unregister window class
    UnregisterClass(WINDOW_CLASS_NAME, GetModuleHandle(NULL));
}