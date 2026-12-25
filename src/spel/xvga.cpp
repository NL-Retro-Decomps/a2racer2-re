// xvga.cpp: the log, the fatal error and the end of the display. LIKELY part of Initlib.cpp
// (C:\work\winlib); this file's name and the functions' are ours, "xvga" is in its messages.
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *text);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void *window, int how);
extern "C" __declspec(dllimport) int __stdcall MessageBoxExA(void *window, const char *text, const char *title, unsigned int kind, unsigned short language);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void *window, unsigned int message, unsigned int a, long b);

struct Surface {
    virtual long __stdcall QueryInterface(void *id, void **out) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// GLOBAL: SPEL 0x4eac0c
extern int f_4eac0c;             // 1: the log is on
// GLOBAL: SPEL 0x4eac10
extern int f_4eac10;             // 0: to debug.txt, 1: to the debugger
// GLOBAL: SPEL 0x4eabf4
extern int draw_made;
// GLOBAL: SPEL 0x4eabf8
extern int back_made;
// GLOBAL: SPEL 0x4eabfc
extern int front_made;
// GLOBAL: SPEL 0x4eac00
extern int third_made;
// GLOBAL: SPEL 0x49e73c
extern int full_screen;
// GLOBAL: SPEL 0x4eabd8
extern Surface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern Surface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern Surface *third_surface;
// GLOBAL: SPEL 0x4eabbc
extern Surface *display_draw;
// GLOBAL: SPEL 0x4eabd0
extern void *di_window;
// FUNCTION: SPEL 0x46ffa0
void release_4fa56c();
// FUNCTION: SPEL 0x46c680
int each_track();
// FUNCTION: SPEL 0x46ff20
void release_input_devices();
// FUNCTION: SPEL 0x46fe60
int stop_timers();
// FUNCTION: SPEL 0x46f120
int handle_one_message();
// FUNCTION: SPEL 0x46f090
int handle_messages_2();
// FUNCTION: SPEL 0x464c80
void set_4eac10(int a, int b);

#pragma auto_inline(off)

// LIKELY a bug: with the debugger as target the text is not made, so what goes out is what the stack holds.
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...)
{
    char text[800];
    if (f_4eac0c == 1) {
        switch (f_4eac10) {
        case 0: {
            FILE *f = fopen("debug.txt", "at+");
            if (f) {
                va_list args;
                va_start(args, fmt);
                vsprintf(text, fmt, args);
                fprintf(f, text);
                fclose(f);
            }
            break;
        }
        case 1:
            OutputDebugStringA(text);
            break;
        }
    }
}

// FUNCTION: SPEL 0x464d40
void exit_xvga()
{
    release_4fa56c();
    each_track();
    if (draw_made) {
        release_input_devices();
        if (back_made) {
            trace("Releasing screen\n");
            back_buffer->Release();
            back_buffer = 0;
            back_made = 0;
        }
        if (front_made && !full_screen) {
            trace("Releasing buffer screen\n");
            front_buffer->Release();
            front_buffer = 0;
            front_made = 0;
        }
        if (third_made) {
            trace("Releasing buffer screen\n");
            third_surface->Release();
            third_surface = 0;
            third_made = 0;
        }
        trace("Releasing dd object\n");
        display_draw->Release();
        display_draw = 0;
        draw_made = 0;
    }
    stop_timers();
    trace("post quit\n");
    PostMessageA(di_window, 0x10, 0, 0);
    while (handle_one_message())
        ;
}

// FUNCTION: SPEL 0x464e50
int fatal_error(const char *fmt, ...)
{
    char text[400];
    va_list args;
    va_start(args, fmt);
    vsprintf(text, fmt, args);
    set_4eac10(0, 1);
    trace("[%d] %s\n", 0, text);
    ShowWindow(di_window, 6);
    while (handle_messages_2())
        ;
    MessageBoxExA(0, text, "Fout", 0x10010, 0);
    exit_xvga();
    exit(0);
    return 0;
}
