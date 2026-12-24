// material.cpp: the materials. The file is named by its __FILE__ (MATERIAL.CPP, 0x44e990).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct material_t {
    char pad00[4];         // size not known
};

// GLOBAL: SPEL 0x4ea980
T_ARRAY<material_t> material_ptr("material_ptr", "material_t");

// SYNTHETIC: SPEL 0x44e850
// $E4
// SYNTHETIC: SPEL 0x44e860
// $E1
// SYNTHETIC: SPEL 0x44e920
// $E3
// SYNTHETIC: SPEL 0x44e930
// $E2

// FUNCTION: SPEL 0x44ec20
void exit_materials()
{
    material_ptr.exit();
}

// FUNCTION: SPEL 0x44ee00
int new_material()
{
    return material_ptr.get_new();
}
