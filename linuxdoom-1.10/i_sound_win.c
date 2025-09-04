// Windows sound interface for DOOM
// Replaces Linux sound server

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>

#include "z_zone.h"
#include "i_system.h"
#include "i_sound.h"
#include "m_argv.h"
#include "m_misc.h"
#include "w_wad.h"
#include "doomdef.h"

// Sound sample rate and format
#define SAMPLERATE 11025
#define SAMPLESIZE 2    // 16-bit
#define CHANNELS 2      // Stereo

// Number of sound channels
#define NUM_CHANNELS 8

// Sound channel structure
typedef struct
{
    HWAVEOUT hWaveOut;
    WAVEHDR waveHdr;
    byte* data;
    int length;
    int playing;
} channel_t;

static channel_t channels[NUM_CHANNELS];
static int sound_initialized = 0;

// Stubs for music (not implemented)
void I_InitMusic(void)
{
    // Music not implemented yet
}

void I_ShutdownMusic(void)
{
    // Music not implemented yet
}

void I_SetMusicVolume(int volume)
{
    // Music not implemented yet
}

void I_PauseSong(int handle)
{
    // Music not implemented yet
}

void I_ResumeSong(int handle)
{
    // Music not implemented yet
}

int I_RegisterSong(void* data)
{
    // Music not implemented yet
    return 0;
}

void I_PlaySong(int handle, int looping)
{
    // Music not implemented yet
}

void I_StopSong(int handle)
{
    // Music not implemented yet
}

void I_UnRegisterSong(int handle)
{
    // Music not implemented yet
}

// Sound effects
void I_InitSound(void)
{
    int i;
    
    printf("I_InitSound: Initializing Windows sound\n");
    
    // Initialize all channels
    for (i = 0; i < NUM_CHANNELS; i++)
    {
        memset(&channels[i], 0, sizeof(channel_t));
    }
    
    sound_initialized = 1;
    printf("I_InitSound: Sound initialized\n");
}

void I_ShutdownSound(void)
{
    int i;
    
    if (!sound_initialized)
        return;
        
    // Stop and cleanup all channels
    for (i = 0; i < NUM_CHANNELS; i++)
    {
        if (channels[i].playing)
        {
            waveOutReset(channels[i].hWaveOut);
            waveOutUnprepareHeader(channels[i].hWaveOut, &channels[i].waveHdr, sizeof(WAVEHDR));
            waveOutClose(channels[i].hWaveOut);
        }
        if (channels[i].data)
        {
            free(channels[i].data);
        }
    }
    
    sound_initialized = 0;
}

void I_SetSfxVolume(int volume)
{
    // Volume control not implemented yet
}

int I_GetSfxLumpNum(sfxinfo_t* sfx)
{
    char namebuf[9];
    
    sprintf(namebuf, "ds%s", sfx->name);
    return W_GetNumForName(namebuf);
}

int I_StartSound(int id, int vol, int sep, int pitch, int priority)
{
    WAVEFORMATEX wfx;
    MMRESULT result;
    byte* data;
    int lump;
    int length;
    int channel;
    
    if (!sound_initialized)
        return 0;
    
    // Find an available channel
    for (channel = 0; channel < NUM_CHANNELS; channel++)
    {
        if (!channels[channel].playing)
            break;
    }
    
    if (channel >= NUM_CHANNELS)
        return 0;
    
    // Stop any sound currently playing on this channel
    if (channels[channel].playing)
    {
        waveOutReset(channels[channel].hWaveOut);
        waveOutUnprepareHeader(channels[channel].hWaveOut, &channels[channel].waveHdr, sizeof(WAVEHDR));
        waveOutClose(channels[channel].hWaveOut);
        if (channels[channel].data)
        {
            free(channels[channel].data);
        }
        memset(&channels[channel], 0, sizeof(channel_t));
    }
    
    // Get sound data from WAD
    lump = I_GetSfxLumpNum(&S_sfx[id]);
    data = (byte*)W_CacheLumpNum(lump, PU_STATIC);
    length = W_LumpLength(lump);
    
    // Skip DMX header (first 8 bytes)
    if (length > 8)
    {
        data += 8;
        length -= 8;
    }
    
    // Set up wave format
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = 1;          // Mono
    wfx.nSamplesPerSec = SAMPLERATE;
    wfx.wBitsPerSample = 8;     // 8-bit
    wfx.nBlockAlign = 1;
    wfx.nAvgBytesPerSec = SAMPLERATE;
    wfx.cbSize = 0;
    
    // Open wave device
    result = waveOutOpen(&channels[channel].hWaveOut, WAVE_MAPPER, &wfx, 0, 0, 0);
    if (result != MMSYSERR_NOERROR)
    {
        return 0;
    }
    
    // Copy sound data
    channels[channel].data = (byte*)malloc(length);
    memcpy(channels[channel].data, data, length);
    channels[channel].length = length;
    
    // Prepare wave header
    channels[channel].waveHdr.lpData = (LPSTR)channels[channel].data;
    channels[channel].waveHdr.dwBufferLength = length;
    channels[channel].waveHdr.dwFlags = 0;
    
    result = waveOutPrepareHeader(channels[channel].hWaveOut, &channels[channel].waveHdr, sizeof(WAVEHDR));
    if (result != MMSYSERR_NOERROR)
    {
        waveOutClose(channels[channel].hWaveOut);
        free(channels[channel].data);
        memset(&channels[channel], 0, sizeof(channel_t));
        return 0;
    }
    
    // Play the sound
    result = waveOutWrite(channels[channel].hWaveOut, &channels[channel].waveHdr, sizeof(WAVEHDR));
    if (result == MMSYSERR_NOERROR)
    {
        channels[channel].playing = 1;
        return channel;
    }
    else
    {
        waveOutUnprepareHeader(channels[channel].hWaveOut, &channels[channel].waveHdr, sizeof(WAVEHDR));
        waveOutClose(channels[channel].hWaveOut);
        free(channels[channel].data);
        memset(&channels[channel], 0, sizeof(channel_t));
        return 0;
    }
}

void I_StopSound(int handle)
{
    if (!sound_initialized)
        return;
        
    if (handle < 0 || handle >= NUM_CHANNELS)
        return;
        
    if (channels[handle].playing)
    {
        waveOutReset(channels[handle].hWaveOut);
        waveOutUnprepareHeader(channels[handle].hWaveOut, &channels[handle].waveHdr, sizeof(WAVEHDR));
        waveOutClose(channels[handle].hWaveOut);
        if (channels[handle].data)
        {
            free(channels[handle].data);
        }
        memset(&channels[handle], 0, sizeof(channel_t));
    }
}

int I_SoundIsPlaying(int handle)
{
    if (!sound_initialized)
        return 0;
        
    if (handle < 0 || handle >= NUM_CHANNELS)
        return 0;
        
    return channels[handle].playing;
}

void I_UpdateSoundParams(int handle, int vol, int sep, int pitch)
{
    // Parameter updates not implemented yet
}

// Duplicate stub functions removed