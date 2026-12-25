// d3dlib.cpp: the Direct3D object and the display's surface. The file is named by its __FILE__;
// the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4eab78
extern int d3dlib_4eab78;
// GLOBAL: SPEL 0x4eabc4
extern IUnknown_ *direct_draw;
// GLOBAL: SPEL 0x4ea9cc
extern IUnknown_ *direct_3d;
// GLOBAL: SPEL 0x480398
extern const GUID_ IID_IDirect3D2_;
// GLOBAL: SPEL 0x4eab74
extern int has_zbuffer;
// GLOBAL: SPEL 0x4ea54c
extern IDirectDrawSurface_ *zbuffer;

// FUNCTION: SPEL 0x44c750
void set_4eab78(int n)
{
    d3dlib_4eab78 = n;
}

// FUNCTION: SPEL 0x44c760
void create_d3d()
{
    long result = direct_draw->QueryInterface(IID_IDirect3D2_, (void **)&direct_3d);
    if (result)
        fatal_error(" %s(%d) : D3DError : %s\n", "D3DLIB.CPP", 34, d3d_error(result));
}

// FUNCTION: SPEL 0x44c7a0
void release_d3d()
{
    direct_3d->Release();
}

// FUNCTION: SPEL 0x44cc30
void release_zbuffer()
{
    if (has_zbuffer) {
        zbuffer->Release();
        has_zbuffer = 0;
    }
}

// FUNCTION: SPEL 0x44cc50
void restore_zbuffer()
{
    if (has_zbuffer && zbuffer->IsLost())
        zbuffer->Restore();
}

// GLOBAL: SPEL 0x4eabbc
extern IDirectDraw_ *display_draw;
// The back buffers with the method that takes the z-buffer.
struct IAttachSurface_ : IUnknown_ {
    virtual long __stdcall AddAttachedSurface(IDirectDrawSurface_ *surface) = 0; // +0x0c
};
// GLOBAL: SPEL 0x4eabd8
extern IAttachSurface_ *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern IAttachSurface_ *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern IAttachSurface_ *third_surface;
struct SurfaceDescription {
    int size;                // +0x00
    int flags;               // +0x04
    int height;              // +0x08
    int width;               // +0x0c
    int f10, f14;
    int zbuffer_bits;        // +0x18
    int f1c[19];
    int caps;                // +0x68
};

// FUNCTION: SPEL 0x44c930
int create_zbuffer(int focus, int bits, int width, int height)
{
    SurfaceDescription d;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0x47;
    d.caps = 0x20000;
    d.height = height;
    d.width = width;
    d.zbuffer_bits = bits;
    if (focus == 2)
        d.caps |= 0x800;
    long result = display_draw->CreateSurface(&d, &zbuffer, 0);
    if (result)
        fatal_error(" %s(%d) : D3DError Z-buffer creation : %s\n", "D3DLIB.CPP", 138, d3d_error(result));
    switch (focus) {
    case 0:
        result = back_buffer->AddAttachedSurface(zbuffer);
        if (result)
            fatal_error(" %s(%d) : D3DError Z-buffer attachment to screen: %s\n", "D3DLIB.CPP", 149, d3d_error(result));
        break;
    case 1:
        result = front_buffer->AddAttachedSurface(zbuffer);
        if (result)
            fatal_error(" %s(%d) : D3DError Z-buffer attachment to backscreen: %s\n", "D3DLIB.CPP", 156, d3d_error(result));
        break;
    case 2:
        result = third_surface->AddAttachedSurface(zbuffer);
        if (result)
            fatal_error(" %s(%d) : D3DError Z-buffer attachment to bufferscreen: %s\n", "D3DLIB.CPP", 163, d3d_error(result));
        break;
    default:
        fatal_error(" %s(%d) : Illegal focus for z-buffer\n", "D3DLIB.CPP", 168);
    }
    has_zbuffer = 1;
    return 1;
}

// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x49e734
extern int display_bits;
// GLOBAL: SPEL 0x4eace0
extern unsigned char *palette_entries;
// FUNCTION: SPEL 0x450280
void init_angle_tables(int n);
// FUNCTION: SPEL 0x45f710
void choose_device(int surface);
// FUNCTION: SPEL 0x45f720
void choose_device_type(int surface, int type);
// FUNCTION: SPEL 0x469d10
int set_palette(void *entries, int from, int count);
// FUNCTION: SPEL 0x4628a0
void find_texture_formats();
// FUNCTION: SPEL 0x4629f0
void select_texture_format(int kind);
// FUNCTION: SPEL 0x44d5b0
int init_lights(int n);
// FUNCTION: SPEL 0x44e990
void init_materials(int n);
// FUNCTION: SPEL 0x45c870
void init_viewports(int n);
// FUNCTION: SPEL 0x45cae0
int new_viewport();
// FUNCTION: SPEL 0x45cbe0
void use_viewport(int i);
// FUNCTION: SPEL 0x44cab0
int clear_viewport();

// FUNCTION: SPEL 0x44c7b0
int init_d3d(int focus, int lights, int materials, int angles)
{
    init_angle_tables(angles);
    create_d3d();
    trace("init z-buffer\n");
    if (!create_zbuffer(focus, 16, display_width, display_height))
        fatal_error(" %s(%d) : D3D : Error creating Z-buffer \n", "D3DLIB.CPP", 62);
    trace("z-buffer initialized : %d\n", has_zbuffer);
    trace("init d3d device\n");
    if (d3dlib_4eab78)
        choose_device_type(focus, 3);
    else
        choose_device(focus);
    trace("setting palette\n");
    set_palette(palette_entries, 0, 256);
    trace("enum texture formats\n");
    find_texture_formats();
    if (display_bits > 8)
        select_texture_format(3);
    else
        select_texture_format(2);
    trace("init lights\n");
    init_lights(lights);
    trace("init materials\n");
    init_materials(materials);
    trace("init viewport\n");
    init_viewports(10);
    trace("add a viewport\n");
    use_viewport(new_viewport());
    trace("init viewport ok\n");
    trace("clear z-buffer\n");
    clear_viewport();
    trace("clear z-buffer ok\n");
    return 1;
}
