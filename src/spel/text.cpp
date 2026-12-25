// text.cpp: the textures. The file is named by its __FILE__ (TEXT.CPP, 0x459db0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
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

class c_texture {
public:
    c_texture();
    ~c_texture();
    int f00, f04, f08, f0c, f10; // +0x00
    String name;             // +0x14
    int f20;                 // +0x20
    int f24, f28, f2c, f30;  // +0x24
    char pad34[0x14];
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

// FUNCTION: SPEL 0x45a770
int new_texture()
{
    return d3d_textures.get_new();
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
    f04 = 0;
    f08 = 0;
    f0c = 0;
    f10 = 0;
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
