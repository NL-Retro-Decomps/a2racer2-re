// tr_fog.cpp: turns the fog of the 3D card on for a race and off again at trigger 17 (0x429b20). The
// file's name and the functions' are ours.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "spel.h"
#include "com.h"

// The parts of d3dev.h that are used here; a name more in that header changes the code of other files.
struct IDirect3DDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual long __stdcall SetLightState(int state, unsigned long value) = 0;    // +0x64
};
struct D3Device {
    char pad00[0x25c];
    IDirect3DDevice_ *device;     // +0x25c
    char pad260[0x1c];
    int fog;                 // +0x27c 1 when there is fog
    int fog_colour;          // +0x280
    int fog_mode;            // +0x284
    float fog_density;       // +0x288
    float fog_start;         // +0x28c
    float fog_end;           // +0x290
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);

struct Colour3 {
    float r, g, b;
};
class ViewportObject {
public:
    // FUNCTION: SPEL 0x42a1d0
    void set_background(unsigned long material)
    {
        long result = viewport->SetBackground(material);
        if (result)
            fatal_error(" %s(%d) : error setting material as background <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\viewport.inl", 94, d3d_error(result));
    }
    char pad00[0x2c];
    IDirect3DViewport_ *viewport; // +0x2c
};
// GLOBAL: SPEL 0x4ea9c8
extern T_ARRAY<ViewportObject *> *viewports;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;

// A D3DMATERIAL and its interface.
class MaterialObject {
public:
    int size;                    // +0x00
    Colour3 diffuse;             // +0x04
    float diffuse_a;             // +0x10
    Colour3 ambient;             // +0x14
    char pad20[0x2c];
    int ramp;                    // +0x4c the shades it gets in a palette mode
    unsigned long handle;        // +0x50
    IDirect3DMaterial_ *material; // +0x54
    int changed;                 // +0x58
    int live;                    // +0x5c 1: a change goes to Direct3D at once

    // FUNCTION: SPEL 0x41b230
    long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    // FUNCTION: SPEL 0x42a210
    void set_background(int viewport)
    {
        ramp = 1;
        changed = 1;
        update();
        (*viewports)[viewport]->set_background(handle);
    }
    // FUNCTION: SPEL 0x42a270
    void set_ambient(const Colour3 &c)
    {
        ambient.r = c.r;
        ambient.g = c.g;
        ambient.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
    // FUNCTION: SPEL 0x4192c0
    void set_diffuse(const Colour3 &c)
    {
        diffuse.r = c.r;
        diffuse.g = c.g;
        diffuse.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<MaterialObject *> material_ptr;
// The material of the background, LIKELY.
// GLOBAL: SPEL 0x49b00c
extern int second_material;
// GLOBAL: SPEL 0x49b02c
extern int background_handle;

inline void colour_background()
{
    Colour3 c;
    float r = (float)(d3_device.fog_colour >> 16);
    float g = (float)((d3_device.fog_colour >> 8) & 255);
    float b = (float)(d3_device.fog_colour & 255);
    // Leaves no code, but makes the compiler work out the three before it uses them.
    if (r == 0)
        r = r;
    c.r = r * (1.0f / 255.0f);
    c.g = g * (1.0f / 255.0f);
    c.b = b * (1.0f / 255.0f);
    MaterialObject *m = material_ptr[second_material];
    m->set_ambient(c);
    m->set_diffuse(c);
}

inline void set_fog(int on)
{
    long result;
    d3_device.fog = on;
    result = d3_device.device->SetRenderState(0x1c, on);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 240, d3d_error(result));
    result = d3_device.device->SetRenderState(0x22, d3_device.fog_colour);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 243, d3d_error(result));
    result = d3_device.device->SetLightState(7, *(unsigned long *)&d3_device.fog_density);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 246, d3d_error(result));
    result = d3_device.device->SetLightState(5, *(unsigned long *)&d3_device.fog_start);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 249, d3d_error(result));
    result = d3_device.device->SetLightState(6, *(unsigned long *)&d3_device.fog_end);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 252, d3d_error(result));
    result = d3_device.device->SetLightState(4, d3_device.fog_mode);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 255, d3d_error(result));
    if (on) {
        colour_background();
        int viewport = active_viewport;
        MaterialObject *m = material_ptr[second_material];
        m->ramp = 1;
        m->changed = 1;
        m->update();
        (*viewports)[viewport]->set_background(m->handle);
    } else if (background_handle != -1)
        material_ptr[background_handle]->set_background(active_viewport);
}
inline void set_fog_colour(int colour)
{
    d3_device.fog_colour = colour;
    if (d3_device.fog) {
        long result = d3_device.device->SetRenderState(0x22, colour);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 122, d3d_error(result));
        colour_background();
    }
}
inline void set_fog_start(float distance)
{
    d3_device.fog_start = distance;
    if (d3_device.fog) {
        long result = d3_device.device->SetLightState(5, *(unsigned long *)&d3_device.fog_start);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 168, d3d_error(result));
    }
}
inline void set_fog_end(float distance)
{
    d3_device.fog_end = distance;
    if (d3_device.fog) {
        long result = d3_device.device->SetLightState(6, *(unsigned long *)&d3_device.fog_end);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 184, d3d_error(result));
    }
}

// GLOBAL: SPEL 0x4dc9a0
extern int f_4dc9a0;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;

// Trigger 17: the player leaves the fog.
// FUNCTION: SPEL 0x429b20
void trigger_17(int object)
{
    if (player_object == object) {
        set_fog(0);
        set_fog_colour(0xc8c8ff);
        set_fog_start(3.5f);
        set_fog_end(1000.0f);
        f_4dc9a0 = 0;
    }
}

// FUNCTION: SPEL 0x429e30
void init_fog()
{
    if (f_4d9aac) {
        set_fog(1);
        set_fog_colour(0xb4b4c8);
        set_fog_start(3.5f);
        set_fog_end(1000.0f);
    }
}
