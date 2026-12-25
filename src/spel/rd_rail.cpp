// rd_rail.cpp: the list of crash barriers. The file is named by its __FILE__.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
// The game leaves out the checks of [].
#define ARRAY_NO_CHECKS
#include <array.hpp>

#pragma auto_inline(off)

struct Vector {
    float x, y, z;
};
struct Matrix {
    float m[16];
};
// The unit matrix.
// GLOBAL: SPEL 0x4ea468
extern Matrix identity;

class c_rail {
public:
    c_rail();
    ~c_rail();
    // FUNCTION: SPEL 0x44c440
    void set(Vector from, Vector to);
    Vector column0();
    char pad00[0x1c];
    Matrix matrix;           // +0x1c
    char pad5c[4];
};
// GLOBAL: SPEL 0x4ea340
T_ARRAY<c_rail> g_rails("g_rails", "c_rail");

// SYNTHETIC: SPEL 0x44c600
// ?init@?$T_ARRAY@Vc_rail@@@@QAEXH@Z

// SYNTHETIC: SPEL 0x44bfe0
// $E6
// SYNTHETIC: SPEL 0x44bff0
// $E1
// SYNTHETIC: SPEL 0x44c0d0
// $E5
// SYNTHETIC: SPEL 0x44c0e0
// $E4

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
int new_rail(Vector from, Vector to)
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
Vector c_rail::column0()
{
    Vector v;
    v.x = matrix.m[0];
    v.y = matrix.m[4];
    v.z = matrix.m[8];
    return v;
}
