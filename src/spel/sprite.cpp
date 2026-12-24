// Sprite.cpp and ascii.cpp: the pictures in memory and the letters made of them. The files are named
// by their __FILE__; the functions' names are ours.
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(void *surface, long *pitch);
// FUNCTION: SPEL 0x465620
void unlock_surface(void *surface, void *data);
// GLOBAL: SPEL 0x4fd42c
extern void *(__stdcall *global_alloc)(int flags, int size);

struct Track {
    void *data;              // +0x00
    void *surface;           // +0x04
    long pitch;              // +0x08
    int f0c, f10, f14;
    int kind;                // +0x18 2: on a surface
    int f1c;
};
// GLOBAL: SPEL 0x4eff90
extern Track *track_data;
// GLOBAL: SPEL 0x4eff98
extern int tracks_ready2;
// GLOBAL: SPEL 0x4a0cb8
extern int track_count;

struct GlyphImage {
    void *surface;           // +0x00
    int width;               // +0x04
};
struct Glyph {
    GlyphImage *image;       // +0x00
    int picture;             // +0x04 its number for kind 2
    int kind;                // +0x08 0: none, 1: its own surface, 2: a picture
};
struct Font {
    char pad00[0x64];
    int count;               // +0x64
    Glyph *glyphs;           // +0x68
    char pad6c[0x1c];
    int f88;                 // +0x88
    int f8c;                 // +0x8c
};
// GLOBAL: SPEL 0x4ead08
extern Font *current_font;
// GLOBAL: SPEL 0x4ead04
extern int font_set;
// GLOBAL: SPEL 0x4eacfc
extern int font_f8c;
// GLOBAL: SPEL 0x4ead00
extern int font_f88;

struct AnimFrame;
struct Anim {
    int f00;
    int f04;                 // the number of frames
    AnimFrame *frames;       // +0x08
};
// GLOBAL: SPEL 0x4a0bdc
extern int anim_count;
// GLOBAL: SPEL 0x4efc64
extern Anim *anims;
// GLOBAL: SPEL 0x4efc68
extern int anims_loaded;

// FUNCTION: SPEL 0x469fb0
void set_font(Font *font)
{
    if (current_font != font) {
        current_font = font;
        if (font) {
            font_set = 1;
            font_f8c = font->f8c;
            font_f88 = font->f88;
        } else {
            font_set = 0;
            font_f8c = 0;
            font_f88 = 0;
        }
    }
}

// FUNCTION: SPEL 0x46a000
void *lock_glyph(int c, long *pitch)
{
    if (!font_set)
        fatal_error(" %s(%d) : current ascii set not defined\n", "C:\\work\\winlib\\ascii.cpp", 210);
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\ascii.cpp", 214, c);
    switch (current_font->glyphs[c].kind) {
    case 0:
        fatal_error(" %s(%d) : locking ascii char that is unavailable %d\n", "C:\\work\\winlib\\ascii.cpp", 219, c);
        break;
    case 1:
        return lock_surface_pitch(current_font->glyphs[c].image->surface, pitch);
    case 2:
        return lock_surface_pitch(track_data[current_font->glyphs[c].picture].surface, pitch);
    }
    return pitch;
}

// FUNCTION: SPEL 0x46a0c0
int unlock_glyph(int c, void *data)
{
    if (!font_set)
        fatal_error(" %s(%d) : current ascii set not defined\n", "C:\\work\\winlib\\ascii.cpp", 244);
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\ascii.cpp", 247, c);
    switch (current_font->glyphs[c].kind) {
    case 0:
        fatal_error(" %s(%d) : unlocking ascii char that is unavailable %d\n", "C:\\work\\winlib\\ascii.cpp", 252, c);
        break;
    case 1:
        unlock_surface(current_font->glyphs[c].image->surface, data);
        return 0;
    case 2:
        unlock_surface(track_data[current_font->glyphs[c].picture].surface, data);
        return 0;
    }
    return 0;
}

// FUNCTION: SPEL 0x46a180
int draw_text(int x, int y, int focus, const char *text);

// FUNCTION: SPEL 0x46a270
int print_text(int x, int y, int focus, const char *fmt, ...)
{
    char text[400];
    va_list args;
    va_start(args, fmt);
    int n = vsprintf(text, fmt, args);
    va_end(args);
    draw_text(x, y, focus, text);
    return n;
}

// FUNCTION: SPEL 0x46a900
int text_width(const char *text)
{
    int width = 0;
    int n = strlen(text);
    for (int i = 0; i < n; i++)
    {
        int c = (unsigned char)text[i];
        int w = current_font->glyphs[c].image->width;
        width += w;
    }
    if (n > 0)
        width += (n - 1) * current_font->f88;
    return width;
}

// FUNCTION: SPEL 0x46ae00
int alloc_anims(int n);

// FUNCTION: SPEL 0x46ad60
int set_anims(Anim *list)
{
    int n = 0;
    while (list[n].f04 != -1 && list[n].f00 != -1)
        n++;
    anim_count = n;
    if (alloc_anims(n))
        return 2000;
    for (int i = 0; i < anim_count; i++) {
        anims[i].f00 = list[i].f00;
        anims[i].f04 = list[i].f04;
        anims[i].frames = list[i].frames;
    }
    anims_loaded = 1;
    return 0;
}

// FUNCTION: SPEL 0x46ae00
int alloc_anims(int n)
{
    anim_count = n;
    anims = (Anim *)global_alloc(0x40, n * sizeof(Anim));
    if (!anims)
        return 2000;
    for (int i = 0; i < n; i++) {
        anims[i].frames = 0;
        anims[i].f04 = 0;
        anims[i].f00 = 0;
    }
    return 0;
}

// FUNCTION: SPEL 0x46bd80
int alloc_mem_images(int n, int kind)
{
    if (n <= 0)
        return 2000;
    track_count = n;
    track_data = (Track *)global_alloc(0x40, n * sizeof(Track));
    if (!track_data)
        return 2000;
    switch (kind) {
    case 2:
    case 4:
        break;
    default:
        fatal_error(" %s(%d) : alloc_mem_images : unkown alloc type %d\n", "C:\\work\\winlib\\Sprite.cpp", 226, kind);
    }
    for (int i = 0; i < track_count; i++) {
        track_data[i].data = 0;
        track_data[i].kind = kind;
        track_data[i].f1c = 0;
    }
    tracks_ready2 = 1;
    return 0;
}

// FUNCTION: SPEL 0x46c100
int lock_mem_image(int i, long *pitch)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\Sprite.cpp", 404, i);
    if (track_data[i].kind == 2) {
        track_data[i].data = lock_surface_pitch(track_data[i].surface, pitch);
        return 0;
    }
    *pitch = track_data[i].pitch;
    return 0;
}

// FUNCTION: SPEL 0x46c170
int unlock_mem_image(int i)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\Sprite.cpp", 427, i);
    if (track_data[i].kind == 2)
        unlock_surface(track_data[i].surface, track_data[i].data);
    return 0;
}
