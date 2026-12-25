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
    virtual long __stdcall GetHandle(void *device, unsigned long *handle) = 0;   // +0x0c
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
    // The name and that it is a method of its own are ours; the inlining around it says there was more
    // here than the call.
    int load_own(const char *file)
    {
        int a = 0;
        int result = load_single(file, a);
        return result;
    }
    int load_own_flag(const char *file, int a)
    {
        int b = a;
        int result = load_single(file, b);
        return result;
    }
    // FUNCTION: SPEL 0x45b840
    void release();
    int load(const char *file, int a);
    int load_single(const char *file, int a);
    unsigned long handle;    // +0x00
    IDirectDrawSurface_ *source; // +0x04 the surface it is read into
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
    d3d_textures.get_data(i, "TEXT.CPP", 161).load_own(name);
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

// The same with a flag to pass on, and for a texture of its own.
// FUNCTION: SPEL 0x45aa60
int load_single_texture_flag(const char *name, int a)
{
    int i = new_texture();
    d3d_textures.get_data(i, "TEXT.CPP", 196).load_own_flag(name, a);
    d3d_textures.get_data(i, "TEXT.CPP", 197).u = 0.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 198).v = 0.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 199).width = 1.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 200).height = 1.0f;
    d3d_textures.get_data(i, "TEXT.CPP", 201).paged = 0;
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
    handle = 0;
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

// A DDPIXELFORMAT.
struct PixelFormat {
    unsigned long v[8];
};
// GLOBAL: SPEL 0x4eac68
extern PixelFormat pixel_format;
// FUNCTION: SPEL 0x468850
void set_pixel_format(PixelFormat format);
// FUNCTION: SPEL 0x4628b0
PixelFormat *current_texture_format();
// FUNCTION: SPEL 0x462950
int current_texture_kind();
// FUNCTION: SPEL 0x4657a0
IDirectDrawSurface_ *create_surface_format(int width, int height, unsigned long caps, const PixelFormat *format);
// FUNCTION: SPEL 0x4501e0
int lowest_bit(int n);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// GLOBAL: SPEL 0x4803a8
extern const GUID_ IID_texture;
// GLOBAL: SPEL 0x4ea7fc
extern void *d3_device_interface;
struct IDirectDrawPalette_;
// Two more methods of a surface. They are here and not in com.h, where another name changes the code of
// other files.
struct ColourSurface_ : IUnknown_ {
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
    virtual void __stdcall m64() = 0;
    virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual long __stdcall SetColorKey(unsigned long flags, void *key) = 0;      // +0x74
    virtual void __stdcall m78() = 0;
    virtual long __stdcall SetPalette(IDirectDrawPalette_ *palette) = 0;         // +0x7c
};
// GLOBAL: SPEL 0x4eacdc
extern IDirectDrawPalette_ *palette;

