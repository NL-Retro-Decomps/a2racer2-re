// rd_chnks.cpp: the list of road chunks.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_chunk {
public:
    c_chunk();
    ~c_chunk();
    // FUNCTION: SPEL 0x442b00
    void load(const char *name);
    // FUNCTION: SPEL 0x4431b0
    void place(void *p);
    float height(float x, float z);
    void fn_4437c0(int a);
    char pad00[0x3c];
    float nx, ny, nz;        // +0x3c the ground plane
    char pad48[0x94];
    float d;                 // +0xdc
    char pade0[0xa4];
};

// FUNCTION: SPEL 0x44bc30
void exit_planes();

// GLOBAL: SPEL 0x4e65e0
T_ARRAY<c_chunk> g_chunks("g_chunks", "c_chunk");

// SYNTHETIC: SPEL 0x4427c0
// $E6
// SYNTHETIC: SPEL 0x4427d0
// $E1
// SYNTHETIC: SPEL 0x4428b0
// $E5
// SYNTHETIC: SPEL 0x4428c0
// $E4

// SYNTHETIC: SPEL 0x4437d0
// ?init@?$T_ARRAY@Vc_chunk@@@@QAEXH@Z

// FUNCTION: SPEL 0x442960
void exit_chunks()
{
    g_chunks.exit();
    exit_planes();
}

// FUNCTION: SPEL 0x4429e0
int load_chunk(const char *name, void *p)
{
    int i = g_chunks.get_new();
    trace("loading chunk: %d\n", i);
    g_chunks.data[i].load(name);
    g_chunks.data[i].place(p);
    return i;
}

// The height of the ground plane.
// FUNCTION: SPEL 0x442f00
float c_chunk::height(float x, float z)
{
    return (d - nx * x - nz * z) / ny;
}

// FUNCTION: SPEL 0x4437c0
void c_chunk::fn_4437c0(int a)
{
}
