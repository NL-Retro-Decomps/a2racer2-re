// d3dinl.cpp: inline functions of the 3D library's d3dev.inl and of its materials that the game
// calls. d3dev.inl is named by its __FILE__; this file's name and the methods' are ours.
#include "com.h"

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
};

class DeviceStates {
public:
    void set_shade_mode(int mode);
    void set_blending(int mode);
    void set_filtering(int linear);

    char pad00[0x25c];
    IDirect3DDevice_ *device;    // +0x25c
    char pad260[0x44];
    int blending;                // +0x2a4
    char pad2a8[0xc];
    int filtering;               // +0x2b4
    char pad2b8[8];
    int shade_mode;              // +0x2c0
};

// FUNCTION: SPEL 0x4243f0
void DeviceStates::set_shade_mode(int mode)
{
    if (shade_mode != mode) {
        shade_mode = mode;
        long result = device->SetRenderState(9, mode);
        if (result)
            fatal_error(" %s(%d) : *SHADE MODE* error setting light state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 442, d3d_error(result));
    }
}

// FUNCTION: SPEL 0x424440
void DeviceStates::set_blending(int mode)
{
    if (blending != mode) {
        blending = mode;
        long result = device->SetRenderState(21, mode);
        if (result)
            fatal_error(" %s(%d) : *BLENDING* error setting render state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 565, d3d_error(result));
    }
}

// FUNCTION: SPEL 0x41b250
void DeviceStates::set_filtering(int linear)
{
    long result;
    if (filtering != linear) {
        filtering = linear;
        if (linear == 0) {
            result = device->SetRenderState(17, 1);
            if (result)
                fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 354, d3d_error(result));
            result = device->SetRenderState(18, 1);
            if (result)
                fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 357, d3d_error(result));
        } else {
            result = device->SetRenderState(17, 2);
            if (result)
                fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 361, d3d_error(result));
            result = device->SetRenderState(18, 2);
            if (result)
                fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl", 364, d3d_error(result));
        }
    }
}

struct Colour3 {
    float r, g, b;
};
// A D3DMATERIAL and its interface.
class Material {
public:
    void set_diffuse(const Colour3 &c);
    void set_texture(const unsigned long &t);
    long update();

    int size;                    // +0x00
    Colour3 diffuse;             // +0x04
    char pad10[0x38];
    unsigned long texture;       // +0x48
    char pad4c[8];
    IDirect3DMaterial_ *material; // +0x54
    int changed;                 // +0x58
    int live;                    // +0x5c
};

// FUNCTION: SPEL 0x4192c0
void Material::set_diffuse(const Colour3 &c)
{
    diffuse.r = c.r;
    diffuse.g = c.g;
    diffuse.b = c.b;
    changed = 1;
    if (live == 1) {
        changed = 0;
        material->SetMaterial(this);
    }
}

// FUNCTION: SPEL 0x41b230
long Material::update()
{
    if (changed) {
        changed = 0;
        return material->SetMaterial(this);
    }
    return 0;
}

// FUNCTION: SPEL 0x41e710
void Material::set_texture(const unsigned long &t)
{
    texture = t;
    changed = 1;
    if (live == 1) {
        changed = 0;
        material->SetMaterial(this);
    }
}
