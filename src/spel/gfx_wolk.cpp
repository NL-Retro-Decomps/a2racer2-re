// gfx_wolk.cpp: the clouds. The file is named by its __FILE__; the names are ours.
#include "spel.h"

// FUNCTION: SPEL 0x41f6a0
int check_cloud(int index)
{
    if (index < 0 || index >= 70)
        fatal_error("%s (%d) Cloud index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_wolk.cpp", 101, index);
    return index;
}

// FUNCTION: SPEL 0x41f6d0
int check_cloud_vertex(int index)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) vertex index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_wolk.cpp", 111, index);
    return index;
}
