// object3d.cpp: the 3D objects. The file is named by its __FILE__ (OBJECT3D.CPP, 0x458fd0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_3dobject {
public:
    c_3dobject();
    ~c_3dobject();
    char pad00[0x99];
};

// FUNCTION: SPEL 0x462bd0
void init_draw_order(int n);
// FUNCTION: SPEL 0x462cd0
void exit_draw_order();

// GLOBAL: SPEL 0x4ea9e0
T_ARRAY<c_3dobject> d3d_objects_list("_d3d_objects", "c_3dobject");

// SYNTHETIC: SPEL 0x456ec0
// $E6
// SYNTHETIC: SPEL 0x456ed0
// $E1
// SYNTHETIC: SPEL 0x456fb0
// $E5
// SYNTHETIC: SPEL 0x456fc0
// $E4

// SYNTHETIC: SPEL 0x464160
// ?init@?$T_ARRAY@Vc_3dobject@@@@QAEXH@Z

// FUNCTION: SPEL 0x457040
int init_objects3d(int n)
{
    d3d_objects_list.init(n);
    init_draw_order(1000);
    return 0;
}

// FUNCTION: SPEL 0x457320
void exit_objects3d()
{
    d3d_objects_list.exit();
    exit_draw_order();
}

// FUNCTION: SPEL 0x457670
int new_object3d()
{
    return d3d_objects_list.get_new();
}
