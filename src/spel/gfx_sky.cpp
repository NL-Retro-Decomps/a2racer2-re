// gfx_sky.cpp: gives the sky's surface back. The file is named by its __FILE__; the names are ours.
#include <windows.h>
#include "spel.h"
#include "com.h"

// GLOBAL: SPEL 0x4cc07c
extern int sky_loaded;
// GLOBAL: SPEL 0x4cc018
extern IUnknown_ *sky_surface;

// FUNCTION: SPEL 0x41e830
void free_sky()
{
    if (sky_loaded) {
        sky_surface->Release();
        sky_surface = 0;
    }
}

// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// The sky's picture and the view on it.
// GLOBAL: SPEL 0x4cc028
extern int sky_width;
// GLOBAL: SPEL 0x4cc02c
extern int sky_height;
// GLOBAL: SPEL 0x4cc030
extern int sky_view_width;
// GLOBAL: SPEL 0x4cc034
extern int sky_view_height;
// GLOBAL: SPEL 0x4cc01c
extern int sky_x;
// GLOBAL: SPEL 0x4cc020
extern int sky_y;
// GLOBAL: SPEL 0x4cc024
extern float sky_x_float;
struct SkyRect {
    long left, top, right, bottom;
};
struct SkyBlit {
    SkyRect from, to;
};
// 1 when the view runs over the picture's right edge: then it is drawn in two parts.
// GLOBAL: SPEL 0x4cc038
extern int sky_wraps;
// GLOBAL: SPEL 0x4cc03c
extern SkyBlit sky_part_1;
// GLOBAL: SPEL 0x4cc05c
extern SkyBlit sky_part_2;
// FUNCTION: SPEL 0x46b500
IUnknown_ *load_picture_surface(const char *name, int *width, int *height);

#pragma auto_inline(off)
void place_sky();

// FUNCTION: SPEL 0x41e740
void init_moving_sky()
{
    sky_surface = 0;
    if (f_4d9aac || no_sky)
        return;
    switch (display_size) {
    case 0:
        sky_surface = load_picture_surface(tracks[etappe].sky_small, &sky_width, &sky_height);
        break;
    case 1:
        sky_surface = load_picture_surface(tracks[etappe].sky, &sky_width, &sky_height);
        break;
    default:
        fatal_error("(init_moving_sky) %s(%d) : Invalid screen size", "C:\\work\\A2racII\\Game\\gfx_sky.cpp", 52);
        return;
    }
    sky_x_float = 0;
    sky_x = 0;
    sky_y = 0;
    sky_view_width = display_width;
    sky_view_height = display_height - display_height / 3;
    place_sky();
    sky_loaded = 1;
}

// FUNCTION: SPEL 0x41e9d0
void place_sky()
{
    if (sky_x <= sky_width - sky_view_width) {
        sky_part_1.from.left = sky_x;
        sky_part_1.from.top = sky_y;
        sky_part_1.from.right = sky_x + sky_view_width;
        sky_part_1.from.bottom = sky_y + sky_view_height;
        sky_part_1.to.left = 0;
        sky_part_1.to.top = 0;
        sky_part_1.to.right = sky_view_width;
        sky_part_1.to.bottom = sky_view_height;
        sky_wraps = 0;
    } else {
        int width = sky_width - sky_x;
        sky_part_1.from.left = sky_x;
        sky_part_1.from.top = sky_y;
        sky_part_1.from.right = sky_x + width;
        sky_part_1.from.bottom = sky_y + sky_view_height;
        sky_part_1.to.left = 0;
        sky_part_1.to.top = 0;
        sky_part_1.to.right = width;
        sky_part_1.to.bottom = sky_view_height;
        sky_part_2.from.left = 0;
        sky_part_2.from.top = sky_y;
        sky_part_2.from.right = sky_view_width - width;
        sky_part_2.from.bottom = sky_y + sky_view_height;
        sky_part_2.to.left = width;
        sky_part_2.to.top = 0;
        sky_part_2.to.right = sky_view_width;
        sky_part_2.to.bottom = sky_view_height;
        sky_wraps = 1;
    }
}

// FUNCTION: SPEL 0x41eac0
void turn_sky(float direction)
{
    sky_x = (int)((direction - -1.0f) * -(sky_width / 2));
    if (sky_x < 0) {
        sky_x += sky_width;
        sky_x_float = (float)sky_x;
    }
    if (sky_x >= sky_width) {
        sky_x -= sky_width;
        sky_x_float = (float)sky_x;
    }
    place_sky();
}

// GLOBAL: SPEL 0x4eabdc
extern IDirectDrawSurface_ *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern IDirectDrawSurface_ *third_surface;
// FUNCTION: SPEL 0x465670
void restore_surface(IDirectDrawSurface_ *surface);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x420760
int get_config_489629();

inline void blit_sky(SkyBlit *part)
{
    long result;
    switch (get_config_489629()) {
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->Blt(&part->to, (IDirectDrawSurface_ *)sky_surface, &part->from, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\A2racII\\Game\\gfx_sky.cpp", 92, dd_error(result));
        break;
    case 2:
        restore_surface(third_surface);
        result = third_surface->Blt(&part->to, (IDirectDrawSurface_ *)sky_surface, &part->from, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\A2racII\\Game\\gfx_sky.cpp", 101, dd_error(result));
        break;
    }
}

// FUNCTION: SPEL 0x41e850
void draw_sky()
{
    if (sky_loaded) {
        blit_sky(&sky_part_1);
        if (sky_wraps)
            blit_sky(&sky_part_2);
    }
}
