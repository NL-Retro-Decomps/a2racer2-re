// frame3d.cpp: the frames of the animated meshes.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct frame3d_t {
    char pad00[16];
};

// GLOBAL: SPEL 0x4ea420
T_ARRAY<frame3d_t> frame3d_ptr("frame3d_ptr", "frame3d_t");

// SYNTHETIC: SPEL 0x45d410
// $E4
// SYNTHETIC: SPEL 0x45d420
// $E1
// SYNTHETIC: SPEL 0x45d4e0
// $E3
// SYNTHETIC: SPEL 0x45d4f0
// $E2

// FUNCTION: SPEL 0x45d550
void init_frames3d(int n)
{
    frame3d_ptr.init(n);
}

// FUNCTION: SPEL 0x45d650
void static_init_frames3d(frame3d_t *data, int n)
{
    frame3d_ptr.static_init(data, n);
}

// FUNCTION: SPEL 0x45d740
void exit_frames3d()
{
    frame3d_ptr.exit();
}

// FUNCTION: SPEL 0x45d7a0
void free_frame3d(int i)
{
    frame3d_ptr.free(i);
}
