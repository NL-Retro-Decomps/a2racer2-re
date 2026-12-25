// gfx_asci.cpp: the fonts for the texts on the screen. The functions' names are ours.
#include "spel.h"

struct Font;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// FUNCTION: SPEL 0x469fb0
void set_font(Font *font);
// FUNCTION: SPEL 0x469f70
void set_font_values(int a, int b);

// FUNCTION: SPEL 0x418290
int check_font(int font)
{
    if (font < 0 || font >= 17)
        fatal_error("%s (%d) Incorrect font index: %d", "C:\\work\\A2racII\\Game\\gfx_asci.cpp", 75, font);
    return font;
}

// FUNCTION: SPEL 0x4182c0
int check_resolution(int resolution)
{
    if (resolution < 0 || resolution >= 2)
        fatal_error("%s (%d) Incorrect resolution index: %d", "C:\\work\\A2racII\\Game\\gfx_asci.cpp", 97, resolution);
    return resolution;
}

// FUNCTION: SPEL 0x4182f0
void use_font(Font *font, int lores_value, int value)
{
    set_font(font);
    if (lores)
        set_font_values(lores_value, 0);
    else
        set_font_values(value, 0);
}
