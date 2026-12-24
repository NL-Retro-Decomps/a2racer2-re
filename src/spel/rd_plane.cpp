// rd_plane.cpp: the list of collision planes.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

#include <stdio.h>

// D3DLVERTEX
struct LVertex {
    float x, y, z;           // +0x00
    int reserved;            // +0x0c
    unsigned color;          // +0x10
    unsigned specular;       // +0x14
    float tu, tv;            // +0x18
};
class c_plane {
public:
    LVertex v[4];            // +0x00
    unsigned short index[2][3]; // +0x80
    c_plane();
    ~c_plane();
    void read(FILE *file);
    void load(FILE *file);
};

// GLOBAL: SPEL 0x4ea2f8
T_ARRAY<c_plane> g_planes("g_planes", "c_plane");

// SYNTHETIC: SPEL 0x44baa0
// $E6
// SYNTHETIC: SPEL 0x44bab0
// $E1
// SYNTHETIC: SPEL 0x44bb90
// $E5
// SYNTHETIC: SPEL 0x44bba0
// $E4

// SYNTHETIC: SPEL 0x44be80
// ?init@?$T_ARRAY@Vc_plane@@@@QAEXH@Z

// FUNCTION: SPEL 0x44bc20
void init_planes(int n)
{
    g_planes.init(n);
}

// FUNCTION: SPEL 0x44bc30
void exit_planes()
{
    g_planes.exit();
}

// FUNCTION: SPEL 0x44bcb0
int new_plane(FILE *file)
{
    int i = g_planes.get_new();
    g_planes.data[i].load(file);
    return i;
}

// FUNCTION: SPEL 0x44bd70
void free_plane(int i)
{
    g_planes.used[i] = 0;
}

// FUNCTION: SPEL 0x44bd80
c_plane::c_plane()
{
    for (int i = 0; i < 4; i++) {
        v[i].specular = 0;
        v[i].color = 0xffffff;
    }
}

// FUNCTION: SPEL 0x44bda0
c_plane::~c_plane()
{
}

// FUNCTION: SPEL 0x44bdb0
void c_plane::read(FILE *file)
{
    int i;
    for (i = 0; i < 4; i++) {
        fread(&v[i].x, 4, 1, file);
        fread(&v[i].y, 4, 1, file);
        fread(&v[i].z, 4, 1, file);
        fread(&v[i].tu, 4, 1, file);
        fread(&v[i].tv, 4, 1, file);
    }
    for (i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++) {
            int n;
            fread(&n, 4, 1, file);
            index[i][j] = n;
        }
}

// FUNCTION: SPEL 0x44be60
void c_plane::load(FILE *file)
{
    read(file);
}

// FUNCTION: SPEL 0x44be70
void fn_44be70()
{
}
