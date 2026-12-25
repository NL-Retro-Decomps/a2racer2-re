// d3dstate.cpp: gives the 3D device all its states. In the game's D3DEV.CPP and d3dev.inl, as their
// __FILE__ says; the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "com.h"

#define D3DEV_FILE "D3DEV.CPP"
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"

struct D3DVECTOR {
    float x, y, z;
    // FUNCTION: SPEL 0x407590
    D3DVECTOR(float _x, float _y, float _z);
};
struct Matrix {
    float m[16];
};
struct IStateDevice : IUnknown_ {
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
    virtual long __stdcall SetTransform(int state, Matrix *m) = 0;               // +0x68
};
// GLOBAL: SPEL 0x4ea7fc
extern IStateDevice *d3_device_interface;

class MaterialObject {
public:
    // FUNCTION: SPEL 0x42a270
    void set_ambient(const D3DVECTOR &c);
    // FUNCTION: SPEL 0x4192c0
    void set_diffuse(const D3DVECTOR &c);
    // FUNCTION: SPEL 0x42a210
    void set_background(int viewport);
};
class MaterialArray {
public:
    // FUNCTION: SPEL 0x464920
    MaterialObject *&get_data(int i, const char *file, int line);
};
// GLOBAL: SPEL 0x4ea980
extern MaterialArray material_ptr;
// GLOBAL: SPEL 0x49b00c
extern int second_material;
// GLOBAL: SPEL 0x49b02c
extern int background_handle;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;

class D3Device {
public:
    // FUNCTION: SPEL 0x45fac0
    void set_states();
    void check_ready()
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }
    void set_world(Matrix m)
    {
        check_ready();
        world = m;
        long result = d3_device_interface->SetTransform(1, &world);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 20, d3d_error(result));
    }
    void set_view(Matrix m)
    {
        check_ready();
        view = m;
        long result = d3_device_interface->SetTransform(2, &view);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 54, d3d_error(result));
    }
    void set_projection(Matrix m)
    {
        check_ready();
        projection = m;
        long result = d3_device_interface->SetTransform(3, &projection);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 89, d3d_error(result));
    }
    void set_fog(int on)
    {
        long result;
        check_ready();
        fog = on;
        result = device->SetRenderState(0x1c, on);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 240, d3d_error(result));
        result = device->SetRenderState(0x22, fog_colour);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 243, d3d_error(result));
        result = device->SetLightState(7, *(unsigned long *)&fog_density);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 246, d3d_error(result));
        result = device->SetLightState(5, *(unsigned long *)&fog_start);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 249, d3d_error(result));
        result = device->SetLightState(6, *(unsigned long *)&fog_end);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 252, d3d_error(result));
        result = device->SetLightState(4, fog_mode);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 255, d3d_error(result));
        if (on) {
            D3DVECTOR c((fog_colour >> 16) * (1.0f / 255.0f), ((fog_colour >> 8) & 255) * (1.0f / 255.0f), (fog_colour & 255) * (1.0f / 255.0f));
            MaterialObject *m = material_ptr.get_data(second_material, D3DEV_INL, 262);
            m->set_ambient(c);
            m->set_diffuse(c);
            material_ptr.get_data(second_material, D3DEV_INL, 263)->set_background(active_viewport);
        } else if (background_handle != -1)
            material_ptr.get_data(background_handle, D3DEV_INL, 266)->set_background(active_viewport);
    }

    char pad00[0x19c];
    Matrix projection;       // +0x19c
    Matrix view;             // +0x1dc
    Matrix world;            // +0x21c
    IStateDevice *device;    // +0x25c
    int f260[5];
    int ready;               // +0x274
    int kind;                // +0x278
    int fog;                 // +0x27c
    int fog_colour;          // +0x280
    int fog_mode;            // +0x284
    float fog_density;       // +0x288
    float fog_start;         // +0x28c
    float fog_end;           // +0x290
    int texture;             // +0x294
    int perspective;         // +0x298
    int zbuffer;             // +0x29c
    int colour_key;          // +0x2a0
    int blending;            // +0x2a4
};

// FUNCTION: SPEL 0x45fac0
void D3Device::set_states()
{
    long result;
    set_projection(projection);
    set_view(view);
    set_world(world);
    result = device->SetRenderState(4, perspective);
    if (result)
            fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_FILE, 131, d3d_error(result));
    result = device->SetRenderState(0x29, colour_key);
    if (result)
            fatal_error(" %s(%d) : *COLORKEY* error setting render state <%s>\n", D3DEV_FILE, 134, d3d_error(result));
    result = device->SetRenderState(7, zbuffer);
    if (result)
            fatal_error(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", D3DEV_FILE, 137, d3d_error(result));
    result = device->SetRenderState(0x15, blending);
    if (result)
            fatal_error(" %s(%d) : *BLENDING* error setting render state <%s>\n", D3DEV_FILE, 140, d3d_error(result));
    set_fog(fog);
}
