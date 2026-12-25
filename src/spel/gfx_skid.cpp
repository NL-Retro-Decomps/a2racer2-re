// gfx_skid.cpp: the skid marks. The file is named by its __FILE__; the names are ours.
#include "spel.h"

struct LVertex {
    D3DVECTOR pos;           // +0x00
    int reserved;            // +0x0c
    unsigned color;          // +0x10
    unsigned specular;       // +0x14
    float tu, tv;            // +0x18
};
struct SkidMark {
    int f00;                 // +0x00
    LVertex vertices[200];   // +0x04
    int f1904;               // +0x1904
    int f1908;
    int f190c;               // +0x190c
};
// SYNTHETIC: SPEL 0x41d820
// $E1
// GLOBAL: SPEL 0x4acad0
SkidMark skid_marks[20];
// GLOBAL: SPEL 0x4cc010
extern int skid_texture;
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);
// FUNCTION: SPEL 0x41d880
void skid_wheel(int object, LVertex *to, float *matrix, float x, float z);
// FUNCTION: SPEL 0x441ef0
void set_vehicle_hook(void (*hook)());
// FUNCTION: SPEL 0x41d460
void skid_hook();

// FUNCTION: SPEL 0x41d810
void init_skid_hook()
{
    set_vehicle_hook(skid_hook);
}

// FUNCTION: SPEL 0x41d850
int check_skid(int index)
{
    if (index < 0 || index >= 20)
        fatal_error("%s (%d) skidmark index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_skid.cpp", 42, index);
    return index;
}

struct Matrix4 {
    float m[16];
};

// FUNCTION: SPEL 0x41d9b0
void skid_wheels(int object, LVertex *left, LVertex *right)
{
    Matrix4 m = *(Matrix4 *)d3d_objects[vehicles[object].d3d].matrix;
    skid_wheel(object, left, m.m, -7.0f, 2.0f);
    skid_wheel(object, left + 1, m.m, -7.0f, -2.0f);
    skid_wheel(object, right, m.m, 7.0f, 2.0f);
    skid_wheel(object, right + 1, m.m, 7.0f, -2.0f);
}

// FUNCTION: SPEL 0x41da70
void skid_colour(int age, LVertex *a, LVertex *b)
{
    int n = age - 4;
    if (n < 0)
        n = 0;
    int alpha = 200 - n * 16;
    if (alpha < 0)
        alpha = 0;
    if (alpha > 255)
        alpha = 255;
    unsigned color = (alpha << 24) | 0x404040;
    a[0].color = color;
    b[1].color = color;
    b[0].color = color;
    a[1].color = color;
    a[0].specular = 0;
    b[1].specular = 0;
    b[0].specular = 0;
    a[1].specular = 0;
}

// FUNCTION: SPEL 0x41e0a0
void clear_skid(int index)
{
    skid_marks[check_skid(index)].f00 = 0;
    skid_marks[check_skid(index)].f1904 = 0;
    skid_marks[check_skid(index)].f190c = 0;
}

// FUNCTION: SPEL 0x41e130
void init_skids()
{
    for (int i = 0; i < 20; i++)
        clear_skid(i);
    skid_texture = get_texture("S_SFX.PCX");
}

// The place on the texture of a mark's piece: odd ones end where even ones begin.
// FUNCTION: SPEL 0x41dad0
void set_skid_texture(int piece, LVertex *a, LVertex *b)
{
    a[0].tu = 0.453125f;
    if (piece % 2) {
        a[0].tv = 0.125f;
        a[1].tu = 0.5390625f;
        a[1].tv = 0.125f;
    } else {
        a[0].tv = 0.15625f;
        a[1].tu = 0.5390625f;
        a[1].tv = 0.15625f;
    }
    b[0].tu = a[0].tu;
    b[0].tv = a[0].tv;
    b[1].tu = a[1].tu;
    b[1].tv = a[1].tv;
}