// A texture of its own. When the card refuses it, it is made square, as when that is asked for.
// FUNCTION: SPEL 0x45af20
int c_texture::load_single(const char *file, int a)
{
    int width, height;
    unsigned long key[2];
    IDirectDrawSurface_ *square;
    long result;
    name = file;
    f2c = a;
    set_pixel_format(*current_texture_format());
    source = (IDirectDrawSurface_ *)load_texture_picture(file, &width, &height, 0x1800, current_texture_format());
    set_pixel_format(*current_texture_format());
    f24 = width;
    f28 = height;
    int refused = 0;
again:
    if (f24 != f28 && (f_4eaba4 || refused)) {
        int size = lowest_bit(f24);
        size = (size + lowest_bit(f28)) / 2;
        size = 1 << size;
        f24 = size;
        width = size;
        f28 = size;
        height = size;
        square = create_surface_format(width, height, 0x1800, current_texture_format());
        result = square->Blt(0, source, 0, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blt_surf_2_surf blitting error (%s).", "TEXT.CPP", 327, dd_error(result));
        source->Release();
        source = square;
    }
    result = source->QueryInterface(IID_texture, (void **)&from);
    if (result) {
        if (result != 0x887602e2)
            fatal_error(" %s(%d) : D3DError : %s\n", "TEXT.CPP", 340, d3d_error(result));
        else if (d3_device.is_hardware()) {
            refused = 1;
            goto again;
        }
    }
    if (d3_device.is_hardware()) {
        trace("************** HAL EXISTS **************\n");
        surface = create_surface_format(width, height, 0x4005000, current_texture_format());
        result = surface->QueryInterface(IID_texture, (void **)&texture);
        if (result)
            fatal_error(" %s(%d) : D3DError query texture interface : %s\n", "TEXT.CPP", 361, d3d_error(result));
        result = texture->Load(from);
        if (result)
            fatal_error(" %s(%d) : D3DError texture load : %s\n", "TEXT.CPP", 366, d3d_error(result));
        f30 = 1;
    } else {
        trace("************** NO HAL **************\n");
        surface = source;
        source->AddRef();
        if (current_texture_kind() == 2) {
            trace("Setting texture palette\n");
            result = ((ColourSurface_ *)source)->SetPalette(palette);
            if (result)
                fatal_error(" %s(%d) : D3DError setting device texture palette : %s\n", "TEXT.CPP", 384, d3d_error(result));
            result = ((ColourSurface_ *)surface)->SetPalette(palette);
            if (result)
                fatal_error(" %s(%d) : D3DError setting device texture palette : %s\n", "TEXT.CPP", 387, d3d_error(result));
        }
        result = surface->QueryInterface(IID_texture, (void **)&texture);
        if (result)
            fatal_error(" %s(%d) : D3DError query texture interface : %s\n", "TEXT.CPP", 394, d3d_error(result));
    }
    get_color_key(key);
    result = ((ColourSurface_ *)source)->SetColorKey(8, key);
    if (result)
        fatal_error(" %s(%d) : failed to set memory color key(%s)\n", "TEXT.CPP", 402, dd_error(result));
    result = ((ColourSurface_ *)surface)->SetColorKey(8, key);
    if (result)
        fatal_error(" %s(%d) : D3DError SetColorKey : %s \n", "TEXT.CPP", 405, dd_error(result));
    int hardware = d3_device.is_hardware();
    void *device = d3_device_interface;
    if (hardware) {
        result = texture->GetHandle(device, &handle);
        if (result) {
            if (result == 0x887602e2) {
                texture->Release();
                if (d3_device.is_hardware()) {
                    refused = 1;
                    goto again;
                }
            } else
                fatal_error(" %s(%d) : D3DError get texturehandle : %s\n", "TEXT.CPP", 412, d3d_error(result));
        }
    } else {
        result = from->GetHandle(device, &handle);
        if (result)
            fatal_error(" %s(%d) : D3DError get texturehandle : %s\n", "TEXT.CPP", 424, d3d_error(result));
    }
    set_pixel_format(pixel_format);
    return 0;
}

struct Rect {
    long left, top, right, bottom;
};

// A texture that becomes a part of texture 0, the page.
// FUNCTION: SPEL 0x45b370
int c_texture::load(const char *file, int a)
{
    int width, height;
    name = file;
    f2c = a;
    set_pixel_format(*current_texture_format());
    source = (IDirectDrawSurface_ *)load_texture_picture(file, &width, &height, 0x1800, current_texture_format());
    set_pixel_format(*current_texture_format());
    f24 = width;
    f28 = height;
    u = f_4eab94;
    this->width = f_4eab94 + texel_u;
    v = f_4eab98;
    this->height = f_4eab98 + texel_v;
    Rect to, part;
    to.left = d3d_textures.get_data(0, "TEXT.CPP", 474).f24 * u;
    to.right = d3d_textures.get_data(0, "TEXT.CPP", 475).f24 * this->width;
    to.top = d3d_textures.get_data(0, "TEXT.CPP", 476).f28 * v;
    to.bottom = d3d_textures.get_data(0, "TEXT.CPP", 477).f28 * this->height;
    trace("dest %d,%d: %d,%d\n", to.left, to.top, to.right, to.bottom);
    part.left = 0;
    part.right = f24;
    part.top = 0;
    part.bottom = f28;
    trace("src %d,%d: %d,%d\n", part.left, part.top, part.right, part.bottom);
    long result = d3d_textures.get_data(0, "TEXT.CPP", 490).source->Blt(&to, source, &part, 0x1000000, 0);
    if (result)
        fatal_error(" %s(%d) : blt_surf_2_surf blitting error (%s).", "TEXT.CPP", 491, dd_error(result));
    source->Release();
    source = 0;
    f_4eab94 += texel_u;
    if (f_4eab94 >= 1.0) {
        f_4eab98 += texel_v;
        if (f_4eab98 >= 1.0)
            fatal_error("%s[%d] : out of main texture space for software texture <%s>\n", "TEXT.CPP", 502, file);
        f_4eab94 = 0;
    }
    set_pixel_format(pixel_format);
    if (d3_device.is_hardware())
        reload_texture(0);
    return 0;
}

struct IDevice_ : IUnknown_ {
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
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
#define MATERIAL_INL "c:\\visual~1\\dplib\\material.inl"
// The device again, by its fields.
class TextureDevice {
public:
    char pad00[0x25c];
    IDevice_ *device;        // +0x25c
    char pad260[0x14];
    int ready;               // +0x274
    char pad278[0x1c];
    int texture;             // +0x294

    void check(const char *file, int line)
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }
    void set_texture(int index)
    {
        check(D3DEV_INL, 282);
        if (texture != index) {
            texture = index;
            long result = device->SetRenderState(1, d3d_textures.get_data(index, D3DEV_INL, 289).handle);
            if (result)
                fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_INL, 290, d3d_error(result));
        }
    }
};
#define texture_device ((TextureDevice &)d3_device)

class Material;
struct IMaterial_ : IUnknown_ {
    virtual long __stdcall SetMaterial(Material *m) = 0;   // +0x0c
};
class Material {
public:
    char pad00[0x48];
    unsigned long texture;   // +0x48
    char pad4c[8];
    IMaterial_ *material;    // +0x54
    int changed;             // +0x58
    int live;                // +0x5c
    int texture_index;       // +0x60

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
    void set_texture_index(int index)
    {
        texture_index = index;
        set_texture(d3d_textures.get_data(index, MATERIAL_INL, 192).handle);
    }
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<Material *> material_ptr;
// GLOBAL: SPEL 0x49b008
extern int current_material;

// Makes texture 0, the page the paged textures get a part of, square.
// FUNCTION: SPEL 0x459db0
void fn_459db0(const char *name)
{
    int old = f_4eaba4;
    f_4eaba4 = 1;
    if (load_single_texture(name))
        fatal_error(" %s(%d) : main accummulator texture is not index 0 (must be the first texture added)\n", "TEXT.CPP", 88);
    material_ptr.get_data(current_material, "TEXT.CPP", 91)->set_texture_index(0);
    texture_device.set_texture(0);
    f_4eaba4 = old;
}
