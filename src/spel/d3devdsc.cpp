// d3devdsc.cpp: a Direct3D device's description, the hardware one or the software one. The file
// is named by its __FILE__, "D3DEVDSC.CPP".
// COMPILED AS: D3DEVDSC.CPP
// The names of the class, its members and its methods are ours; the structure is DirectX 5's
// D3DDEVICEDESC, its names from D3DCAPS.H.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <string.h>

void trace(const char *fmt, ...);
void fatal_error(const char *fmt, ...);

// Built like the input library, without /Ob2: it calls its own is_hardware().
#pragma auto_inline(off)

struct D3DPRIMCAPS {
    unsigned long d[14];
};

struct D3DDEVICEDESC {
    unsigned long dwSize;              // +0x00
    unsigned long dwFlags;             // +0x04 which members are valid, D3DDD_*
    unsigned long dcmColorModel;       // +0x08 1 D3DCOLOR_MONO, 2 D3DCOLOR_RGB
    unsigned long dwDevCaps;           // +0x0c
    unsigned long dtcTransformCaps[2]; // +0x10
    int bClipping;                     // +0x18
    unsigned long dlcSize;             // +0x1c dlcLightingCaps
    unsigned long dlcCaps;             // +0x20 1 point, 2 spot, 4 directional, 8 parallel
    unsigned long dlcLightingModel;    // +0x24
    unsigned long dlcNumLights;        // +0x28
    D3DPRIMCAPS dpcLineCaps;           // +0x2c
    D3DPRIMCAPS dpcTriCaps;            // +0x64
    unsigned long dwDeviceRenderBitDepth;  // +0x9c DDBD_*
    unsigned long dwDeviceZBufferBitDepth; // +0xa0
    unsigned long dwMaxBufferSize;     // +0xa4
    unsigned long dwMaxVertexCount;    // +0xa8
    unsigned long dwMinTextureWidth;   // +0xac
    unsigned long dwMinTextureHeight;  // +0xb0
    unsigned long dwMaxTextureWidth;   // +0xb4
    unsigned long dwMaxTextureHeight;  // +0xb8
    unsigned long dwStipple[4];        // +0xbc
};

class DeviceDescription {
public:
    DeviceDescription();
    ~DeviceDescription();
    void set(D3DDEVICEDESC *h, D3DDEVICEDESC *s);
    int is_hardware();
    int is_software();
    int min_texture_width();
    int max_texture_width();
    int min_texture_height();
    int max_texture_height();
    int system_textures();
    int video_textures();
    int clipping();
    int is_mono();
    int is_rgb();
    int zbuffer_depth();
    int renders(int bpp);
    int light_count();
    int directional_lights();
    int parallel_lights();
    int point_lights();
    int spot_lights();
    void print();

    D3DDEVICEDESC hw;                  // +0x000
    D3DDEVICEDESC sw;                  // +0x0cc
    int valid;                         // +0x198
};

// " %s(%d) : error description is not available\n", one copy for the file.
// GLOBAL: SPEL 0x49e6b8
extern const char description_missing[];

// FUNCTION: SPEL 0x461100
DeviceDescription::DeviceDescription()
{
    memset(&hw, 0, sizeof(hw));
    memset(&sw, 0, sizeof(sw));
    valid = 0;
}

// FUNCTION: SPEL 0x461130
DeviceDescription::~DeviceDescription()
{
}

// FUNCTION: SPEL 0x461140
void DeviceDescription::set(D3DDEVICEDESC *h, D3DDEVICEDESC *s)
{
    hw = *h;
    sw = *s;
    valid = 1;
}

// FUNCTION: SPEL 0x461180
int DeviceDescription::is_hardware()
{
    return hw.dwFlags != 0;
}

// FUNCTION: SPEL 0x461190
int DeviceDescription::is_software()
{
    return hw.dwFlags == 0;
}

// FUNCTION: SPEL 0x4611a0
int DeviceDescription::min_texture_width()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 49);
    if (is_hardware())
        return hw.dwMinTextureWidth;
    else
        return sw.dwMinTextureWidth;
}

// FUNCTION: SPEL 0x4611e0
int DeviceDescription::max_texture_width()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 60);
    if (is_hardware())
        return hw.dwMaxTextureWidth;
    else
        return sw.dwMaxTextureWidth;
}

// FUNCTION: SPEL 0x461220
int DeviceDescription::min_texture_height()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 72);
    if (is_hardware())
        return hw.dwMinTextureHeight;
    else
        return sw.dwMinTextureHeight;
}

// FUNCTION: SPEL 0x461260
int DeviceDescription::max_texture_height()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 83);
    if (is_hardware())
        return hw.dwMaxTextureHeight;
    else
        return sw.dwMaxTextureHeight;
}

// FUNCTION: SPEL 0x4612a0
int DeviceDescription::system_textures()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 95);
    if (is_hardware()) {
        if (hw.dwFlags & 2)
            return hw.dwDevCaps & 0x100;
    } else {
        if (sw.dwFlags & 2)
            return sw.dwDevCaps & 0x100;
    }
    return -1;
}

// FUNCTION: SPEL 0x461300
int DeviceDescription::video_textures()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 111);
    if (is_hardware()) {
        if (hw.dwFlags & 2)
            return hw.dwDevCaps & 0x200;
    } else {
        if (sw.dwFlags & 2)
            return sw.dwDevCaps & 0x200;
    }
    return -1;
}

// FUNCTION: SPEL 0x461360
int DeviceDescription::clipping()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 127);
    if (is_hardware()) {
        if (hw.dwFlags & 0x10)
            return hw.bClipping;
    } else {
        if (sw.dwFlags & 0x10)
            return sw.bClipping;
    }
    return -1;
}

