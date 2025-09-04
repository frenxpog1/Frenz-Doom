// Windows video interface for DOOM
// Replaces X11-based i_video.c

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#include "doomstat.h"
#include "i_system.h"
#include "v_video.h"
#include "m_argv.h"
#include "d_main.h"
#include "doomdef.h"

// Window and graphics handles
static HWND g_hWnd = NULL;
static HDC g_hDC = NULL;
static HDC g_hMemDC = NULL;
static HBITMAP g_hBitmap = NULL;
static HBITMAP g_hOldBitmap = NULL;
static BITMAPINFO g_bmi;
static byte* g_screen_buffer = NULL;

// DOOM screen dimensions
#define DOOM_WIDTH 320
#define DOOM_HEIGHT 200
#define WINDOW_SCALE 2  // Scale up for modern displays

// The screen buffer that DOOM renders to (defined in v_video.c)
extern byte* screens[5];
extern int dirtybox[4];

// Window procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_CLOSE:
            I_Quit();
            return 0;
            
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
            // Handle keyboard input (will implement later)
            return 0;
            
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            // Painting handled by I_FinishUpdate
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

// First I_ShutdownGraphics function removed - duplicate

void I_InitGraphics(void)
{
    WNDCLASS wc;
    RECT rect;
    int window_width, window_height;
    
    // Register window class
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "DOOMWindow";
    
    if (!RegisterClass(&wc))
    {
        I_Error("Failed to register window class");
    }
    
    // Calculate window size
    rect.left = 0;
    rect.top = 0;
    rect.right = DOOM_WIDTH * WINDOW_SCALE;
    rect.bottom = DOOM_HEIGHT * WINDOW_SCALE;
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, FALSE);
    
    window_width = rect.right - rect.left;
    window_height = rect.bottom - rect.top;
    
    // Create window
    g_hWnd = CreateWindow(
        "DOOMWindow",
        "DOOM",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        window_width, window_height,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );
    
    if (!g_hWnd)
    {
        I_Error("Failed to create window");
    }
    
    // Get device context
    g_hDC = GetDC(g_hWnd);
    if (!g_hDC)
    {
        I_Error("Failed to get device context");
    }
    
    // Create memory DC for double buffering
    g_hMemDC = CreateCompatibleDC(g_hDC);
    if (!g_hMemDC)
    {
        I_Error("Failed to create memory DC");
    }
    
    // Set up bitmap info for DIB
    memset(&g_bmi, 0, sizeof(g_bmi));
    g_bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    g_bmi.bmiHeader.biWidth = DOOM_WIDTH;
    g_bmi.bmiHeader.biHeight = -DOOM_HEIGHT; // Negative for top-down
    g_bmi.bmiHeader.biPlanes = 1;
    g_bmi.bmiHeader.biBitCount = 8; // 8-bit palettized
    g_bmi.bmiHeader.biCompression = BI_RGB;
    
    // Create DIB section
    g_hBitmap = CreateDIBSection(g_hDC, &g_bmi, DIB_RGB_COLORS, 
                                (void**)&g_screen_buffer, NULL, 0);
    if (!g_hBitmap || !g_screen_buffer)
    {
        I_Error("Failed to create DIB section");
    }
    
    g_hOldBitmap = (HBITMAP)SelectObject(g_hMemDC, g_hBitmap);
    
    // Set up DOOM screen pointers
    screens[0] = g_screen_buffer;
    
    // Show window
    ShowWindow(g_hWnd, SW_SHOW);
    UpdateWindow(g_hWnd);
    
    printf("I_InitGraphics: Graphics initialized\n");
}

void I_StartFrame(void)
{
    // Nothing to do here
}

void I_StartTic(void)
{
    MSG msg;
    
    // Process Windows messages
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            I_Quit();
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void I_FinishUpdate(void)
{
    // Copy the DOOM screen buffer to the window
    StretchBlt(g_hDC, 0, 0, 
               DOOM_WIDTH * WINDOW_SCALE, DOOM_HEIGHT * WINDOW_SCALE,
               g_hMemDC, 0, 0, DOOM_WIDTH, DOOM_HEIGHT, SRCCOPY);
}

void I_ReadScreen(byte* scr)
{
    memcpy(scr, screens[0], DOOM_WIDTH * DOOM_HEIGHT);
}

void I_SetPalette(byte* palette)
{
    LOGPALETTE* logpal;
    HPALETTE hpal;
    int i;
    
    // Create logical palette from DOOM palette
    logpal = (LOGPALETTE*)malloc(sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    logpal->palVersion = 0x300;
    logpal->palNumEntries = 256;
    
    for (i = 0; i < 256; i++)
    {
        logpal->palPalEntry[i].peRed = palette[i * 3];
        logpal->palPalEntry[i].peGreen = palette[i * 3 + 1];
        logpal->palPalEntry[i].peBlue = palette[i * 3 + 2];
        logpal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
    }
    
    hpal = CreatePalette(logpal);
    if (hpal)
    {
        SelectPalette(g_hDC, hpal, FALSE);
        RealizePalette(g_hDC);
        SelectPalette(g_hMemDC, hpal, FALSE);
        RealizePalette(g_hMemDC);
    }
    
    free(logpal);
}

// Additional functions required by DOOM engine
void I_UpdateNoBlit(void)
{
    // This function is called when we want to update the screen buffer
    // but not actually blit to the display yet
    // For Windows, we don't need to do anything special here
}

void I_SubmitSound(void)
{
    // This function is called to submit sound data
    // For our simple Windows implementation, we don't need to do anything
}

void I_SetChannels(void)
{
    // This function is called to set up sound channels
    // For our simple Windows implementation, we don't need to do anything
}

void I_ShutdownGraphics(void)
{
    if (g_hOldBitmap)
    {
        SelectObject(g_hMemDC, g_hOldBitmap);
        g_hOldBitmap = NULL;
    }
    
    if (g_hBitmap)
    {
        DeleteObject(g_hBitmap);
        g_hBitmap = NULL;
    }
    
    if (g_hMemDC)
    {
        DeleteDC(g_hMemDC);
        g_hMemDC = NULL;
    }
    
    if (g_hDC)
    {
        ReleaseDC(g_hWnd, g_hDC);
        g_hDC = NULL;
    }
    
    if (g_hWnd)
    {
        DestroyWindow(g_hWnd);
        g_hWnd = NULL;
    }
    
    printf("I_ShutdownGraphics: Graphics shutdown complete\n");
}