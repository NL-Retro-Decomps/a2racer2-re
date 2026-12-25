// surface.cpp: DirectDraw surfaces. The file is named by its __FILE__; the functions' names are
// ours.
#include <string.h>
#include "com.h"

// The C form of the interfaces, as DDRAW.H has it for C: the table is read again for each call
// (0x4658dd).
struct SurfaceC;
struct SurfaceMethods {
    void *slots[5];
    long (__stdcall *Blt)(SurfaceC *self, void *to, SurfaceC *from, void *part, unsigned long flags, void *effects); // +0x14
    void *slots18[19];
    long (__stdcall *Lock)(SurfaceC *self, void *part, void *description, unsigned long flags, void *event);         // +0x64
    void *slots68[6];
    long (__stdcall *Unlock)(SurfaceC *self, void *data);                                                            // +0x80
};
struct SurfaceC {
    SurfaceMethods *lpVtbl;
};
struct DirectDrawC;
struct DirectDrawMethods {
    void *slots[6];
    long (__stdcall *CreateSurface)(DirectDrawC *self, void *description, SurfaceC **surface, void *outer);          // +0x18
};
struct DirectDrawC {
    DirectDrawMethods *lpVtbl;
};

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x465670
void restore_surface(SurfaceC *surface);
// GLOBAL: SPEL 0x4eabbc
extern DirectDrawC *display_draw;
// GLOBAL: SPEL 0x4eabd8
extern SurfaceC *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern SurfaceC *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern SurfaceC *third_surface;
// GLOBAL: SPEL 0x4eabe4
extern int back_ready;
// GLOBAL: SPEL 0x4eabe8
extern int front_ready;
// GLOBAL: SPEL 0x4eabec
extern int third_ready;
// GLOBAL: SPEL 0x4eac08
extern int no_draw;

// DDSURFACEDESC (DDRAW.H).
struct PixelFormat {
    unsigned long v[8];
};
struct SurfaceDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long height;    // +0x08
    unsigned long width;     // +0x0c
    long pitch;              // +0x10
    unsigned long f14[4];
    void *data;              // +0x24
    unsigned long keys[8];   // +0x28
    PixelFormat format;      // +0x48
    unsigned long caps;      // +0x68
};
// DDBLTFX.
struct BlitEffects {
    unsigned long size;      // +0x00
    unsigned long f04[19];
    unsigned long colour;    // +0x50
    unsigned long f54[4];
};

// FUNCTION: SPEL 0x4653b0
void *lock_surface(SurfaceC *surface)
{
    SurfaceDescription d;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    restore_surface(surface);
    long result = surface->lpVtbl->Lock(surface, 0, &d, 1, 0);
    if (result)
        fatal_error(" %s(%d) : could not lock surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 33, dd_error(result));
    return d.data;
}

// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(SurfaceC *surface, long *pitch)
{
    SurfaceDescription d;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    restore_surface(surface);
    long result = surface->lpVtbl->Lock(surface, 0, &d, 1, 0);
    if (result)
        fatal_error(" %s(%d) : could not lock surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 256, dd_error(result));
    *pitch = d.pitch;
    return d.data;
}

// FUNCTION: SPEL 0x465580
void unlock_focus(int focus, void *data)
{
    SurfaceC *surface;
    switch (focus) {
    case 0:
        if (!back_ready)
            return;
        surface = back_buffer;
        break;
    case 1:
        if (!front_ready)
            return;
        surface = front_buffer;
        break;
    case 2:
        if (!third_ready)
            return;
        surface = third_surface;
        break;
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", "C:\\work\\winlib\\surface.cpp", 345, focus);
    }
    restore_surface(surface);
    long result = surface->lpVtbl->Unlock(surface, data);
    if (result)
        fatal_error(" %s(%d) : could not unlock surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 353, dd_error(result));
}

// FUNCTION: SPEL 0x465620
void unlock_surface(SurfaceC *surface, void *data)
{
    restore_surface(surface);
    long result = surface->lpVtbl->Unlock(surface, data);
    if (result)
        fatal_error(" %s(%d) : could not unlock surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 376, dd_error(result));
}

// FUNCTION: SPEL 0x465690
SurfaceC *create_surface(int width, int height)
{
    SurfaceDescription d;
    SurfaceC *surface;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 7;
    d.width = width;
    d.height = height;
    d.caps = 0x800;
    long result = display_draw->lpVtbl->CreateSurface(display_draw, &d, &surface, 0);
    if (result)
        fatal_error(" %s(%d) : could not create surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 463, dd_error(result));
    return surface;
}

// FUNCTION: SPEL 0x465710
SurfaceC *create_surface_caps(int width, int height, unsigned long caps)
{
    SurfaceDescription d;
    SurfaceC *surface;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 7;
    d.caps = caps;
    d.width = width;
    d.height = height;
    long result = display_draw->lpVtbl->CreateSurface(display_draw, &d, &surface, 0);
    if (result)
        fatal_error(" %s(%d) : could not create surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 540, dd_error(result));
    return surface;
}

// FUNCTION: SPEL 0x4657a0
SurfaceC *create_surface_format(int width, int height, unsigned long caps, const PixelFormat *format)
{
    SurfaceDescription d;
    SurfaceC *surface;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0x1007;
    d.caps = caps;
    d.width = width;
    d.height = height;
    d.format = *format;
    long result = display_draw->lpVtbl->CreateSurface(display_draw, &d, &surface, 0);
    if (result)
        fatal_error(" %s(%d) : could not create surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 833, dd_error(result));
    return surface;
}

// FUNCTION: SPEL 0x465840
int can_lock(int focus)
{
    SurfaceC *surface;
    SurfaceDescription d;
    if (no_draw && focus == 0)
        return 0;
    switch (focus) {
    case 0:
        surface = back_buffer;
        break;
    case 1:
        surface = front_buffer;
        break;
    case 2:
        surface = third_surface;
        break;
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", "C:\\work\\winlib\\surface.cpp", 1088, focus);
    }
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    restore_surface(surface);
    if (surface->lpVtbl->Lock(surface, 0, &d, 1, 0))
        return 0;
    long result = surface->lpVtbl->Unlock(surface, 0);
    return result == 0;
}

// FUNCTION: SPEL 0x465900
void clear_surface(SurfaceC *surface, unsigned long colour)
{
    BlitEffects e;
    e.size = sizeof(e);
    e.colour = colour;
    restore_surface(surface);
    long result = surface->lpVtbl->Blt(surface, 0, 0, 0, 0x1000400, &e);
    if (result)
        fatal_error(" %s(%d) : clear surface blt error error (%s).", "C:\\work\\winlib\\surface.cpp", 1129, dd_error(result));
}

// FUNCTION: SPEL 0x465420
void *lock_focus(int focus)
{
    SurfaceDescription d;
    SurfaceC *surface;
    switch (focus) {
    case 0:
        if (!back_ready)
            return 0;
        surface = back_buffer;
        break;
    case 1:
        if (!front_ready)
            return 0;
        surface = front_buffer;
        break;
    case 2:
        if (!third_ready)
            return 0;
        surface = third_surface;
        break;
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", "C:\\work\\winlib\\surface.cpp", 125, focus);
    }
    restore_surface(surface);
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    long result = surface->lpVtbl->Lock(surface, 0, &d, 1, 0);
    if (result)
        fatal_error(" %s(%d) : could not lock surface (%s)\n", "C:\\work\\winlib\\surface.cpp", 136, dd_error(result));
    return d.data;
}
