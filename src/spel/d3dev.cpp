// d3dev.cpp: the Direct3D device and the list of texture formats, two global objects, and the
// functions around them. d3dev.cpp and d3dev.h are named by their __FILE__; the names are ours.
#include "com.h"

#pragma auto_inline(off)

class D3Device {
public:
    // FUNCTION: SPEL 0x45f750
    D3Device();
    // FUNCTION: SPEL 0x45fa70
    ~D3Device();
    // FUNCTION: SPEL 0x4601e0
    void choose(void *surface);
    // FUNCTION: SPEL 0x460340
    void choose_type(void *surface, int type);
    void release();
    void check(int a, int b);

    char pad00[0x25c];
    IUnknown_ *device;           // +0x25c
    char pad260[0x14];
    int ready;                   // +0x274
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
void choose_device(void *surface)
{
    d3_device.choose(surface);
}

// FUNCTION: SPEL 0x45f720
void choose_device_type(void *surface, int type)
{
    d3_device.choose_type(surface, type);
}

// FUNCTION: SPEL 0x45f740
void release_device()
{
    d3_device.release();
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

class TextureFormats {
public:
    // FUNCTION: SPEL 0x461a40
    TextureFormats();
    // FUNCTION: SPEL 0x4640e0
    ~TextureFormats();
    // FUNCTION: SPEL 0x461ba0
    void find();
    char pad00[4];
};
// SYNTHETIC: SPEL 0x4619b0
// $E9
// SYNTHETIC: SPEL 0x4619c0
// $E6
// SYNTHETIC: SPEL 0x4619d0
// $E8
// SYNTHETIC: SPEL 0x4619e0
// $E7
// GLOBAL: SPEL 0x4eaaf0
TextureFormats texture_formats;

// FUNCTION: SPEL 0x4628a0
void find_texture_formats()
{
    texture_formats.find();
}
