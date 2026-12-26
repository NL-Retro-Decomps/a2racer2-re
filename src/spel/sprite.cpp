// Sprite.cpp and ascii.cpp: the pictures in memory and the letters made of them. The files are named
// by their __FILE__; the functions' names are ours.
#include <io.h>      // text_width does not match without it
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
    long pitch;              // +0x08 for a surface its width
    int height;              // +0x0c
    int f10, f14;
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
    int height;              // +0x08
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

// GLOBAL: SPEL 0x4eacec
extern int text_x;
// GLOBAL: SPEL 0x4eacf0
extern int text_y;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// FUNCTION: SPEL 0x4693e0
int draw_glyph(int surface, int c, int x, int y, int mode);

// FUNCTION: SPEL 0x46a180
void draw_text(int surface, int x, int y, const char *text)
{
    int bottom;
    text_x = x;
    text_y = y;
    while (*text) {
        int c = (unsigned char)*text;
        if (c < current_font->count) {
            Glyph *g = &current_font->glyphs[c];
            GlyphImage *image = g->image;
            int h = image->height;
            int w = image->width;
            switch (c) {
            case 9:
                w += font_f88;
                text_x += w;
                text++;
                break;
            case 10:
                text++;
                h += font_f8c;
                bottom = text_y;
                bottom += h;
                if (bottom >= display_height)
                    return;
                text_y = bottom;
                text_x = 0;
                break;
            default:
                if (g->kind == 1)
                    draw_glyph(surface, (unsigned char)*text++, text_x, text_y, 0);
                else
                    text++;
                w += font_f88;
                text_x += w;
                break;
            }
            if (text_x > display_width)
                return;
        } else
            text++;
    }
}

// FUNCTION: SPEL 0x46a270
int print_text(int surface, int x, int y, const char *fmt, ...)
{
    char text[400];
    va_list args;
    va_start(args, fmt);
    int n = vsprintf(text, fmt, args);
    va_end(args);
    draw_text(surface, x, y, text);
    return n;
}

// FUNCTION: SPEL 0x46a900
int text_width(const char *text)
{
    int n = strlen(text);
    int width = 0;
    for (int i = 0; i < n; i++)
        width += current_font->glyphs[(unsigned char)text[i]].image->width;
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

// FUNCTION: SPEL 0x471cf0
void crt_free(void *p);
struct IUnknown_ {
    virtual long __stdcall QueryInterface(void *iid, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// FUNCTION: SPEL 0x46c040
int free_mem_image(int i)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\Sprite.cpp", 346, i);
    switch (track_data[i].kind) {
    case 2:
        if (track_data[i].f1c) {
            track_data[i].f1c = 0;
            ((IUnknown_ *)track_data[i].surface)->Release();
        }
        break;
    case 4:
        if (track_data[i].f1c) {
            track_data[i].f1c = 0;
            crt_free(track_data[i].data);
        }
        break;
    default:
        fatal_error(" %s(%d) : illegal alloc type %d for mem image #%d\n", "C:\\work\\winlib\\Sprite.cpp", 363, track_data[i].kind, i);
    }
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

struct ColorKey {
    unsigned long low, high;
};
struct ImageSurface;
struct ImageSurfaceMethods {
    void *slots[29];
    long (__stdcall *SetColorKey)(ImageSurface *self, unsigned long flags, ColorKey *key); // +0x74
};
struct ImageSurface {
    ImageSurfaceMethods *lpVtbl;
};
// GLOBAL: SPEL 0x4eff84
extern int f_4eff84;
// GLOBAL: SPEL 0x4eff8c
extern int f_4eff8c;
// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eac14
extern unsigned long f_4eac14;
// GLOBAL: SPEL 0x49e8b0
extern unsigned long key_colour;
// FUNCTION: SPEL 0x465690
void *create_surface(int width, int height);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

#define SPRITE "C:\\work\\winlib\\Sprite.cpp"
// FUNCTION: SPEL 0x46be30
int alloc_mem_image(int i)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", SPRITE, 278, i);
    if (track_data[i].pitch <= 0)
        fatal_error(" %s(%d) : illegal mem_xsize ( %d ) = %d\n", SPRITE, 282, i, track_data[i].pitch);
    if (track_data[i].height <= 0)
        fatal_error(" %s(%d) : illegal mem_ysize ( %d ) = %d\n", SPRITE, 285, i, track_data[i].height);
    int height = track_data[i].height;
    int width = track_data[i].pitch;
    int size = width * height;
    switch (track_data[i].kind) {
    case 4:
        if (size <= 0)
            fatal_error(" %s(%d) : error illegal mem image size %d (%d,%d)\n", SPRITE, 295, size, width, height);
        track_data[i].data = global_alloc(0x40, size);
        if (!track_data[i].data)
            return 2000;
        break;
    case 2: {
        if (f_4eff84) {
            track_data[i].surface = create_surface(width, height);
            if (!f_4eff8c)
                return 2000;
        } else {
            track_data[i].surface = create_surface(width, height);
            if (!track_data[i].surface)
                return 2000;
        }
        unsigned long colour;
        if (f_4eacbc) {
            if (f_4eacbc != 4)
                colour = palette_color(key_colour, 8);
            else
                colour = palette_color(f_4eac14, 24);
        } else
            colour = key_colour;
        ColorKey key;
        key.high = colour;
        key.low = colour;
        ImageSurface *surface = (ImageSurface *)track_data[i].surface;
        long result = surface->lpVtbl->SetColorKey(surface, 8, &key);
        if (result)
            fatal_error(" %s(%d) : failed to set color key(%s)\n", SPRITE, 333, dd_error(result));
        break;
    }
    default:
        fatal_error(" %s(%d) : illegal alloc type %d for mem image #%d\n", SPRITE, 338, track_data[i].kind, i);
        return 0;
    }
    track_data[i].f1c = 1;
    return 0;
}

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x468530
void put_color(unsigned long colour, int bits, void *to);
// GLOBAL: SPEL 0x4eff9c
extern int tracks_ready;
// GLOBAL: SPEL 0x4eff94
extern int image_memory;

// Loads the pictures of a list, which ends with a negative number, from a picture file by its index file.
// FUNCTION: SPEL 0x46c1c0
int load_images(const char *name, const char *index_name, const int *list)
{
    int x, y, i, image;
    long pitch, offset;
    unsigned char *row;
    short n;
    if (tracks_ready) {
        FILE *file = fopen(name, "rb");
        if (!file)
            return 1000;
        FILE *index = fopen(index_name, "rb");
        if (!index) {
            fclose(file);
            return 1000;
        }
        image_memory = 0;
        for (i = 0; list[i] >= 0; i++) {
            fseek(index, list[i] * 4 - 2, SEEK_SET);
            if (ferror(index))
                fatal_error("%s(%d) : index file seek error (probably wrong index %d)", SPRITE, 479, list[image]);
            fread(&offset, 1, 4, index);
            if (ferror(index)) {
                fclose(file);
                return 1001;
            }
            fseek(file, offset, SEEK_SET);
            if (ferror(file)) {
                fclose(file);
                return 1001;
            }
            image = list[i];
            fread(&track_data[image].pitch, 1, 2, file);
            fread(&track_data[image].height, 1, 2, file);
            fread(&n, 1, 2, file);
            track_data[image].f10 = n;
            fread(&n, 1, 2, file);
            track_data[image].f14 = n;
            image_memory += track_data[image].height * track_data[image].pitch;
            alloc_mem_image(image);
            lock_mem_image(image, &pitch);
            row = (unsigned char *)track_data[image].data;
            switch (f_4eacbc) {
            case 4:
                trace("converting from 24 to 16 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char r, g, b;
                        fread(&r, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&b, 1, 1, file);
                        *to++ = palette_color((unsigned long)r | ((g | (unsigned long)b << 8) << 8), 24);
                    }
                    row += pitch;
                }
                break;
            case 1:
                trace("converting to 16 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = palette_color(c, 8);
                    }
                    row += pitch;
                }
                break;
            case 2:
                trace("converting to 24 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned char *to = row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    row += pitch;
                }
                break;
            case 0:
                trace("pf none\n");
                for (y = 0; y < track_data[image].height; y++) {
                    fread(row, 1, track_data[image].pitch, file);
                    row += pitch;
                }
                break;
            }
            unlock_mem_image(image);
        }
        fclose(index);
        fclose(file);
    }
    return 0;
}

