// vertmath.cpp: sums and differences of vertices by their number. By their addresses they belong to
// MATH3D.CPP; they stand apart because the names they need change what the compiler makes of that file's
// other functions. The names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
// The two names only stand in for whatever the original declared first: add_vertices matches with 2 to 5
// names here (and with 8, 16, ... more), not with none.
class c_mesh;
class c_lod;
#include "math3d.h"
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// A vertex, 32 bytes.
struct Elem32 {
    float x, y, z;
    float f0c[5];
};
// GLOBAL: SPEL 0x4ea388
extern T_ARRAY<Elem32> d3d_vertices;

#pragma auto_inline(off)

// FUNCTION: SPEL 0x451070
void add_vertices(Vec *to, int a, int b)
{
    to->x = ((d3d_vertices[a].x) + (d3d_vertices[b].x));
    to->y = ((d3d_vertices[a].y) + (d3d_vertices[b].y));
    to->z = ((d3d_vertices[a].z) + (d3d_vertices[b].z));
}

// Not matching yet.
// FUNCTION: SPEL 0x4513f0
void add_vertices_to(int to, int a, int b)
{
    d3d_vertices[to].x = ((d3d_vertices[a].x) + (d3d_vertices[b].x));
    d3d_vertices[to].y = ((d3d_vertices[a].y) + (d3d_vertices[b].y));
    d3d_vertices[to].z = ((d3d_vertices[a].z) + (d3d_vertices[b].z));
}

// FUNCTION: SPEL 0x4517e0
void subtract_vertices(Vec *to, int a, int b)
{
    to->x = ((d3d_vertices[a].x) - (d3d_vertices[b].x));
    to->y = ((d3d_vertices[a].y) - (d3d_vertices[b].y));
    to->z = ((d3d_vertices[a].z) - (d3d_vertices[b].z));
}

// FUNCTION: SPEL 0x451b60
void subtract_vertices_to(int to, int a, int b)
{
    d3d_vertices[to].x = ((d3d_vertices[a].x) - (d3d_vertices[b].x));
    d3d_vertices[to].y = ((d3d_vertices[a].y) - (d3d_vertices[b].y));
    d3d_vertices[to].z = ((d3d_vertices[a].z) - (d3d_vertices[b].z));
}
