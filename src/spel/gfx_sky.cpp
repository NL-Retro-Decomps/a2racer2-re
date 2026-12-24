// gfx_sky.cpp: gives the sky's surface back. The file is named by its __FILE__; the names are ours.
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
