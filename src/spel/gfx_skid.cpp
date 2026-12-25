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
    int f00;                 // +0x00 the number of vertices along each side
    LVertex vertices[2][100]; // +0x04 its two sides
    int f1904;               // +0x1904
    int f1908;               // +0x1908 it is gone when f190c reaches it, LIKELY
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
// FUNCTION: SPEL 0x450e70
void transform_point(D3DVECTOR *to, const D3DVECTOR *v, const float *matrix);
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

// skid_wheels calls it four times; without this /Ob2 takes it in.
#pragma auto_inline(off)
// One end of a skid mark: the place of a rear wheel, moved by z across the way the car goes.
// FUNCTION: SPEL 0x41d880
void skid_wheel(int object, LVertex *to, float *matrix, float x, float z)
{
    D3DVECTOR out;
    D3DVECTOR p(x, 1.0f, -(car_table[player_car].field[5] * 10.0f));
    D3DVECTOR d = Normalize(*(D3DVECTOR *)&vehicles[object].lateral);
    out.x = d.z;
    out.y = 0.0f;
    out.z = -d.x;
    out.x *= z;
    out.z *= z;
    p += out;
    transform_point(&out, &p, matrix);
    to->pos = out;
}
#pragma auto_inline(on)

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

inline int check_skid_vertex(int index)
{
    if (index < 0 || index >= 100)
        fatal_error("%s (%d) skidmark vertex index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_skid.cpp", 52, index);
    return index;
}
inline int skid_index(int index)
{
    if (index < 0 || index >= 20)
        fatal_error("%s (%d) skidmark index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_skid.cpp", 42, index);
    return index;
}
// GLOBAL: SPEL 0x4d9aec
extern int skidmarks_fade;

// Raises the alpha of a mark, so that it reaches 255 when its time is over.
// FUNCTION: SPEL 0x41e1e0
void fade_skid(int index)
{
    if (skidmarks_fade) {
        int n = skid_marks[skid_index(index)].f00;
        LVertex *v = skid_marks[skid_index(index)].vertices[0];
        int left = skid_marks[skid_index(index)].f1908 - skid_marks[skid_index(index)].f190c;
        if (left > 0) {
            for (int i = 0; i < n; i++) {
                unsigned was = v[i].color;
                unsigned alpha = was >> 24;
                unsigned step = (255 - alpha) / left;
                if (step <= 0)
                    step = 1;
                step += alpha;
                if (step > 255)
                    step = 255;
                unsigned color = (step << 24) | (was & 0xffffff);
                skid_marks[skid_index(index)].vertices[0][check_skid_vertex(i)].color = color;
                skid_marks[skid_index(index)].vertices[1][check_skid_vertex(i)].color = color;
            }
        }
    }
}

// Puts the next piece at the end of a mark: two vertices for each side.
// FUNCTION: SPEL 0x41db50
void set_skid_piece(int index, LVertex *left, LVertex *right)
{
    int n = skid_marks[skid_index(index)].f00;
    skid_marks[skid_index(index)].vertices[0][check_skid_vertex(n)] = left[0];
    skid_marks[skid_index(index)].vertices[0][check_skid_vertex(n + 1)] = left[1];
    skid_marks[skid_index(index)].vertices[1][check_skid_vertex(n)] = right[0];
    skid_marks[skid_index(index)].vertices[1][check_skid_vertex(n + 1)] = right[1];
}
