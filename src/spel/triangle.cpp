// triangle.cpp: the list of triangles.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct triangle_t {
    char pad00[8];
};

// GLOBAL: SPEL 0x4ea3d0
T_ARRAY<triangle_t> triangle_ptr("triangle_ptr", "triangle_t");

// SYNTHETIC: SPEL 0x45bec0
// $E4
// SYNTHETIC: SPEL 0x45bed0
// $E1
// SYNTHETIC: SPEL 0x45bf90
// $E3
// SYNTHETIC: SPEL 0x45bfa0
// $E2

// FUNCTION: SPEL 0x45c000
int init_triangles(int n)
{
    triangle_ptr.init(n);
    return 0;
}

// FUNCTION: SPEL 0x45c100
void exit_triangles()
{
    triangle_ptr.exit();
}

// FUNCTION: SPEL 0x45c160
int new_triangle()
{
    return triangle_ptr.get_new();
}

// FUNCTION: SPEL 0x45c200
int new_triangles_run(int n)
{
    return triangle_ptr.get_new(n);
}

// FUNCTION: SPEL 0x45c340
void free_triangle(int i)
{
    triangle_ptr.free(i);
}

// FUNCTION: SPEL 0x45c3c0
void free_triangles_run(int first, int n)
{
    for (int i = first; i < first + n; i++)
        triangle_ptr.free(i);
}

inline double sign(double d)
{
    if (d > 0.0)
        return 1.0;
    if (d == 0.0)
        return 0.0;
    return -1.0;
}

// Is the point in the right-angled triangle with the corners 1 and 2 and the right angle at (x1, y2)?
// FUNCTION: SPEL 0x456c80
int in_triangle_a(float px, float py, float x1, float x2, float y1, float y2)
{
    double a = sign((px - x1) * (x2 - x1) + (py - y1) * (y2 - y1));
    double b = sign((py - y2) * (y1 - y2));
    double c = sign((px - x2) * (x1 - x2));
    if (a == b && a == c)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x456da0
int in_triangle_b(float px, float py, float x1, float x2, float y1, float y2)
{
    double a = sign((px - x1) * (x2 - x1));
    double b = sign((px - x2) * (x1 - x2) + (py - y2) * (y1 - y2));
    double c = sign((py - y1) * (y2 - y1));
    if (a == b && a == c)
        return 1;
    return 0;
}
