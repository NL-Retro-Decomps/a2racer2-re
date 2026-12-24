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
