// text.cpp: the textures. The file is named by its __FILE__ (TEXT.CPP, 0x459db0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <string.h>
#include <array.hpp>

// GLOBAL: SPEL 0x4eaba8
extern int texture_source;
// GLOBAL: SPEL 0x4eaba4
extern int f_4eaba4;
// GLOBAL: SPEL 0x49b020
extern float texture_size;
// GLOBAL: SPEL 0x4eab94
extern float f_4eab94;
// GLOBAL: SPEL 0x4eab98
extern float f_4eab98;
// GLOBAL: SPEL 0x4eab9c
extern float texel_u;
// GLOBAL: SPEL 0x4eaba0
extern float texel_v;
// GLOBAL: SPEL 0x49b024
extern int color_key;
// FUNCTION: SPEL 0x468380
unsigned long palette_color(int index, int bpp);

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

#include "str.h"
#include "com.h"

struct ITexture_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual long __stdcall Load(ITexture_ *from) = 0;                            // +0x14
};
class DeviceDescription {
public:
    // FUNCTION: SPEL 0x461180
    int is_hardware();
};
// GLOBAL: SPEL 0x4ea5a0
extern DeviceDescription d3_device;

class c_texture {
public:
    c_texture();
    ~c_texture();
    // FUNCTION: SPEL 0x45b840
    void release();
    // FUNCTION: SPEL 0x45b370
    void load(const char *file, int a);
    // FUNCTION: SPEL 0x45af20
    void load_single(const char *file, int a);
    int f00;                 // +0x00
    void *source;            // +0x04 the surface it is read into
    IDirectDrawSurface_ *surface; // +0x08
    ITexture_ *from;         // +0x0c the textures of the two surfaces
    ITexture_ *texture;      // +0x10
    String name;             // +0x14
    int f20;                 // +0x20
    int f24, f28, f2c, f30;  // +0x24
    float u, v;              // +0x34 where it is in its page
    float width, height;     // +0x3c the part of the page it takes
    int paged;               // +0x44 LIKELY: 1 for a texture of a page
};

// GLOBAL: SPEL 0x4eaa28
T_ARRAY<c_texture> d3d_textures("c_texture", "_d3d_texture_ptr");

// SYNTHETIC: SPEL 0x459b70
// $E6
// SYNTHETIC: SPEL 0x459b80
// $E1
// SYNTHETIC: SPEL 0x459c60
// $E5
// SYNTHETIC: SPEL 0x459c70
// $E4

// SYNTHETIC: SPEL 0x464550
// ?init@?$T_ARRAY@Vc_texture@@@@QAEXH@Z

// FUNCTION: SPEL 0x45a060
void exit_textures()
{
    d3d_textures.exit();
}

// FUNCTION: SPEL 0x45bae0
void reload_texture(int i);

// FUNCTION: SPEL 0x45a0e0
int find_texture(const char *name)
{
    for (int i = 0; i < d3d_textures.count; i++)
        if (d3d_textures.get_used(i))
            if (d3d_textures.get_data(i, "TEXT.CPP", 129).name == name)
                return i;
    return -1;
}

// FUNCTION: SPEL 0x45a220
int restore_textures()
{
    for (int i = 0; i < d3d_textures.count; i++)
        if (d3d_textures.get_used(i))
            if (d3d_textures.get_data(i, "TEXT.CPP", 146).surface)
                if (d3d_textures.get_data(i, "TEXT.CPP", 147).surface->IsLost()) {
                    d3d_textures.get_data(i, "TEXT.CPP", 148).surface->Restore();
                    reload_texture(i);
                }
    return -1;
}

// FUNCTION: SPEL 0x45a770
int new_texture();

// FUNCTION: SPEL 0x45a460
int load_single_texture(const char *name)
{
    int i = new_texture();
    d3d_textures.get_data(i, "TEXT.CPP", 161).load_single(name, 0);
    d3d_textures.get_data(i, "TEXT.CPP", 162).u = 0.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 163).v = 0.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 164).width = 1.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 165).height = 1.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 166).paged = 0;
    return i;
}

// FUNCTION: SPEL 0x45a770
int new_texture()
{
    return d3d_textures.get_new();
}

// FUNCTION: SPEL 0x45a810
int load_texture(const char *name)
{
    int i = new_texture();
    d3d_textures.get_data(i, "TEXT.CPP", 176).load(name, 0);
    d3d_textures.get_data(i, "TEXT.CPP", 177).paged = 1;
    return i;
}

// FUNCTION: SPEL 0x45a950
void free_texture(int i)
{
    d3d_textures.get_data(i, "TEXT.CPP", 186).release();
    d3d_textures.free(i);
}

