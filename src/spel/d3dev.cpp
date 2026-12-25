// d3dev.cpp: the Direct3D device and the list of texture formats, two global objects, and the
// functions around them. d3dev.cpp and d3dev.h are named by their __FILE__; the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "com.h"

#pragma auto_inline(off)

struct D3DVECTOR {
    float x, y, z;
    D3DVECTOR(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};
struct Matrix {
    float m[16];
};
// GLOBAL: SPEL 0x4ea468
extern Matrix identity;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// FUNCTION: SPEL 0x45d910
Matrix view_matrix(const D3DVECTOR &from, const D3DVECTOR &at, const D3DVECTOR &up, float roll);
// FUNCTION: SPEL 0x45d860
Matrix projection_matrix(float near_plane, float far_plane, float fov);

struct D3DDEVICEDESC {
    unsigned long dwSize;
    unsigned long d[50];
};
struct IDirect3DDevice_ : IUnknown_ {
    virtual long __stdcall GetCaps(D3DDEVICEDESC *hw, D3DDEVICEDESC *sw) = 0;     // +0x0c
};
struct IDirect3D_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual long __stdcall CreateDevice(const GUID_ &id, void *surface, IDirect3DDevice_ **device) = 0; // +0x20
};
// GLOBAL: SPEL 0x4ea9cc
extern IDirect3D_ *direct_3d;
// GLOBAL: SPEL 0x4eabd8
extern void *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern void *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern void *third_surface;

// The drivers there are.
class DeviceList {
public:
    // FUNCTION: SPEL 0x460de0
    DeviceList(int n);
    // FUNCTION: SPEL 0x460fe0
    ~DeviceList();
    char pad00[0x50];
};
// GLOBAL: SPEL 0x4803d8
extern const GUID_ IID_IDirect3DHALDevice;
// GLOBAL: SPEL 0x4803c8
extern const GUID_ IID_IDirect3DRGBDevice;
// GLOBAL: SPEL 0x4803b8
extern const GUID_ IID_IDirect3DRampDevice;
// GLOBAL: SPEL 0x49e734
extern int display_bits;

class DeviceDescription {
public:
    // FUNCTION: SPEL 0x461100
    DeviceDescription();
    // FUNCTION: SPEL 0x461130
    ~DeviceDescription();
    // FUNCTION: SPEL 0x461140
    void set(D3DDEVICEDESC *h, D3DDEVICEDESC *s);
    // FUNCTION: SPEL 0x461790
    void print();
    char pad00[0x19c];
};

class D3Device : public DeviceDescription {
public:
    // FUNCTION: SPEL 0x45f750
    D3Device();
    D3Device(int surface);
    // FUNCTION: SPEL 0x45fa70
    ~D3Device();
    int choose_any();
    int choose(int surface);
    int choose_type(int surface, int type);
    // FUNCTION: SPEL 0x45fac0
    void set_states();
    void release();
    void check(int a, int b);
    int create(GUID_ guid);
    void get_caps();
    void check_ready()
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }

    Matrix projection;           // +0x19c
    Matrix view;                 // +0x1dc
    Matrix world;                // +0x21c
    IDirect3DDevice_ *device;    // +0x25c
    GUID_ id;                    // +0x260
    int focus;                   // +0x270 the surface it draws on
    int ready;                   // +0x274
    int kind;                    // +0x278 1 the hardware, 3 RGB in software, 4 ramp
    int f27c;
    int fog_colour;              // +0x280 LIKELY, as the next four
    int fog_mode;                // +0x284
    float fog_density;           // +0x288
    float fog_start;             // +0x28c
    float fog_end;               // +0x290
    int texture;                 // +0x294 the texture that is set
    int f298, f29c, f2a0, f2a4, f2a8, f2ac, f2b0, f2b4, f2b8, f2bc;
    int shade_mode;              // +0x2c0
    int f2c4;
};
// SYNTHETIC: SPEL 0x45f6d0
// $E4
// SYNTHETIC: SPEL 0x45f6e0
// $E1
// SYNTHETIC: SPEL 0x45f6f0
// $E3
// SYNTHETIC: SPEL 0x45f700
// $E2
// GLOBAL: SPEL 0x4ea5a0
D3Device d3_device;

// FUNCTION: SPEL 0x45f710
void choose_device(int surface)
{
    d3_device.choose(surface);
}

// FUNCTION: SPEL 0x45f720
void choose_device_type(int surface, int type)
{
    d3_device.choose_type(surface, type);
}

// FUNCTION: SPEL 0x45f740
void release_device()
{
    d3_device.release();
}

// FUNCTION: SPEL 0x45f750
D3Device::D3Device()
{
    D3DVECTOR from(2.0f, 30.0f, 30.0f);
    D3DVECTOR at(0.0f, 0.0f, 0.0f);
    D3DVECTOR up(0.0f, 1.0f, 0.0f);
    ready = 0;
    focus = 0;
    view = view_matrix(from, at, up, 0.0f);
    projection = projection_matrix(10.0f, 12500.0f, pi * 0.2f);
    world = identity;
    f27c = 0;
    fog_colour = 0xffffff;
    fog_start = 3.25f;
    fog_end = 50.0f;
    fog_density = 0.8f;
    texture = -1;
    f298 = 1;
    fog_mode = 3;
    f2b8 = 0;
    f2b4 = 0;
    f2a8 = 0;
    f2c4 = 3;
    f2ac = -1;
    f29c = 1;
    f2a0 = 1;
    shade_mode = 2;
    f2b0 = 2;
    f2a4 = 1;
}

