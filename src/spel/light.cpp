// light.cpp: the lights. The file is named by its __FILE__ (LIGHT.CPP, 0x44d810).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#include "com.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct IDirect3DLight_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual long __stdcall SetLight(void *data) = 0;                             // +0x10
};
struct IViewport_ : IUnknown_ {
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
    virtual long __stdcall AddLight(IDirect3DLight_ *light) = 0;                 // +0x34
};
struct Viewport {
    void add_light(IDirect3DLight_ *light)
    {
        long result = viewport->AddLight(light);
        if (result)
            fatal_error(" %s(%d) : error adding light to viewport %s\n", "c:\\visual~1\\dplib\\viewport.inl", 114, d3d_error(result));
    }
    char pad00[0x2c];
    IViewport_ *viewport;    // +0x2c
};
// GLOBAL: SPEL 0x4ea9c8
extern T_ARRAY<Viewport *> *viewports;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;

struct light_t {
    int type;                // +0x00
    int f04;                 // +0x04
    char data[0x50];         // +0x08 a D3DLIGHT
    IDirect3DLight_ *light;  // +0x58
    int changed;             // +0x5c

    void update()
    {
        if (changed) {
            changed = 0;
            light->SetLight(data);
        }
    }
    void add_to(int viewport)
    {
        update();
        viewports->get_data(viewport, "c:\\visual~1\\dplib\\light.inl", 16)->add_light(light);
    }
};
struct Colour;
struct Vec;
// The kinds of light (lights3d.cpp).
class PointLight : public light_t {
public:
    // FUNCTION: SPEL 0x44e6f0
    PointLight(const Colour &c, const Vec &position);
};
class SpotLight : public light_t {
public:
    // FUNCTION: SPEL 0x44e740
    SpotLight(const Colour &c, const Vec &position, const Vec &direction, float theta, float phi);
};
class DirectionalLight : public light_t {
public:
    // FUNCTION: SPEL 0x44e7b0
    DirectionalLight(const Colour &c, const Vec &direction);
};
class ParallelLight : public light_t {
public:
    // FUNCTION: SPEL 0x44e800
    ParallelLight(const Colour &c, const Vec &position);
};

// GLOBAL: SPEL 0x4ea928
T_ARRAY<light_t *> light_ptr("light_ptr", "light_t");

// SYNTHETIC: SPEL 0x44d470
// $E4
// SYNTHETIC: SPEL 0x44d480
// $E1
// SYNTHETIC: SPEL 0x44d540
// $E3
// SYNTHETIC: SPEL 0x44d550
// $E2

// FUNCTION: SPEL 0x44d5b0
int init_lights(int n)
{
    light_ptr.init(n);
    return 0;
}

// FUNCTION: SPEL 0x44d930
int new_light();

// FUNCTION: SPEL 0x44d810
int add_light(int type, light_t *light)
{
    int i = new_light();
    light_ptr.get_data(i, "LIGHT.CPP", 49)->type = type;
    light_ptr.get_data(i, "LIGHT.CPP", 50) = light;
    return i;
}

// FUNCTION: SPEL 0x44d930
int new_light()
{
    return light_ptr.get_new();
}

class LightObject {
public:
    ~LightObject() { release(); }
    // FUNCTION: SPEL 0x44e6d0
    void release();
};

// FUNCTION: SPEL 0x44d6b0
void exit_lights()
{
    trace("exit lights\n");
    for (int i = 0; i < light_ptr.count; i++)
        if (light_ptr.get_used(i))
            delete (LightObject *)light_ptr.get_data(i, "LIGHT.CPP", 30);
    light_ptr.exit();
}

// Each of the next four makes a light, adds it to the viewport in use and gives its index. Two of the
// arguments are not used, LIKELY left from the spot light.
// FUNCTION: SPEL 0x44d9d0
int new_point_light(const Colour &c, const Vec &position, const Vec &direction)
{
    int i = new_light();
    light_ptr.get_data(i, "LIGHT.CPP", 61) = new PointLight(c, position);
    light_ptr.get_data(i, "LIGHT.CPP", 62)->type = 1;
    light_ptr.get_data(i, "LIGHT.CPP", 64)->add_to(active_viewport);
    light_ptr.get_data(i, "LIGHT.CPP", 65)->update();
    return i;
}

// FUNCTION: SPEL 0x44dce0
int new_spot_light(const Colour &c, const Vec &position, const Vec &direction)
{
    int i = new_light();
    light_ptr.get_data(i, "LIGHT.CPP", 76) = new SpotLight(c, position, direction, (float)(3.141596 / 4), (float)(3.141596 / 3));
    light_ptr.get_data(i, "LIGHT.CPP", 77)->type = 2;
    light_ptr.get_data(i, "LIGHT.CPP", 79)->add_to(active_viewport);
    light_ptr.get_data(i, "LIGHT.CPP", 80)->update();
    return i;
}

// FUNCTION: SPEL 0x44e000
int new_directional_light(const Colour &c, const Vec &position, const Vec &direction)
{
    int i = new_light();
    light_ptr.get_data(i, "LIGHT.CPP", 91) = new DirectionalLight(c, direction);
    light_ptr.get_data(i, "LIGHT.CPP", 92)->type = 4;
    light_ptr.get_data(i, "LIGHT.CPP", 94)->add_to(active_viewport);
    light_ptr.get_data(i, "LIGHT.CPP", 95)->update();
    return i;
}

// FUNCTION: SPEL 0x44e310
int new_parallel_light(const Colour &c, const Vec &position, const Vec &direction)
{
    int i = new_light();
    light_ptr.get_data(i, "LIGHT.CPP", 106) = new ParallelLight(c, position);
    light_ptr.get_data(i, "LIGHT.CPP", 107)->type = 3;
    light_ptr.get_data(i, "LIGHT.CPP", 109)->add_to(active_viewport);
    light_ptr.get_data(i, "LIGHT.CPP", 110)->update();
    return i;
}