// FUNCTION: SPEL 0x459cf0
void set_texture_source(int type)
{
    switch (type) {
    case 0:
        texture_source = 0;
        break;
    case 1:
        texture_source = 1;
        break;
    default:
        fatal_error("%s[%d] : Unknown texture source type (%d)\n", "TEXT.CPP", 53, type);
    }
}

// FUNCTION: SPEL 0x459d30
void set_4eaba4(int on)
{
    f_4eaba4 = on != 0;
}

// FUNCTION: SPEL 0x45a020
void init_textures(int n)
{
    d3d_textures.init(n);
    f_4eab94 = 0;
    f_4eab98 = 0;
    texel_v = texel_u = 1.0 / texture_size;
}

// FUNCTION: SPEL 0x45ad80
c_texture::c_texture()
{
    f00 = 0;
    source = 0;
    surface = 0;
    from = 0;
    texture = 0;
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f30 = 0;
}

// DDCOLORKEY: from and to.
// FUNCTION: SPEL 0x45be50
void get_color_key(unsigned long *key)
{
    key[0] = key[1] = palette_color(color_key, 8);
}

// FUNCTION: SPEL 0x45be70
int get_color_key_index()
{
    return color_key;
}

// FUNCTION: SPEL 0x45be80
void set_color_key_index(int index)
{
    if (index < 0 || index > 255)
        fatal_error("%s[%d] : Invalid texture colorkey index [%d]\n", "TEXT.CPP", 617, index);
    color_key = index;
}

// FUNCTION: SPEL 0x459d50
void set_texture_size(float n)
{
    if (n <= 1.0 || n > 256.0)
        fatal_error(" %s(%d) : illegal texture partion %f\n", "TEXT.CPP", 74, n);
    texture_size = n;
}

// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(void *surface, long *pitch);

// FUNCTION: SPEL 0x45b8a0
void *lock_texture(int i, long *pitch)
{
    if (i < 0 || i > d3d_textures.count)
        fatal_error("%s[%d] : Illegal texture number (%d) for getting pointer\n", "TEXT.CPP", 552, i);
    return lock_surface_pitch(d3d_textures.get_data(i, "TEXT.CPP", 555).source, pitch);
}

// FUNCTION: SPEL 0x46b930
void *load_pcx(const char *file, int *width, int *height, int caps, void *format);
// FUNCTION: SPEL 0x4636d0
void *load_tga(const char *file, int *width, int *height, int caps, void *format);

// Reads a texture's picture: name.pcx or name.tga.
// FUNCTION: SPEL 0x45ae00
void *load_texture_picture(const char *name, int *width, int *height, int caps, void *format)
{
    char file[128];
    void *surface;
    strncpy(file, name, 14);
    file[15] = 0;
    char *dot = strstr(file, ".");
    if (dot)
        *dot = 0;
    switch (texture_source) {
    case 0:
        strcat(file, ".pcx");
        surface = load_pcx(file, width, height, caps, format);
        break;
    case 1:
        strcat(file, ".tga");
        surface = load_tga(file, width, height, caps, format);
        break;
    default:
        fatal_error("%s[%d] : Unknown texture source type (%d)\n", "TEXT.CPP", 260, texture_source);
        break;
    }
    return surface;
}

// Puts a texture, or the page it is on, on the card again.
// FUNCTION: SPEL 0x45bae0
void reload_texture(int i)
{
    if (i < 0 || i > d3d_textures.count)
        fatal_error(" %s(%d) : Illegal texturenumber (%d) to reload\n", "TEXT.CPP", 582, i);
    if (d3_device.is_hardware()) {
        if (d3d_textures.get_data(i, "TEXT.CPP", 588).paged == 1) {
            long result = d3d_textures.get_data(0, "TEXT.CPP", 589).texture->Load(d3d_textures.get_data(0, "TEXT.CPP", 589).from);
            if (result)
                fatal_error(" %s(%d) : D3DError get texturehandle : %s\n", "TEXT.CPP", 590, d3d_error(result));
        } else {
            long result = d3d_textures.get_data(i, "TEXT.CPP", 593).texture->Load(d3d_textures.get_data(i, "TEXT.CPP", 593).from);
            if (result)
                fatal_error(" %s(%d) : D3DError get texturehandle : %s\n", "TEXT.CPP", 594, d3d_error(result));
        }
    }
}

// FUNCTION: SPEL 0x465620
void unlock_surface(void *surface, void *data);

// Ends the writing in a texture.
// FUNCTION: SPEL 0x45b970
void unlock_texture(int i, void *data)
{
    if (i < 0 || i > d3d_textures.count)
        fatal_error("%s[%d] : Illegal texture number (%d) for getting pointer\n", "TEXT.CPP", 566, i);
    unlock_surface(d3d_textures.get_data(i, "TEXT.CPP", 569).source, data);
    if (!d3d_textures.get_data(i, "TEXT.CPP", 571).f2c)
        reload_texture(i);
}
