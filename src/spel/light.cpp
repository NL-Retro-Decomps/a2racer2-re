// light.cpp: the lights. The file is named by its __FILE__ (LIGHT.CPP, 0x44d810).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct light_t {
    char pad00[4];
};

// GLOBAL: SPEL 0x4ea928
T_ARRAY<light_t> light_ptr("light_ptr", "light_t");

// SYNTHETIC: SPEL 0x44d470
// $E4
// SYNTHETIC: SPEL 0x44d480
// $E1
// SYNTHETIC: SPEL 0x44d540
// $E3
// SYNTHETIC: SPEL 0x44d550
// $E2

// FUNCTION: SPEL 0x44d5b0
int init_lights(int n)
{
    light_ptr.init(n);
    return 0;
}

// FUNCTION: SPEL 0x44d930
int new_light()
{
    return light_ptr.get_new();
}
