#ifndef WINDOW_H
#define WINDOW_H

#include <windows.h>

// Window class name
#define WINDOW_CLASS_NAME "SnakeGameWindow"

// Function declarations
BOOL create_game_window(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void cleanup_window(void);

#endif // WINDOW_H