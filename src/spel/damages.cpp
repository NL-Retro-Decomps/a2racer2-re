// damages.cpp: the list of the cars' damage.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
// The game leaves out the checks of [].
#define ARRAY_NO_CHECKS
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_damage {
public:
    virtual ~c_damage();
};

// GLOBAL: SPEL 0x4e6718
T_ARRAY<c_damage *> g_damages("c_damage*", "g_damages");

// SYNTHETIC: SPEL 0x448640
// $E4
// SYNTHETIC: SPEL 0x448650
// $E1
// SYNTHETIC: SPEL 0x448710
// $E3
// SYNTHETIC: SPEL 0x448720
// $E2

// FUNCTION: SPEL 0x448960
void exit_damages()
{
    for (int i = 0; i < g_damages.count; i++)
        delete g_damages[i];
    g_damages.exit();
}
