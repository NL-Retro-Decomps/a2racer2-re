// tmg_main.cpp: the clock. The file is named by its __FILE__.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "spel.h"

// Built like the input library, without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

// KERNEL32's and WINMM's, through the import table.
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64 *frequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64 *count);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

Timer game_timer;

// SYNTHETIC: SPEL 0x4418d0
// $E12
// SYNTHETIC: SPEL 0x4418e0
// $E9
// SYNTHETIC: SPEL 0x4418f0
// $E11
// SYNTHETIC: SPEL 0x441900
// $E10

// The last four frames' times. The name is the game's own (the constructor's string).
// GLOBAL: SPEL 0x4e4928
T_ARRAY<float> g_elapsed_buffer("g_elapsed_buffer", "float", 4);

// SYNTHETIC: SPEL 0x441910
// $E17
// SYNTHETIC: SPEL 0x441920
// $E14
// SYNTHETIC: SPEL 0x441a20
// $E16
// SYNTHETIC: SPEL 0x441a30
// $E15

// FUNCTION: SPEL 0x441a90
Timer::Timer()
{
    frame_time = 0;
    time = 0;
}

// FUNCTION: SPEL 0x441aa0
Timer::~Timer()
{
}

// FUNCTION: SPEL 0x441ab0
void Timer::init()
{
    __int64 f;
    hires = QueryPerformanceFrequency(&f);
    if (hires)
        frequency = (float)f;
    else
        frequency = 1000.0f;
    g_elapsed_buffer.init_used(4);
    for (int i = 0; i < 4; i++)
        g_elapsed_buffer[i] = 0.1f;
    update();
}

// FUNCTION: SPEL 0x441cc0
float Timer::get_time()
{
    return time;
}

// FUNCTION: SPEL 0x441cd0
float Timer::get_dt()
{
    if (frame_time == 0)
        return 0.1f;
    if (frame_time > 0.1)
        return 0.1f;
    return frame_time;
}

// FUNCTION: SPEL 0x441d10
void Timer::reset()
{
    if (hires) {
        __int64 count;
        if (QueryPerformanceCounter(&count)) {
            float now = (float)count / frequency;
            frame_time = now - time;
            time = now;
        } else
            fatal_error("%s(%d) - %s() -\nHiRes timer failure.\n", "tmg_main.cpp", 209, "reset");
    } else {
        float now = (float)timeGetTime() / frequency;
        frame_time = now - time;
        time = now;
    }
    for (int i = 0; i < 4; i++)
        g_elapsed_buffer[i] = 0.1f;
    frame_time = 0;
}

// Where the next frame's time goes. The name is ours.
// GLOBAL: SPEL 0x4e4980
extern int elapsed_index;

// The frame time is a weighted mean: half the last one, a quarter the one before, ...
// FUNCTION: SPEL 0x441bd0
void Timer::update()
{
    __int64 count;
    if (hires) {
        if (QueryPerformanceCounter(&count)) {
            float now = (float)count / frequency;
            frame_time = now - time;
            time = now;
        } else
            fatal_error("%s(%d) - %s() -\nHiRes timer failure.\n", "tmg_main.cpp", 102, "UpdateTimes");
    } else {
        float now = (float)timeGetTime() / frequency;
        frame_time = now - time;
        time = now;
    }
    g_elapsed_buffer[elapsed_index] = frame_time;
    float weight = 0.5f;
    frame_time *= 0.5f;
    int i = elapsed_index;
    for (int n = 0; n < 2; n++) {
        if (--i < 0)
            i = 3;
        weight *= 0.5f;
        frame_time += g_elapsed_buffer[i] * weight;
    }
    if (--i < 0)
        i = 3;
    frame_time += g_elapsed_buffer[i] * weight;
    elapsed_index++;
    if (elapsed_index >= 4)
        elapsed_index = 0;
}
