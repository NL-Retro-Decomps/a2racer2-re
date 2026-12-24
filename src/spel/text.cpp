// text.cpp: the textures. The file is named by its __FILE__ (TEXT.CPP, 0x459db0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_texture {
public:
    c_texture();
    ~c_texture();
    char pad00[0x48];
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
