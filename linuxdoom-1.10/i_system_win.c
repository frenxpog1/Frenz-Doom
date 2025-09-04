// Windows system interface for DOOM
// Replaces Linux-specific i_system.c

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>

#include "win_compat.h"
#include "doomdef.h"
#include "m_misc.h"
#include "i_video.h"
#include "i_sound.h"
#include "d_net.h"
#include "g_game.h"

// Forward declarations for Windows-specific functions
void I_InitGraphics(void);
void I_ShutdownGraphics(void);
void I_InitSound(void);
void I_ShutdownSound(void);
void I_InitMusic(void);
void I_ShutdownMusic(void);

#ifdef __GNUC__
#include <unistd.h>
#endif

int mb_used = 6;

void I_Tactile(int on, int off, int total)
{
    // Windows doesn't have tactile feedback by default
    // Could implement with force feedback devices later
}

ticcmd_t emptycmd;
ticcmd_t* I_BaseTiccmd(void)
{
    return &emptycmd;
}

int I_GetHeapSize(void)
{
    return mb_used*1024*1024;
}

byte* I_ZoneBase(int* size)
{
    *size = mb_used*1024*1024;
    return (byte*)malloc(*size);
}

// Returns time in 1/70th second tics
int I_GetTime(void)
{
    static DWORD basetime = 0;
    DWORD time;
    
    time = GetTickCount();
    
    if (!basetime)
        basetime = time;
    
    return ((time - basetime) * TICRATE) / 1000;
}

// Called by D_DoomLoop, returns current time in tics
fixed_t I_GetTimeFrac(void)
{
    static DWORD basetime = 0;
    DWORD time;
    
    time = GetTickCount();
    
    if (!basetime)
        basetime = time;
    
    return ((time - basetime) * TICRATE * FRACUNIT) / 1000;
}

void I_Init(void)
{
    printf("I_Init: Initializing Windows subsystems.\n");
    I_InitGraphics();
    I_InitSound();
    I_InitMusic();
}

void I_Quit(void)
{
    D_QuitNetGame();
    I_ShutdownSound();
    I_ShutdownMusic();
    M_SaveDefaults();
    I_ShutdownGraphics();
    exit(0);
}

void I_WaitVBL(int count)
{
    Sleep(count * 16); // Approximate 60Hz VBL
}

void I_BeginRead(void)
{
    // No-op on Windows
}

void I_EndRead(void)
{
    // No-op on Windows  
}

byte* I_AllocLow(int length)
{
    byte* mem;
    
    mem = (byte*)malloc(length);
    memset(mem, 0, length);
    return mem;
}

void I_Error(char *error, ...)
{
    va_list argptr;
    char string[1024];
    
    va_start(argptr, error);
    vsprintf(string, error, argptr);
    va_end(argptr);
    
    // Show error in message box
    MessageBox(NULL, string, "DOOM Error", MB_OK | MB_ICONERROR);
    
    // Cleanup and exit
    I_Quit();
}