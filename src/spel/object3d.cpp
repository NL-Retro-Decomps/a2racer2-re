// object3d.cpp: the 3D objects. The file is named by its __FILE__ (OBJECT3D.CPP, 0x458fd0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

#pragma pack(push, 1)
class c_3dobject {
public:
    c_3dobject();
    ~c_3dobject();
    void update();
    // FUNCTION: SPEL 0x459360
    void update_lod();
    char pad00[0x95];
    int has_lod;             // +0x95
};

// FUNCTION: SPEL 0x462bd0
void init_draw_order(int n);
// FUNCTION: SPEL 0x462cd0
void exit_draw_order();
#pragma pack(pop)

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

// FUNCTION: SPEL 0x458fc0
int fn_458fc0()
{
    return 0;
}

// FUNCTION: SPEL 0x459340
c_3dobject::~c_3dobject()
{
}

// FUNCTION: SPEL 0x459350
void c_3dobject::update()
{
    if (has_lod == 1)
        update_lod();
}

// FUNCTION: SPEL 0x459b60
int fn_459b60()
{
    return 0;
}
