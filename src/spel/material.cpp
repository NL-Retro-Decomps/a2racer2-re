// material.cpp: the materials. The file is named by its __FILE__ (MATERIAL.CPP, 0x44e990).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#include "com.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

#define MATERIAL_INL "c:\\visual~1\\dplib\\material.inl"
#define VIEWPORT_INL "c:\\visual~1\\dplib\\viewport.inl"
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
#define D3DEV_H_ "c:\\visual~1\\dplib\\d3dev.h"

struct IMaterial_ : IUnknown_ {
    virtual long __stdcall SetMaterial(void *material) = 0;                      // +0x0c
    virtual void __stdcall m10() = 0;
    virtual long __stdcall GetHandle(void *device, unsigned long *handle) = 0;   // +0x14
};
struct IDirect3DC : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual long __stdcall CreateMaterial(IMaterial_ **material, void *outer) = 0; // +0x14
};
struct IViewportC : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual long __stdcall SetBackground(unsigned long material) = 0;            // +0x20
};
struct IDeviceC : IUnknown_ {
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
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual long __stdcall SetLightState(int state, unsigned long value) = 0;    // +0x64
};
struct Colour3 {
    float r, g, b;
};
struct Texture {
    unsigned long handle;    // +0x00
    char pad04[0x44];
};
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);

class Viewport {
public:
    void set_background(unsigned long material)
    {
        long result = viewport->SetBackground(material);
        if (result)
            fatal_error(" %s(%d) : error setting material as background <%s>\n", VIEWPORT_INL, 94, d3d_error(result));
    }
    char pad00[0x2c];
    IViewportC *viewport;    // +0x2c
};
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<Texture> d3d_texture_list;
// GLOBAL: SPEL 0x4ea9c8
extern T_ARRAY<Viewport *> *viewports;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;
// GLOBAL: SPEL 0x4ea868
extern Colour3 colour_full_white;
// GLOBAL: SPEL 0x4ea9cc
extern IDirect3DC *direct_3d;
// GLOBAL: SPEL 0x4ea7fc
extern IDeviceC *d3_device_interface;
// GLOBAL: SPEL 0x4ea814
extern int device_ready;
// GLOBAL: SPEL 0x4ea84c
extern int device_material;
// FUNCTION: SPEL 0x45a460
int load_single_texture(const char *name);

// A D3DMATERIAL and its interface.
class material_t {
public:
    // FUNCTION: SPEL 0x44f9c0
    material_t();
    // FUNCTION: SPEL 0x44fad0
    ~material_t();
    // FUNCTION: SPEL 0x41b230
    long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    // FUNCTION: SPEL 0x41e710
    void set_texture(const unsigned long &t)
    {
        texture = t;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_diffuse(const Colour3 &c)
    {
        diffuse.r = c.r;
        diffuse.g = c.g;
        diffuse.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_ambient(const Colour3 &c)
    {
        ambient.r = c.r;
        ambient.g = c.g;
        ambient.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_background(int viewport)
    {
        ramp = 1;
        changed = 1;
        update();
        viewports->get_data(viewport, MATERIAL_INL, 50)->set_background(handle);
    }
    void set_texture_index(int i)
    {
        texture_index = i;
        set_texture(d3d_texture_list.get_data(i, MATERIAL_INL, 192).handle);
    }

    int size;                // +0x00
    Colour3 diffuse;         // +0x04
    float diffuse_a;         // +0x10
    Colour3 ambient;         // +0x14
    float ambient_a;         // +0x20
    float specular[4];       // +0x24
    float emissive[4];       // +0x34
    float power;             // +0x44
    unsigned long texture;   // +0x48
    int ramp;                // +0x4c the shades it gets in a palette mode
    unsigned long handle;    // +0x50
    IMaterial_ *material;    // +0x54
    int changed;             // +0x58 the interface does not know it yet
    int live;                // +0x5c 1: a change goes to Direct3D at once
    int texture_index;       // +0x60
    int kind;                // +0x64 2 a background, 3 with a texture, 4 a colour
};
// The two kinds with a texture: by its file or by its index in the texture list.
class Background : public material_t {
public:
    Background(const char *name, int viewport);
    Background(int texture, int viewport);
};
class Textured : public material_t {
public:
    Textured(const char *name);
    Textured(int texture);
};

// GLOBAL: SPEL 0x4ea980
T_ARRAY<material_t *> material_ptr("material_ptr", "material_t");
// GLOBAL: SPEL 0x49b008
extern int current_material;
// GLOBAL: SPEL 0x49b00c
extern int second_material;

inline void device_set_material(int m)
{
    if (device_ready != 1)
        fatal_error(" %s(%d) : device was not initialised\n", D3DEV_H_, 175);
    if (device_material != m) {
        device_material = m;
        long result = d3_device_interface->SetLightState(1, material_ptr.get_data(m, D3DEV_INL, 408)->handle);
        if (result)
            fatal_error(" %s(%d) : *MATERIAL* error setting light state <%s>\n", D3DEV_INL, 409, d3d_error(result));
    }
}

// SYNTHETIC: SPEL 0x44e850
// $E4
// SYNTHETIC: SPEL 0x44e860
// $E1
// SYNTHETIC: SPEL 0x44e920
// $E3
// SYNTHETIC: SPEL 0x44e930
// $E2

// FUNCTION: SPEL 0x44f620
int new_plain_material();

// FUNCTION: SPEL 0x44e990
void init_materials(int n)
{
    material_ptr.init(n);
    current_material = new_plain_material();
    second_material = new_plain_material();
    material_ptr.get_data(current_material, "MATERIAL.CPP", 24);
    device_set_material(current_material);
}

// FUNCTION: SPEL 0x44ec20
void exit_materials()
{
    material_ptr.exit();
}

// FUNCTION: SPEL 0x44ee00
int new_material();
// FUNCTION: SPEL 0x44ec80
int new_background(const char *name)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 44) = new Background(name, active_viewport);
    material_ptr.get_data(i, "MATERIAL.CPP", 45)->kind = 2;
    return i;
}

// FUNCTION: SPEL 0x44ee00
int new_material()
{
    return material_ptr.get_new();
}

// FUNCTION: SPEL 0x44eea0
int new_background_for(const char *name, int viewport)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 54) = new Background(name, viewport);
    material_ptr.get_data(i, "MATERIAL.CPP", 55)->kind = 2;
    return i;
}

