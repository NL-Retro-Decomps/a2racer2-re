// pformat.cpp: the screen's pixel format. The file is named by its __FILE__
// (C:\work\winlib\Pformat.cpp, 0x4a0140); the names are ours, but for "get_xvga_pixel_format" in
// the messages, which is LIKELY 0x468700.
#include <math.h>
#include <windows.h>
#include <string.h>
#include "com.h"

struct PixelFormat {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long fourcc;    // +0x08
    unsigned long bits;      // +0x0c
    unsigned long r, g, b;   // +0x10
    unsigned long a;         // +0x1c
};
struct SurfaceC;
struct SurfaceMethods {
    void *slots[21];
    long (__stdcall *GetPixelFormat)(SurfaceC *self, PixelFormat *format);  // +0x54
};
struct SurfaceC {
    SurfaceMethods *lpVtbl;
};
// GLOBAL: SPEL 0x4eabd8
extern SurfaceC *back_buffer;
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

struct PaletteEntry {
    unsigned char r, g, b, flags;
};
// GLOBAL: SPEL 0x4eace0
extern PaletteEntry *palette_entries;
// GLOBAL: SPEL 0x4eacc0
extern int f_4eacc0;
// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eac14
extern unsigned long f_4eac14;
// GLOBAL: SPEL 0x49e734
extern int display_bits;
// GLOBAL: SPEL 0x4a0be0
extern int transparent_index;
// The transparent colour's parts.
// GLOBAL: SPEL 0x4eff70
extern int transparent_r;
// GLOBAL: SPEL 0x4eff74
extern int transparent_g;
// GLOBAL: SPEL 0x4eff78
extern int transparent_b;

// GLOBAL: SPEL 0x4eac68
PixelFormat pixel_format;
// GLOBAL: SPEL 0x4eac88
int pixel_format_known;
// GLOBAL: SPEL 0x4eac8c
int r_bits;
// GLOBAL: SPEL 0x4eac90
int g_bits;
// GLOBAL: SPEL 0x4eac94
int b_bits;
// GLOBAL: SPEL 0x4eac98
int r_mask;
// GLOBAL: SPEL 0x4eac9c
int g_mask;
// GLOBAL: SPEL 0x4eaca0
int b_mask;
// GLOBAL: SPEL 0x4eaca4
int r_shift;
// GLOBAL: SPEL 0x4eaca8
int g_shift;
// GLOBAL: SPEL 0x4eacac
int b_shift;
// GLOBAL: SPEL 0x4eacb0
int r_pos;
// GLOBAL: SPEL 0x4eacb4
int g_pos;
// GLOBAL: SPEL 0x4eacb8
int b_pos;

#define PFORMAT "C:\\work\\winlib\\Pformat.cpp"
#define NEED_FORMAT(line) if (!pixel_format_known) fatal_error(" %s(%d) : error please use get_xvga_pixel_format first\n", PFORMAT, line)

// FUNCTION: SPEL 0x468230
unsigned long rgb_color(unsigned long rgb)
{
    int r, g, b;
    NEED_FORMAT(229);
    switch (display_bits) {
    case 8:
        fatal_error("%s (%d): Translation from 24 bits to 8 bit palettized not supported.\n", PFORMAT, 238);
        break;
    case 16:
    case 24:
        if (rgb == f_4eac14) {
            r = transparent_r;
            g = transparent_g;
            b = transparent_b;
        } else {
            r = rgb & 0xff;
            if (f_4eacc0)
                r = r * r / 256;
            r >>= r_shift;
            g = (rgb >> 8) & 0xff;
            if (f_4eacc0)
                g = g * g / 256;
            g >>= g_shift;
            b = (rgb >> 16) & 0xff;
            if (f_4eacc0)
                b = b * b / 256;
            b >>= b_shift;
        }
        if (r == transparent_r && g == transparent_g && b == transparent_b && rgb != f_4eac14) {
            if (r)
                r--;
            else
                r = 1;
        }
        rgb = (r << r_pos) + (g << g_pos) + (b << b_pos);
        break;
    }
    return rgb;
}

// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits)
{
    int g, r, b;
    NEED_FORMAT(310);
    switch (bits) {
    case 24:
        return (short)rgb_color(colour);
    case 16:
        if (display_bits == 8) {
            fatal_error("not yet supported\n");
            return colour;
        } else if (display_bits == 16)
            return colour;
        else if (display_bits == 24)
            return colour;
        break;
    case 8:
        if (display_bits == 8)
            return colour;
        else if (display_bits == 16) {
            r = palette_entries[colour].r;
            if (f_4eacc0)
                r = r * r / 256;
            g = palette_entries[colour].g;
            if (f_4eacc0)
                g = g * g / 256;
            b = palette_entries[colour].b;
            if (f_4eacc0)
                b = b * b / 256;
            r >>= r_shift;
            g >>= g_shift;
            b >>= b_shift;
            if (colour != transparent_index && r == transparent_r && g == transparent_g && b == transparent_b)
                r = transparent_r + 1;
            return (r << r_pos) + (g << g_pos) + (b << b_pos);
        } else if (display_bits == 24)
            return (palette_entries[colour].r << 16) | (palette_entries[colour].g << 8) | palette_entries[colour].b;
        break;
    }
    return 0;
}

