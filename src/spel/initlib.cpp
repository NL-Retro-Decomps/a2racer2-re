// initlib.cpp: shows the drawn picture. The file is named by its __FILE__; the names are ours.
#include "com.h"

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x465670
void restore_surface(IDirectDrawSurface_ *surface);
// GLOBAL: SPEL 0x4eabd8
extern IDirectDrawSurface_ *back_buffer;
// GLOBAL: SPEL 0x4eabc0
extern IDirectDrawSurface_ *third_surface;
// GLOBAL: SPEL 0x4eac08
extern int no_draw;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;

struct Rect {
    long left, top, right, bottom;
};

// GLOBAL: SPEL 0x4eabdc
extern IDirectDrawSurface_ *front_buffer;
// GLOBAL: SPEL 0x49e73c
extern int full_screen;

// FUNCTION: SPEL 0x464ef0
void flip()
{
    Rect from, to;
    long result;
    to.left = 0;
    to.top = 0;
    to.right = display_width;
    to.bottom = display_height;
    from.left = 0;
    from.top = 0;
    from.right = display_width;
    from.bottom = display_height;
    if (full_screen) {
        restore_surface(back_buffer);
        restore_surface(front_buffer);
        result = back_buffer->Flip(0, 1);
        if (result)
            fatal_error(" %s(%d) : error flipping surfaces\n", "C:\\work\\winlib\\Initlib.cpp", 403, dd_error(result));
    } else {
        restore_surface(back_buffer);
        restore_surface(front_buffer);
        result = back_buffer->Blt(&to, front_buffer, &from, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\winlib\\Initlib.cpp", 414, dd_error(result));
    }
}

// FUNCTION: SPEL 0x465970
void copy_third_to_back()
{
    if (!no_draw) {
        Rect from, to;
        to.left = 0;
        to.top = 0;
        to.right = display_width;
        to.bottom = display_height;
        from.left = 0;
        from.top = 0;
        from.right = display_width;
        from.bottom = display_height;
        restore_surface(back_buffer);
        restore_surface(third_surface);
        long result = back_buffer->Blt(&to, third_surface, &from, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\winlib\\Initlib.cpp", 641, dd_error(result));
    }
}

struct DisplayMode {
    int width;
    int height;
    int bpp;
    int lores;
    int available;
};
// GLOBAL: SPEL 0x49e748
extern DisplayMode display_modes[18];
// GLOBAL: SPEL 0x49e728
extern int display_mode;
// GLOBAL: SPEL 0x49e734
extern int display_bits;
// GLOBAL: SPEL 0x49e738
extern int init_flags;
// GLOBAL: SPEL 0x49e740
extern int init_f_49e740;

// FUNCTION: SPEL 0x464ff0
int set_init_variable(int variable, int value, int add)
{
    switch (variable) {
    case 0:
        if (value < 0 || value > 18)
            fatal_error(" %s(%d) : error predefined screen mode variable is out of bounds", "C:\\work\\winlib\\Initlib.cpp", 469);
        display_mode = value;
        display_width = display_modes[value].width;
        display_height = display_modes[value].height;
        display_bits = display_modes[value].bpp;
        no_draw = display_modes[value].lores;
        break;
    case 1:
        if (add == 1)
            init_flags |= value;
        else
            init_flags = value;
        break;
    case 2:
        init_f_49e740 = value;
        break;
    default:
        fatal_error(" %s(%d) : unknown variable (%d) requested", "C:\\work\\winlib\\Initlib.cpp", 488, variable);
    }
    return 0;
}

// GLOBAL: SPEL 0x4eac18
extern int f_4eac18;
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
struct BlitEffects {
    int size;                // +0x00
    int f04[19];
    unsigned long colour;    // +0x50
    int f54[4];
};

// FUNCTION: SPEL 0x465a20
void fill_rect(int focus, int x, int y, int x2, int y2, unsigned long colour)
{
    Rect r;
    BlitEffects effects;
    long result;
    r.left = x;
    r.right = x2;
    r.top = y;
    r.bottom = y2;
    effects.size = sizeof(effects);
    if (display_bits != 16 && display_bits != 24)
        effects.colour = colour;
    else
        effects.colour = f_4eac18 ? palette_color(colour, 24) : colour;
    switch (focus) {
    case 2:
        restore_surface(third_surface);
        result = third_surface->Blt(&r, 0, 0, 0x1000400, &effects);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\winlib\\Initlib.cpp", 776, dd_error(result));
        break;
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->Blt(&r, 0, 0, 0x1000400, &effects);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\winlib\\Initlib.cpp", 785, dd_error(result));
        break;
    case 0:
        restore_surface(back_buffer);
        result = back_buffer->Blt(&r, 0, 0, 0x1000400, &effects);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", "C:\\work\\winlib\\Initlib.cpp", 767, dd_error(result));
        break;
    }
}
