// tga.cpp: Targa pictures. The file is named by its __FILE__ (TGA.CPP, 0x49e294).
// COMPILED WITH: /Ox /Ob2 /Gy
#include <stdio.h>

void fatal_error(const char *fmt, ...);
void trace(const char *fmt, ...);
struct SurfaceC;
struct PixelFormat {
    unsigned long v[8];
};
// FUNCTION: SPEL 0x4657a0
SurfaceC *create_surface_format(int width, int height, unsigned long caps, const PixelFormat *format);
// FUNCTION: SPEL 0x465670
void restore_surface(SurfaceC *surface);
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(SurfaceC *surface, long *pitch);
// FUNCTION: SPEL 0x465620
void unlock_surface(SurfaceC *surface, void *data);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x468700
void find_pixel_format();
// FUNCTION: SPEL 0x468850
void set_pixel_format(PixelFormat format);
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *file);
// GLOBAL: SPEL 0x49e734
extern int display_bits;
// GLOBAL: SPEL 0x4eaca4
extern int r_shift;
// GLOBAL: SPEL 0x4eaca8
extern int g_shift;
// GLOBAL: SPEL 0x4eacac
extern int b_shift;
// GLOBAL: SPEL 0x4eacb0
extern int r_pos;
// GLOBAL: SPEL 0x4eacb4
extern int g_pos;
// GLOBAL: SPEL 0x4eacb8
extern int b_pos;

// The name is the game's own, by the message.
// FUNCTION: SPEL 0x4636d0
SurfaceC *load_tga(const char *name, int *width, int *height, unsigned long caps, PixelFormat *format)
{
    FILE *file;
    unsigned char id, mapped, type, skip, bits, descriptor;
    unsigned char r, g, b, alpha;
    unsigned short w, h;
    long pitch;
    unsigned char *data, *start;
    int i, x, y, row, step;
    SurfaceC *surface;
    trace("Rshift: %d, Rpos: %d\n", r_shift, r_pos);
    trace("Gshift: %d, Gpos: %d\n", g_shift, g_pos);
    trace("Bshift: %d, Bpos: %d\n", b_shift, b_pos);
    set_pixel_format(*format);
    file = open_resource(name);
    if (file) {
        trace("Reading TGA file\n");
        fread(&id, 1, 1, file);
        fread(&mapped, 1, 1, file);
        if (mapped)
            fatal_error("%s[%d] : TGA cannot be colormapped\n", "TGA.CPP", 40);
        fread(&type, 1, 1, file);
        if (type != 2)
            fatal_error("%s[%d] : No RGB uncompressed TGA!(%d)\n", "TGA.CPP", 46, type);
        for (i = 0; i < 5; i++)
            fread(&skip, 1, 1, file);
        for (i = 0; i < 4; i++)
            fread(&skip, 1, 1, file);
        fread(&w, 2, 1, file);
        fread(&h, 2, 1, file);
        fread(&bits, 1, 1, file);
        fread(&descriptor, 1, 1, file);
        if (bits != 32 && bits != 24) {
            trace("ERROR: load_tga - not a 32 or 24 - bit TGA file(%d)\n", bits);
            return 0;
        }
        *width = w;
        *height = h;
        trace("creating surface %d,%d\n", *width, h);
        surface = create_surface_format(*width, *height, caps, format);
        if ((descriptor & 0x20) == 0x20) {
            step = 1;
            row = 0;
        } else {
            step = -1;
            row = h - 1;
        }
        restore_surface(surface);
        data = (unsigned char *)lock_surface_pitch(surface, &pitch);
        start = data;
        for (y = 0; y < h; y++) {
            unsigned short *to = (unsigned short *)(data + row * pitch);
            for (x = 0; x < w; x++) {
                fread(&b, 1, 1, file);
                fread(&g, 1, 1, file);
                fread(&r, 1, 1, file);
                if (bits == 32)
                    fread(&alpha, 1, 1, file);
                if (display_bits == 8)
                    *data++ = 0;
                if (display_bits == 16)
                    *to++ = (unsigned short)palette_color((((b << 8) | g) << 8) | r, 24);
            }
            data = start;
            row += step;
        }
        unlock_surface(surface, data);
        close_resource(file);
        find_pixel_format();
    }
    return surface;
}