// FUNCTION: SPEL 0x44f020
int set_active_background(int texture)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 65) = new Background(texture, active_viewport);
    material_ptr.get_data(i, "MATERIAL.CPP", 66)->kind = 2;
    return i;
}

// FUNCTION: SPEL 0x44f1a0
int set_background(int texture, int viewport)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 76) = new Background(texture, viewport);
    material_ptr.get_data(i, "MATERIAL.CPP", 77)->kind = 2;
    return i;
}

// FUNCTION: SPEL 0x44f320
int new_textured_material(const char *name)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 87) = new Textured(name);
    material_ptr.get_data(i, "MATERIAL.CPP", 88)->kind = 3;
    return i;
}

// FUNCTION: SPEL 0x44f4a0
int new_material_of_texture(int texture)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 98) = new Textured(texture);
    material_ptr.get_data(i, "MATERIAL.CPP", 99)->kind = 3;
    return i;
}

// FUNCTION: SPEL 0x44f620
int new_plain_material()
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 110) = new material_t;
    material_ptr.get_data(i, "MATERIAL.CPP", 111)->set_ambient(colour_full_white);
    material_ptr.get_data(i, "MATERIAL.CPP", 112)->set_diffuse(colour_full_white);
    material_ptr.get_data(i, "MATERIAL.CPP", 113)->update();
    return i;
}

// FUNCTION: SPEL 0x44f8a0
int add_material(int kind, material_t *m)
{
    int i = new_material();
    material_ptr.get_data(i, "MATERIAL.CPP", 125)->kind = kind;
    material_ptr.get_data(i, "MATERIAL.CPP", 126) = m;
    return i;
}

// FUNCTION: SPEL 0x44f9c0
material_t::material_t()
{
    long result;
    kind = 4;
    live = 1;
    material = 0;
    texture_index = -1;
    changed = 0;
    memset(this, 0, 0x50);
    size = 0x50;
    diffuse.r = 1.0f;
    diffuse.g = 1.0f;
    diffuse.b = 1.0f;
    ambient.r = 1.0f;
    ambient.g = 1.0f;
    ambient.b = 1.0f;
    ramp = 16;
    result = direct_3d->CreateMaterial(&material, 0);
    if (result)
        fatal_error(" %s(%d) : error creating material %s\n", "MATERIAL.CPP", 154, d3d_error(result));
    result = material->SetMaterial(this);
    if (result)
        fatal_error(" %s(%d) : error setting material %s\n", "MATERIAL.CPP", 157, d3d_error(result));
    IDeviceC *device = d3_device_interface;
    result = material->GetHandle(device, &handle);
    if (result)
        fatal_error(" %s(%d) : error getting material handle %s\n", "MATERIAL.CPP", 160, d3d_error(result));
    changed = 1;
    update();
}

// SYNTHETIC: SPEL 0x44faf0
// ??0Background@@QAE@PBDH@Z
Background::Background(const char *name, int viewport)
{
    kind = 2;
    set_texture_index(load_single_texture(name));
    set_diffuse(colour_full_white);
    set_ambient(colour_full_white);
    set_background(viewport);
    update();
}

// SYNTHETIC: SPEL 0x44fcc0
// ??0Background@@QAE@HH@Z
Background::Background(int texture, int viewport)
{
    kind = 2;
    set_texture_index(texture);
    set_diffuse(colour_full_white);
    set_ambient(colour_full_white);
    set_background(viewport);
    update();
}

// SYNTHETIC: SPEL 0x44fe80
// ??0Textured@@QAE@PBD@Z
Textured::Textured(const char *name)
{
    kind = 3;
    set_texture_index(load_single_texture(name));
    set_diffuse(colour_full_white);
    set_ambient(colour_full_white);
    update();
}

// SYNTHETIC: SPEL 0x450000
// ??0Textured@@QAE@H@Z
Textured::Textured(int texture)
{
    kind = 3;
    set_texture_index(texture);
    set_diffuse(colour_full_white);
    set_ambient(colour_full_white);
    update();
}

// GLOBAL: SPEL 0x4eabac
extern int viewports_ready;
// GLOBAL: SPEL 0x49b028
extern int background_material;
// GLOBAL: SPEL 0x49b02c
extern int background_handle;

// Shows another texture behind the scene. In the game's VIEWPORT.CPP.
// FUNCTION: SPEL 0x45cef0
void change_background(int texture)
{
    if (!viewports_ready)
        fatal_error(" %s(%d) : viewport array not initialised\n", "VIEWPORT.CPP", 127);
    if (background_material != texture) {
        background_material = texture;
        if (background_handle == -1)
            background_handle = set_background(background_material, active_viewport);
        else {
            material_ptr.get_data(background_handle, "VIEWPORT.CPP", 137)->set_texture_index(background_material);
            material_ptr.get_data(background_handle, "VIEWPORT.CPP", 138)->set_background(active_viewport);
        }
    }
}