// Not matching yet.
// Makes room for the pictures of a picture file; flag 1 loads them as well.
// FUNCTION: SPEL 0x46c6b0
int fn_46c6b0(const char *name, int flags)
{
    int x, y, i;
    long pitch;
    unsigned char *row;
    short count, width, height, from_x, from_y;
    FILE *file = fopen(name, "rb");
    if (!file)
        return 1000;
    rewind(file);
    fread(&count, 1, 2, file);
    track_count = count + 1;
    trace("%s maxmemimages = %d\n", name, track_count);
    int load = (flags & 1) == 1;
    int kind = flags - load;
    if (alloc_mem_images(track_count, kind))
        return 2000;
    if (load) {
        tracks_ready = 1;
        trace("%s allocating images\n", name);
        for (i = 0; i < track_count; i++) {
            trace("%s allocating image %d\n", name, i);
            fread(&width, 1, 2, file);
            fread(&height, 1, 2, file);
            fread(&from_x, 1, 2, file);
            fread(&from_y, 1, 2, file);
            track_data[i].pitch = width;
            track_data[i].height = height;
            track_data[i].f10 = from_x;
            track_data[i].f14 = from_y;
            alloc_mem_image(i);
            lock_mem_image(i, &pitch);
            row = (unsigned char *)track_data[i].data;
            switch (f_4eacbc) {
            case 4:
                trace("converting from 24 to 16 bits\n");
                for (y = 0; y < track_data[i].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[i].pitch; x++) {
                        unsigned char r, g, b;
                        fread(&r, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&b, 1, 1, file);
                        *to++ = palette_color((unsigned long)r | ((g | (unsigned long)b << 8) << 8), 24);
                    }
                    row += pitch;
                }
                break;
            case 1:
                for (y = 0; y < height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = palette_color(c, 8);
                    }
                    row += pitch;
                }
                break;
            case 2:
                for (y = 0; y < height; y++) {
                    unsigned char *to = row;
                    for (x = 0; x < width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    row += pitch;
                }
                break;
            case 0:
                for (y = 0; y < height; y++) {
                    fread(row, 1, width, file);
                    row += pitch;
                }
                break;
            }
            unlock_mem_image(i);
            if (ferror(file)) {
                tracks_ready = 0;
                fclose(file);
                return 1001;
            }
        }
        trace("%s allocating images done\n", name);
    } else if (tracks_ready2) {
        for (i = 0; i < track_count; i++) {
            track_data[i].data = 0;
            track_data[i].f1c = 0;
            track_data[i].kind = kind;
        }
    }
    fclose(file);
    tracks_ready = 1;
    return 0;
}