// SYNTHETIC: SPEL 0x45f8e0
// ??0D3Device@@QAE@H@Z
D3Device::D3Device(int surface)
{
    D3DVECTOR from(2.0f, 30.0f, 30.0f);
    D3DVECTOR at(0.0f, 0.0f, 0.0f);
    D3DVECTOR up(0.0f, 1.0f, 0.0f);
    ready = 0;
    focus = surface;
    view = view_matrix(from, at, up, 0.0f);
    projection = projection_matrix(10.0f, 12500.0f, pi * 0.3f);
    world = identity;
    f27c = 0;
    fog_colour = 0xffffff;
    fog_start = 3.25f;
    fog_end = 50.0f;
    fog_density = 0.8f;
    texture = -1;
    f298 = 1;
    fog_mode = 3;
    f2b8 = 0;
    f2b4 = 0;
    f2a8 = 0;
    f2c4 = 3;
    f2ac = -1;
    f29c = 1;
    f2a0 = 1;
    shade_mode = 2;
    f2b0 = 2;
    f2a4 = 1;
}

// FUNCTION: SPEL 0x45fa70
D3Device::~D3Device()
{
    release();
}

// The message gives the whole GUID for its %d.
// FUNCTION: SPEL 0x45ff70
int D3Device::create(GUID_ guid)
{
    id = guid;
    trace("Creating d3d_device with GUID:%d\n", guid);
    switch (focus) {
    case 0:
        return direct_3d->CreateDevice(guid, back_buffer, &device);
    case 1:
        return direct_3d->CreateDevice(guid, front_buffer, &device);
    case 2:
        return direct_3d->CreateDevice(guid, third_surface, &device);
    default:
        fatal_error(" %s(%d) : Illegal focus for 3d device\n", "D3DEV.CPP", 179);
    }
    return 0;
}

// FUNCTION: SPEL 0x460480
void D3Device::get_caps()
{
    D3DDEVICEDESC hw;
    D3DDEVICEDESC sw;
    check_ready();
    hw.dwSize = sizeof(hw);
    sw.dwSize = sizeof(sw);
    long result = device->GetCaps(&hw, &sw);
    if (result)
        fatal_error(" %s(%d) : error getting device caps <%s>\n", "D3DEV.CPP", 302, d3d_error(result));
    set(&hw, &sw);
    print();
}

// FUNCTION: SPEL 0x460060
int D3Device::choose_any()
{
    DeviceList list(100);
    long result;
    if (display_bits > 8) {
        kind = 1;
        result = create(IID_IDirect3DHALDevice);
        if (result) {
            kind = 3;
            result = create(IID_IDirect3DRGBDevice);
            if (result)
                fatal_error(" %s(%d) : error creating 3d device <%s>\n", "D3DEV.CPP", 201, d3d_error(result));
        }
    } else {
        kind = 4;
        f2b0 = 1;
        result = create(IID_IDirect3DRampDevice);
        if (result)
            fatal_error(" %s(%d) : error creating 3d device <%s>\n", "D3DEV.CPP", 208, d3d_error(result));
    }
    ready = 1;
    get_caps();
    set_states();
    return 1;
}

// FUNCTION: SPEL 0x4601e0
int D3Device::choose(int surface)
{
    DeviceList list(100);
    focus = surface;
    long result;
    if (display_bits > 8) {
        kind = 1;
        result = create(IID_IDirect3DHALDevice);
        if (result) {
            kind = 3;
            result = create(IID_IDirect3DRGBDevice);
            if (result)
                return 0;
        }
    } else {
        kind = 4;
        f2b0 = 1;
        result = create(IID_IDirect3DRampDevice);
        if (result)
            return 0;
    }
    ready = 1;
    get_caps();
    set_states();
    return 1;
}

// FUNCTION: SPEL 0x460340
int D3Device::choose_type(int surface, int type)
{
    focus = surface;
    kind = type;
    switch (type) {
    case 1:
        if (create(IID_IDirect3DHALDevice))
            return 0;
        break;
    case 3:
        if (create(IID_IDirect3DRGBDevice))
            return 0;
        break;
    case 4:
        if (create(IID_IDirect3DRampDevice))
            return 0;
        break;
    default:
        fatal_error(" %s(%d) : requested unknown device type\n", "D3DEV.CPP", 270);
    }
    ready = 1;
    get_caps();
    set_states();
    return 1;
}

// FUNCTION: SPEL 0x460450
void D3Device::release()
{
    if (ready == 1) {
        device->Release();
        ready = 0;
    }
}

// FUNCTION: SPEL 0x4610f0
int __stdcall fn_4610f0(int a)
{
    return 0;
}

// FUNCTION: SPEL 0x463b90
void D3Device::check(int a, int b)
{
    if (ready != 1)
        fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
}