// FUNCTION: SPEL 0x465670
void restore_surface(SurfaceC *);

// FUNCTION: SPEL 0x468530
void put_color(unsigned long colour, int bits, void *to)
{
    NEED_FORMAT(391);
    switch (bits) {
    case 8:
        if (display_bits == 8)
            *(unsigned char *)to = (unsigned char)colour;
        else if (display_bits == 16) {
            long c;
            unsigned long r = palette_entries[colour].r;
            r >>= r_shift;
            unsigned long g = palette_entries[colour].g;
            g >>= g_shift;
            unsigned long b = palette_entries[colour].b;
            b >>= b_shift;
            c = (r << r_pos) + (g << g_pos) + (b << b_pos);
            *(unsigned short *)to = (unsigned short)c;
        } else if (display_bits == 24) {
            ((unsigned char *)to)[2] = palette_entries[colour].r;
            ((unsigned char *)to)[1] = palette_entries[colour].g;
            ((unsigned char *)to)[0] = palette_entries[colour].b;
        }
        break;
    case 16:
        if (display_bits == 8)
            fatal_error("not yet supported\n");
        else if (display_bits == 16)
            *(unsigned short *)to = (unsigned short)colour;
        else if (display_bits == 24) {
            int r = ((int)colour & r_mask) >> r_pos;
            int g = ((int)colour & g_mask) >> g_pos;
            int b = ((int)colour & b_mask) >> b_pos;
            ((unsigned char *)to)[2] = r << r_shift;
            ((unsigned char *)to)[1] = g << g_shift;
            ((unsigned char *)to)[0] = b << b_shift;
        }
        break;
    case 24:
        if (display_bits == 16)
            *(unsigned short *)to = (unsigned short)rgb_color(colour);
        else
            fatal_error("%s (%d): Translation from 24 bits to % bits not supported.\n", PFORMAT, 457, display_bits);
        break;
    }
}

// FUNCTION: SPEL 0x468700
void find_pixel_format()
{
    int m, n;
    restore_surface(back_buffer);
    memset(&pixel_format, 0, sizeof(pixel_format));
    pixel_format.size = sizeof(pixel_format);
    long result = back_buffer->lpVtbl->GetPixelFormat(back_buffer, &pixel_format);
    if (result)
        fatal_error(" %s(%d) : unable to get pixelformat (%s).", PFORMAT, 494, dd_error(result));
    if (pixel_format.flags & 0x20) {
        pixel_format_known = 1;
        f_4eacbc = 0;
        return;
    }
#define SHIFTS(mask, m_mask, m_pos, m_bits, m_shift) \
    m = mask; \
    n = 0; \
    while (!(m & 1)) { m >>= 1; n++; } \
    m_pos = n; \
    n = 0; \
    while (m & 1) { m >>= 1; n++; } \
    m_bits = n; \
    m_shift = 8 - n; \
    m_mask = mask;
    SHIFTS(pixel_format.r, r_mask, r_pos, r_bits, r_shift)
    SHIFTS(pixel_format.g, g_mask, g_pos, g_bits, g_shift)
    SHIFTS(pixel_format.b, b_mask, b_pos, b_bits, b_shift)
    pixel_format_known = 1;
}

// FUNCTION: SPEL 0x468850
void set_pixel_format(PixelFormat format)
{
    int m, n, rb, gb, bb;
    if (format.flags & 0x20)
        return;
    m = format.r;
    n = 0;
    while (!(m & 1)) {
        m >>= 1;
        n++;
    }
    r_pos = n;
    rb = 0;
    while (m & 1) {
        m >>= 1;
        rb++;
    }
    r_bits = rb;
    r_shift = 8 - rb;
    r_mask = format.r;
    m = format.g;
    n = 0;
    while (!(m & 1)) {
        m >>= 1;
        n++;
    }
    g_pos = n;
    gb = 0;
    while (m & 1) {
        m >>= 1;
        gb++;
    }
    g_bits = gb;
    g_shift = 8 - gb;
    g_mask = format.g;
    m = format.b;
    n = 0;
    while (!(m & 1)) {
        m >>= 1;
        n++;
    }
    b_pos = n;
    bb = 0;
    while (m & 1) {
        m >>= 1;
        bb++;
    }
    b_bits = bb;
    b_shift = 8 - bb;
    b_mask = format.b;
    trace(" RGB: %d:%d:%d\n", rb, gb, bb);
}