// FUNCTION: SPEL 0x4613b0
int DeviceDescription::is_mono()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 143);
    if (is_hardware()) {
        if (hw.dwFlags & 1)
            return hw.dcmColorModel == 1;
    } else {
        if (sw.dwFlags & 1)
            return sw.dcmColorModel == 1;
    }
    return -1;
}

// FUNCTION: SPEL 0x461420
int DeviceDescription::is_rgb()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 159);
    if (is_hardware()) {
        if (hw.dwFlags & 1)
            return hw.dcmColorModel == 2;
    } else {
        if (sw.dwFlags & 1)
            return sw.dcmColorModel == 2;
    }
    return -1;
}

// FUNCTION: SPEL 0x461480
int DeviceDescription::zbuffer_depth()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 177);
    if (is_hardware()) {
        if (hw.dwFlags & 0x100)
            return hw.dwDeviceZBufferBitDepth;
    } else {
        if (sw.dwFlags & 0x100)
            return sw.dwDeviceZBufferBitDepth;
    }
    return -1;
}

// DDBD_8, DDBD_16, DDBD_24 and DDBD_32; a DDBD_* value itself is taken as it is.
// FUNCTION: SPEL 0x4614e0
int DeviceDescription::renders(int bpp)
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 195);
    int depth;
    switch (bpp) {
        case 8:
            depth = 0x800;
            break;
        case 16:
            depth = 0x400;
            break;
        case 24:
            depth = 0x200;
            break;
        case 32:
            depth = 0x100;
            break;
        case 0x100:
        case 0x200:
        case 0x400:
        case 0x800:
            depth = bpp;
            break;
        default:
            fatal_error(" %s(%d) : unknown render bitdepth value %d bpp\n", "D3DEVDSC.CPP", 217, bpp);
    }
    if (is_hardware()) {
        if (hw.dwFlags & 0x80)
            return hw.dwDeviceRenderBitDepth & depth;
    } else {
        if (sw.dwFlags & 0x80)
            return sw.dwDeviceRenderBitDepth & depth;
    }
    return -1;
}

// FUNCTION: SPEL 0x4615c0
int DeviceDescription::light_count()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 234);
    if (is_hardware()) {
        if (hw.dwFlags & 8)
            return hw.dlcNumLights;
    } else {
        if (sw.dwFlags & 8)
            return sw.dlcNumLights;
    }
    return -1;
}

// FUNCTION: SPEL 0x461610
int DeviceDescription::directional_lights()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 250);
    if (is_hardware()) {
        if (hw.dwFlags & 8)
            return hw.dlcCaps & 4;
    } else {
        if (sw.dwFlags & 8)
            return sw.dlcCaps & 4;
    }
    return -1;
}

// FUNCTION: SPEL 0x461670
int DeviceDescription::parallel_lights()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 266);
    if (is_hardware()) {
        if (hw.dwFlags & 8)
            return hw.dlcCaps & 8;
    } else {
        if (sw.dwFlags & 8)
            return sw.dlcCaps & 8;
    }
    return -1;
}

// FUNCTION: SPEL 0x4616d0
int DeviceDescription::point_lights()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 282);
    if (is_hardware()) {
        if (hw.dwFlags & 8)
            return hw.dlcCaps & 1;
    } else {
        if (sw.dwFlags & 8)
            return sw.dlcCaps & 1;
    }
    return -1;
}

// FUNCTION: SPEL 0x461730
int DeviceDescription::spot_lights()
{
    if (valid != 1)
        fatal_error(description_missing, "D3DEVDSC.CPP", 298);
    if (is_hardware()) {
        if (hw.dwFlags & 8)
            return hw.dlcCaps & 2;
    } else {
        if (sw.dwFlags & 8)
            return sw.dlcCaps & 2;
    }
    return -1;
}

// FUNCTION: SPEL 0x461790
void DeviceDescription::print()
{
    trace("**** Device description ****\n");
    if (is_rgb()) {
        if (is_hardware())
            trace("Type             : HARDWARE RGB driver\n");
        else
            trace("Type             : SOFTWARE RGB driver\n");
    } else {
        if (is_hardware())
            trace("Type             : HARDWARE RAMP driver\n");
        else
            trace("Type             : SOFTWARE RAMP driver\n");
    }
    trace("Render bitdepths : %s %s %s %s\n", renders(8) ? "8 bpp" : ",", renders(16) ? "16 bpp" : ",",
          renders(24) ? "24 bpp" : ",", renders(32) ? "32 bpp" : ".");
    trace("Zbuffer bitdepth : %d bpp\n", zbuffer_depth());
    trace("**** Light information ****\n");
    trace("Maximum lights   : %d\n", light_count());
    trace("Allowed types    : ");
    if (spot_lights())
        trace("spot");
    if (point_lights())
        trace(", point");
    if (parallel_lights())
        trace(", parallel");
    if (directional_lights())
        trace(", directional lights\n");
    else
        trace("lights\n");
    trace("**** Texture information ****\n");
    if (system_textures())
        trace("Texture memory   : SYSTEM\n");
    if (video_textures())
        trace("Texture memory   : VIDEO\n");
    trace("Min texture size : (%d,%d)\n", min_texture_width(), min_texture_height());
    trace("Max texture size : (%d,%d)\n", max_texture_width(), max_texture_height());
    trace("**** Miscellaneous ****\n");
    trace("Clipping         : %s\n", clipping() ? "yes" : "no");
}
