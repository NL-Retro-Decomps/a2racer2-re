// dplib.cpp: small methods of the 3D library's lights, materials and viewports, and its settings.
// The files' names are not known (viewport.inl is, by its __FILE__); this one and the names are
// ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "com.h"

#pragma auto_inline(off)

struct Colour3 {
    float r, g, b;
};

class LightObject {
public:
    void release();
    char pad00[0x58];
    IUnknown_ *light;            // +0x58
};

// A D3DMATERIAL and its interface.
class MaterialObject {
public:
    void release();
    void set_ambient(const Colour3 &c);
    void set_background(int viewport);
    void update()
    {
        if (changed) {
            changed = 0;
            material->SetMaterial(this);
        }
    }
    char pad00[0x14];
    Colour3 ambient;             // +0x14
    char pad20[0x2c];
    int ramp;                    // +0x4c the shades it gets in a palette mode
    unsigned long handle;        // +0x50
    IDirect3DMaterial_ *material; // +0x54
    int changed;                 // +0x58
    int live;                    // +0x5c 1: a change goes to Direct3D at once
};

class ViewportObject {
public:
    void put_background(unsigned long material)
    {
        long result = viewport->SetBackground(material);
        if (result)
            fatal_error(" %s(%d) : error setting material as background <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\viewport.inl", 94, d3d_error(result));
    }
    void set_background(unsigned long material);
    void release();
    char pad00[0x2c];
    IDirect3DViewport_ *viewport; // +0x2c
};

// FUNCTION: SPEL 0x42a1d0
void ViewportObject::set_background(unsigned long material)
{
    put_background(material);
}

// GLOBAL: SPEL 0x4ea9c8
extern ViewportObject ***viewports;

// FUNCTION: SPEL 0x42a210
void MaterialObject::set_background(int viewport)
{
    ramp = 1;
    changed = 1;
    update();
    (*viewports)[viewport]->put_background(handle);
}

// FUNCTION: SPEL 0x42a270
void MaterialObject::set_ambient(const Colour3 &c)
{
    ambient.r = c.r;
    ambient.g = c.g;
    ambient.b = c.b;
    changed = 1;
    if (live == 1) {
        changed = 0;
        material->SetMaterial(this);
    }
}

// FUNCTION: SPEL 0x44e6d0
void LightObject::release()
{
    if (light) {
        light->Release();
        light = 0;
    }
}

// FUNCTION: SPEL 0x44fad0
void MaterialObject::release()
{
    if (material) {
        material->Release();
        material = 0;
    }
}

// FUNCTION: SPEL 0x45d330
void ViewportObject::release()
{
    viewport->Release();
}

// GLOBAL: SPEL 0x4eabac
extern int viewports_ready;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;

// FUNCTION: SPEL 0x45ccc0
int get_active_viewport()
{
    if (!viewports_ready)
        fatal_error(" %s(%d) : viewport array not initialised\n", "VIEWPORT.CPP", 84);
    return active_viewport;
}

// GLOBAL: SPEL 0x4eac0c
extern int f_4eac0c;
// GLOBAL: SPEL 0x4eac10
extern int f_4eac10;
// GLOBAL: SPEL 0x4eac14
extern int f_4eac14;

// FUNCTION: SPEL 0x464c80
void set_4eac10(int a, int b)
{
    f_4eac0c = b;
    f_4eac10 = a;
}

// FUNCTION: SPEL 0x464d30
void set_4eac14(int n)
{
    f_4eac14 = n;
}

// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// IDirectDrawSurface as C sees it: the virtual table is read again for the second call.
struct SurfaceC;
struct SurfaceMethods {
    void *before[24];
    long (__stdcall *IsLost)(SurfaceC *surface); // +0x60
    void *m64[2];
    long (__stdcall *Restore)(SurfaceC *surface); // +0x6c
};
struct SurfaceC {
    SurfaceMethods *methods;
};
// FUNCTION: SPEL 0x465a20
void fn_465a20(int a, int x, int y, int height, int bpp, int b);

// FUNCTION: SPEL 0x465670
void restore_surface(SurfaceC *surface)
{
    if (surface->methods->IsLost(surface))
        surface->methods->Restore(surface);
}

// FUNCTION: SPEL 0x465b90
void fn_465b90(int a, int b)
{
    fn_465a20(a, 0, 0, display_width, display_height, b);
}
