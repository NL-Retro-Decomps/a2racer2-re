// gfx_asci.cpp: the fonts for the texts on the screen. The functions' names are ours.
#include "spel.h"

struct Font {
    char name[148];          // the file's name comes first
};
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
    // This copy leaves no code, but decides which calls the compiler still takes in below.
    Font *f = font;
    set_font(f);
    if (lores)
        set_font_values(lores_value, 0);
    else
        set_font_values(value, 0);
}

// GLOBAL: SPEL 0x486d08
extern Font fonts[2][17];
// GLOBAL: SPEL 0x4a7c50
extern int font_resolution;
// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// FUNCTION: SPEL 0x46a2d0
int load_font(Font *font);
// FUNCTION: SPEL 0x468930
void set_4a0268(int n);

// A macro: with a function more the compiler takes in less than the game's does.
#define get_font(font) (&fonts[check_resolution(font_resolution)][check_font(font)])

// Loads the fonts for the screen's resolution, and sets the space between the letters of each.
// FUNCTION: SPEL 0x418330
void load_fonts()
{
    font_resolution = lores == 0;
    for (int i = 0; i < 17; i++)
        if (load_font(get_font(i)) == 1000)
            fatal_error("%s (%d): Cannot open font file! Index = %d", "C:\\work\\A2racII\\Game\\gfx_asci.cpp", 153, i);
    use_font(get_font(2), -4, -4);
    use_font(get_font(6), 0, -2);
    use_font(get_font(3), -3, -4);
    use_font(get_font(5), -2, -4);
    use_font(get_font(10), 0, -2);
    use_font(get_font(11), -1, -4);
    use_font(get_font(12), 0, -3);
    use_font(get_font(13), 0, -2);
    use_font(get_font(0), -2, -8);
    use_font(get_font(14), -5, -14);
    use_font(get_font(15), -1, -2);
    use_font(get_font(16), 0, 0);
    if (!display_size)
        set_4a0268(0);
}
