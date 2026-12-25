// object3d.cpp: the 3D objects. The file is named by its __FILE__ (OBJECT3D.CPP, 0x458fd0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct Matrix {
    float m[16];
    Matrix() {}
};
// GLOBAL: SPEL 0x4ea468
extern Matrix identity;
struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) { x = a; y = b; z = c; }
};
// FUNCTION: SPEL 0x458fc0
int fn_458fc0();

#pragma pack(push, 1)
class c_3dobject {
public:
    c_3dobject();
    ~c_3dobject();
    void update();
    // FUNCTION: SPEL 0x459360
    void update_lod();
    int f00;                 // +0x00
    int f04, f08;            // +0x04
    int f0c;
    Matrix matrix;           // +0x10
    Vec3 pos;                // +0x50 LIKELY, as the next two
    Vec3 f5c;                // +0x5c
    char pad68[0xc];
    Vec3 f74;                // +0x74
    int f80;                 // +0x80
    char f84;                // +0x84
    int f85, f89, f8d;       // +0x85
    int (*tick)();           // +0x91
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

// FUNCTION: SPEL 0x459250
c_3dobject::c_3dobject()
{
    f80 = -1;
    f89 = -1;
    f8d = -1;
    f85 = -1;
    f08 = -1;
    f04 = -1;
    pos = Vec3(0.0f, 0.0f, 0.0f);
    f74 = Vec3(0.0f, 0.0f, 0.0f);
    f00 = 2;
    has_lod = 1;
    f5c = Vec3(0.0f, 0.0f, 0.0f);
    matrix = identity;
    tick = fn_458fc0;
    f84 = 1;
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

// FUNCTION: SPEL 0x45e140
Matrix table_rotate_z(int angle);
// FUNCTION: SPEL 0x45e060
Matrix table_rotate_x(int angle);
// FUNCTION: SPEL 0x45e0d0
Matrix table_rotate_y(int angle);
// FUNCTION: SPEL 0x45e450
Matrix multiply(const Matrix &a, const Matrix &b);

// FUNCTION: SPEL 0x459360
void c_3dobject::update_lod()
{
    matrix = identity;
    if (f74.z != 0.0f)
        matrix = multiply(table_rotate_z((int)f74.z), matrix);
    if (f74.x != 0.0f)
        matrix = multiply(table_rotate_x((int)f74.x), matrix);
    if (f74.y != 0.0f)
        matrix = multiply(table_rotate_y((int)f74.y), matrix);
    matrix.m[12] = pos.x;
    matrix.m[13] = pos.y;
    matrix.m[14] = pos.z;
}
