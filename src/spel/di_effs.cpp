// di_effs.cpp: the list of force feedback effects.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#include "di_dev.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4e47c8
T_ARRAY<DIEffect *> di_effects("di_effects", "c_effect *");

// SYNTHETIC: SPEL 0x435150
// $E8
// SYNTHETIC: SPEL 0x435160
// $E5
// SYNTHETIC: SPEL 0x435220
// $E7
// SYNTHETIC: SPEL 0x435230
// $E6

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


// The next three make an effect in the list and give its index.
// FUNCTION: SPEL 0x4353f0
int new_constant_effect(int magnitude)
{
    int n = di_effects.get_new();
    di_effects[n] = new DIConstantEffect(magnitude);
    return n;
}

// FUNCTION: SPEL 0x435580
int new_periodic_effect()
{
    int n = di_effects.get_new();
    di_effects[n] = new DIPeriodicEffect();
    return n;
}

// FUNCTION: SPEL 0x435710
int new_plain_effect()
{
    int n = di_effects.get_new();
    di_effects[n] = new DIPlainEffect();
    return n;
}
