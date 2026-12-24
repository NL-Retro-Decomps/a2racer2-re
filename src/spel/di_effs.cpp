// di_effs.cpp: the list of force feedback effects.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_effect;

// GLOBAL: SPEL 0x4e47c8
T_ARRAY<c_effect *> di_effects("di_effects", "c_effect *");

// SYNTHETIC: SPEL 0x435150
// $E4
// SYNTHETIC: SPEL 0x435160
// $E1
// SYNTHETIC: SPEL 0x435220
// $E3
// SYNTHETIC: SPEL 0x435230
// $E2

// FUNCTION: SPEL 0x435290
void init_di_effects(int n)
{
    di_effects.init(n);
}

// FUNCTION: SPEL 0x435390
void exit_di_effects()
{
    di_effects.exit();
}
