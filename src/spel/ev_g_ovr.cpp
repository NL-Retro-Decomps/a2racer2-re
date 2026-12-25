// ev_g_ovr.cpp: the "game over" sequence. The functions' names are ours.
#include "spel.h"

struct Surface {
    virtual int __stdcall QueryInterface(const void *id, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct OverText {
    int ready;               // +0x00
    int f04;
    char pad08[4];
    Surface *surface;        // +0x0c
    char pad10[0x30];
};
// GLOBAL: SPEL 0x4a7548
extern OverText game_over_text;
// GLOBAL: SPEL 0x4a7588
extern OverText press_key_text;

static void exit_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 441);
    t->surface->Release();
    t->f04 = 0;
    t->ready = 0;
}

// FUNCTION: SPEL 0x416440
void game_over_end()
{
    exit_text(&game_over_text);
    exit_text(&press_key_text);
    set_game_mode(4);
}
