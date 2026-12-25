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

struct TextVertex {
    float x, y, z;           // +0x00
    float rhw;               // +0x0c
    unsigned color, specular;
    float u, v;
};
// Two rectangles.
// GLOBAL: SPEL 0x4a7c68
extern TextVertex text_vertices[8];

// How far the texts lie: z = 1 - 1 / distance, between 0 and 1.
// FUNCTION: SPEL 0x418760
void set_text_distance(float distance)
{
    if (!(distance > 0.000001f))
        distance = 0.000001f;
    distance = 1.0f / distance;
    float z = 1.0f - distance;
    if (z < 0.0)
        z = 0.0f;
    if (z > 1.0)
        z = 1.0f;
    text_vertices[0].rhw = distance;
    text_vertices[1].rhw = distance;
    text_vertices[2].rhw = distance;
    text_vertices[3].rhw = distance;
    text_vertices[4].rhw = distance;
    text_vertices[5].rhw = distance;
    text_vertices[6].rhw = distance;
    text_vertices[7].rhw = distance;
    text_vertices[0].z = z;
    text_vertices[1].z = z;
    text_vertices[2].z = z;
    text_vertices[3].z = z;
    text_vertices[4].z = z;
    text_vertices[5].z = z;
    text_vertices[6].z = z;
    text_vertices[7].z = z;
}
