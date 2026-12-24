// vertex.cpp: the list of vertices. The file's name is not known; this one is ours.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

#pragma auto_inline(off)

struct vertex_t {
    float d[8];
    vertex_t() {}
};
// GLOBAL: SPEL 0x4ea388
T_ARRAY<vertex_t> vertex_ptr("vertex_ptr", "vertex_t");

// SYNTHETIC: SPEL 0x4643d0
// ?init@?$T_ARRAY@Uvertex_t@@@@QAEXH@Z

// SYNTHETIC: SPEL 0x45c450
// $E6
// SYNTHETIC: SPEL 0x45c460
// $E1
// SYNTHETIC: SPEL 0x45c520
// $E5
// SYNTHETIC: SPEL 0x45c530
// $E4

// FUNCTION: SPEL 0x45c590
int init_vertices(int n)
{
    vertex_ptr.init(n);
    return 0;
}

// FUNCTION: SPEL 0x45c5b0
int exit_vertices()
{
    vertex_ptr.exit();
    return 0;
}

// FUNCTION: SPEL 0x45c610
int new_vertex()
{
    return vertex_ptr.get_new();
}

// FUNCTION: SPEL 0x45c7f0
void free_vertex(int vertex)
{
    vertex_ptr.free(vertex);
}

// FUNCTION: SPEL 0x45c6b0
int new_vertices_run(int n)
{
    return vertex_ptr.get_new(n);
}
