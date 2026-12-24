// anim3d.cpp: the list of animated meshes.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct anim3d_t {
    char pad00[9];
};

// GLOBAL: SPEL 0x4ea4f8
T_ARRAY<anim3d_t> anims3d_ptr("anims3d_ptr", "anim3d_t");

// SYNTHETIC: SPEL 0x44d0e0
// $E4
// SYNTHETIC: SPEL 0x44d0f0
// $E1
// SYNTHETIC: SPEL 0x44d1b0
// $E3
// SYNTHETIC: SPEL 0x44d1c0
// $E2

// FUNCTION: SPEL 0x44d220
void init_anims3d(int n)
{
    anims3d_ptr.init(n);
}

// FUNCTION: SPEL 0x44d320
void static_init_anims3d(anim3d_t *data, int n)
{
    anims3d_ptr.static_init(data, n);
}

// FUNCTION: SPEL 0x44d410
void exit_anims3d()
{
    anims3d_ptr.exit();
}
