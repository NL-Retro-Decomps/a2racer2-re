// rd_rail.cpp: the list of crash barriers. The file is named by its __FILE__.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <math.h>
#include "rail.h"

#pragma auto_inline(off)

// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *f);
// FUNCTION: SPEL 0x451040
void vec_add(D3DVECTOR *to, const D3DVECTOR *a, const D3DVECTOR *b);
// FUNCTION: SPEL 0x451000
void vec_length(float *to, const D3DVECTOR *v);
// FUNCTION: SPEL 0x450550
D3DVECTOR *vec_normalize(D3DVECTOR *v);

T_ARRAY<c_rail> g_rails("g_rails", "c_rail");

// SYNTHETIC: SPEL 0x44c600
// ?init@?$T_ARRAY@Vc_rail@@@@QAEXH@Z

// SYNTHETIC: SPEL 0x44bfe0
// $E16
// SYNTHETIC: SPEL 0x44bff0
// $E13
// SYNTHETIC: SPEL 0x44c0d0
// $E15
// SYNTHETIC: SPEL 0x44c0e0
// $E14

// FUNCTION: SPEL 0x44c160
void init_rails(int n)
{
    g_rails.init(n);
}

// FUNCTION: SPEL 0x44c170
void exit_rails()
{
    g_rails.exit();
}

// FUNCTION: SPEL 0x44c1f0
int new_rail(D3DVECTOR from, D3DVECTOR to)
{
    int i = g_rails.get_new();
    g_rails[i].set(from, to);
    return i;
}

// FUNCTION: SPEL 0x44c2e0
void free_rail(int rail)
{
    g_rails.used[rail] = 0;
}

// FUNCTION: SPEL 0x44c410
c_rail::c_rail()
{
    matrix = identity;
}

// FUNCTION: SPEL 0x44c430
c_rail::~c_rail()
{
}

// FUNCTION: SPEL 0x44c5c0
D3DVECTOR c_rail::column0()
{
    D3DVECTOR v;
    v.x = matrix.m[0][0];
    v.y = matrix.m[1][0];
    v.z = matrix.m[2][0];
    return v;
}

// Reads the barriers of a stage from a file.
// FUNCTION: SPEL 0x44c2f0
void load_rails(const char *name)
{
    int n;
    D3DVECTOR from, to;
    FILE *f = open_resource(name);
    if (!f)
        fatal_error("%s(%d) - File open failed for file %s.\n", "rd_rail.cpp", 66, name);
    fread(&n, 4, 1, f);
    init_rails(n);
    for (int i = 0; i < n; i++) {
        fread(&from.x, 4, 1, f);
        fread(&from.y, 4, 1, f);
        fread(&from.z, 4, 1, f);
        fread(&to.x, 4, 1, f);
        fread(&to.y, 4, 1, f);
        fread(&to.z, 4, 1, f);
        new_rail(from, to);
    }
    close_resource(f);
}

// FUNCTION: SPEL 0x44c440
void c_rail::set(D3DVECTOR from, D3DVECTOR to)
{
    pos = from;
    along = to;
    length = (float)sqrt(to.x * to.x + to.z * to.z);
    float n = (float)sqrt((to.x * to.x) + (to.z * to.z));
    to.x /= n;
    to.z /= n;
    heading = (float)((atan2(to.z, to.x) - pi * 0.5f) * angle_units / two_pi);
}

inline void set_column(Matrix &m, int c, float x, float y, float z)
{
    m.m[0][c] = x;
    m.m[1][c] = y;
    m.m[2][c] = z;
}

// Sets the matrix by the direction; flip: from the other end.
// FUNCTION: SPEL 0x44c500
void c_rail::turn(int flip)
{
    if (flip) {
        vec_add(&pos, &pos, &along);
        along.x = -along.x;
        along.z = -along.z;
    }
    vec_length(&length, &along);
    length = 130.0f;
    D3DVECTOR d = along;
    d.y = 0.0f;
    vec_normalize(&d);
    set_column(matrix, 0, d.z, d.y, -d.x);
    set_column(matrix, 1, 0.0f, 1.0f, 0.0f);
    set_column(matrix, 2, d.x, d.y, d.z);
}
