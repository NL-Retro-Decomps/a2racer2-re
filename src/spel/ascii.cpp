// ascii.cpp: a font from its file. The file is named by its __FILE__; the names are ours. Its other
// functions are in font.cpp, sprite.cpp and winsmall.cpp.
#include <stdio.h>
#include <string.h>
#include "com.h"

#define ASCII "C:\\work\\winlib\\ascii.cpp"

struct FontColourKey {
    unsigned long low, high;
};
struct FontSurface;
struct FontSurfaceMethods {
    void *slots[29];
    long (__stdcall *SetColorKey)(FontSurface *self, unsigned long flags, FontColourKey *key); // +0x74
};
struct FontSurface {
    FontSurfaceMethods *lpVtbl;
};
struct GlyphImage {
    FontSurface *surface;    // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct Glyph {
    GlyphImage *image;       // +0x00
    int picture;             // +0x04
    int kind;                // +0x08 0: none, 1: its own surface, 2: a picture
};
struct Font {
    char name[100];          // +0x00
    int count;               // +0x64
    Glyph *glyphs;           // +0x68
    int f6c;                 // +0x6c
    int f70, f74, f78, f7c;  // +0x70 from the file
    int width, height;       // +0x80 of the largest letter
    int f88, f8c;            // +0x88
    int loaded;              // +0x90 1111 when it is
};
// The file's index: 256 of these, then four numbers of 16 bits.
struct GlyphEntry {
    short width, height;
    long offset;
};

// GLOBAL: SPEL 0x4ead08
extern Font *current_font;
// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eac14
extern unsigned long f_4eac14;
// GLOBAL: SPEL 0x49e8b0
extern unsigned long key_colour;
extern "C" __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned int flags, unsigned long size);
// FUNCTION: SPEL 0x469fa0
Font *get_font();
// FUNCTION: SPEL 0x469fb0
void set_font(Font *font);
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46d780
int seek_resource(FILE *file, long offset, int from);
// FUNCTION: SPEL 0x465690
FontSurface *create_surface(int width, int height);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x468530
void put_color(unsigned long colour, int bits, void *to);
// FUNCTION: SPEL 0x46a000
void *lock_glyph(int c, long *pitch);
// FUNCTION: SPEL 0x46a0c0
int unlock_glyph(int c, void *data);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// 0 when it could; it never closes the file.
// Not matching yet.
// FUNCTION: SPEL 0x46a2d0
int load_font(Font *font)
{
    GlyphEntry entries[256];
    unsigned long colour;
    long pitch;
    struct { short n7c, n78, n70, n74; } n;
    int i, x, y;
    Font *old = get_font();
    trace("Load_new_ascii_set(%s) \n", font->name);
    FILE *file = open_resource(font->name);
    if (!file)
        return 1000;
    memset(entries, 0, sizeof(entries));
    fread(entries, sizeof(GlyphEntry), 256, file);
    int largest = -1;
    int which = -1;
    for (i = 0; i < 256; i++) {
        if (entries[i].width > 0 && entries[i].height > 0 && entries[i].width * entries[i].height > largest) {
            largest = entries[i].width * entries[i].height;
            which = i;
        }
    }
    if (largest < 0 || which < 0)
        return 1000;
    trace("\tLargest buffer size of character set found, %d of char %d.\n", largest, which);
    fread(&n.n70, 1, 2, file);
    fread(&n.n74, 1, 2, file);
    fread(&n.n78, 1, 2, file);
    fread(&n.n7c, 1, 2, file);
    font->f70 = n.n70;
    font->f74 = n.n74;
    font->f78 = n.n78;
    font->f7c = n.n7c;
    font->f6c = 3;
    font->count = 256;
    font->width = entries[which].width;
    font->height = entries[which].height;
    font->f88 = 0;
    font->f8c = 0;
    font->glyphs = (Glyph *)GlobalAlloc(0x40, 256 * sizeof(Glyph));
    if (!font->glyphs)
        return 2000;
    for (i = 0; i < 256; i++) {
        font->glyphs[i].image = (GlyphImage *)GlobalAlloc(0x40, sizeof(GlyphImage));
        if (!font->glyphs[i].image)
            return 2000;
    }
    set_font(font);
    trace("\tImporting char data\n");
    for (i = 0; i < 256; i++) {
        if (entries[i].width > 0 && entries[i].height > 0) {
            int width = entries[i].width;
            current_font->glyphs[i].image->width = width;
            current_font->glyphs[i].image->height = entries[i].height;
            current_font->glyphs[i].kind = 1;
            seek_resource(file, entries[i].offset, 0);
            current_font->glyphs[i].image->surface = create_surface(current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            if (!current_font->glyphs[i].image->surface)
                return 2000;
            switch (f_4eacbc) {
            default:
                colour = palette_color(key_colour, 8);
                break;
            case 4:
                colour = palette_color(f_4eac14, 24);
                break;
            case 0:
                colour = key_colour;
                break;
            }
            FontColourKey key;
            key.high = colour;
            key.low = colour;
            long result = current_font->glyphs[i].image->surface->lpVtbl->SetColorKey(current_font->glyphs[i].image->surface, 8, &key);
            if (result)
                fatal_error(" %s(%d) : failed to set color key(%s)\n", ASCII, 1059, dd_error(result));
            unsigned char *data = (unsigned char *)lock_glyph(i, &pitch);
            switch (f_4eacbc) {
            case 4:
                for (y = 0; y < current_font->glyphs[i].image->height; y++) {
                    unsigned short *to = (unsigned short *)data;
                    for (x = 0; x < current_font->glyphs[i].image->width; x++) {
                        unsigned char b, g, r;
                        fread(&b, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&r, 1, 1, file);
                        *to++ = (unsigned short)palette_color((r << 8 | g) << 8 | b, 24);
                    }
                    data += pitch;
                }
                break;
            case 1:
                for (y = 0; y < current_font->glyphs[i].image->height; y++) {
                    unsigned short *to = (unsigned short *)data;
                    for (x = 0; x < current_font->glyphs[i].image->width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = (unsigned short)palette_color(c, 8);
                    }
                    data += pitch;
                }
                break;
            case 2:
                for (y = 0; y < current_font->glyphs[i].image->height; y++) {
                    unsigned char *to = data;
                    for (x = 0; x < current_font->glyphs[i].image->width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    data += pitch;
                }
                break;
            case 0:
                for (y = 0; y < current_font->glyphs[i].image->height; y++) {
                    fread(data, 1, current_font->glyphs[i].image->width, file);
                    data += pitch;
                }
                break;
            }
            unlock_glyph(i, data);
            trace("\t\tData read to surface %d (%d,%d)\n", i, current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            int failed = ferror(file);
            if (failed)
                return 1001;
        } else {
            current_font->glyphs[i].kind = 0;
            current_font->glyphs[i].image->width = 0;
            current_font->glyphs[i].image->height = 0;
        }
    }
    current_font->loaded = 1111;
    set_font(old);
    return 0;
}
