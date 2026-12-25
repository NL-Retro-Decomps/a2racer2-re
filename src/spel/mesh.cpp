// mesh.cpp: the meshes. The file is named by its __FILE__ (MESH.CPP, 0x452330).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_mesh {
public:
    c_mesh();
    ~c_mesh();
    void create(void *a, void *b);
    void release();
    // FUNCTION: SPEL 0x4543d0
    void create_vertices(void *a);
    // FUNCTION: SPEL 0x4544b0
    void create_triangles(void *b);
    // FUNCTION: SPEL 0x454500
    void release_vertices();
    // FUNCTION: SPEL 0x454580
    void release_triangles();
    int type;                // +0x00
    char pad04[0xb8];
};

// GLOBAL: SPEL 0x4ea898
T_ARRAY<c_mesh> d3d_meshes("c_mesh", "_d3d_mesh_ptr");

// SYNTHETIC: SPEL 0x452120
// $E6
// SYNTHETIC: SPEL 0x452130
// $E1
// SYNTHETIC: SPEL 0x452210
// $E5
// SYNTHETIC: SPEL 0x452220
// $E4

// SYNTHETIC: SPEL 0x464730
// ?init@?$T_ARRAY@Vc_mesh@@@@QAEXH@Z

// FUNCTION: SPEL 0x4522a0
void init_meshes(int n)
{
    d3d_meshes.init(n);
}

// FUNCTION: SPEL 0x4522b0
void exit_meshes()
{
    d3d_meshes.exit();
}

// FUNCTION: SPEL 0x4525c0
int new_mesh()
{
    return d3d_meshes.get_new();
}

// FUNCTION: SPEL 0x454370
void c_mesh::create(void *a, void *b)
{
    if (type == 0)
        fatal_error(" %s(%d) : error unknown mesh type init\n", "MESH.CPP", 288);
    create_vertices(a);
    create_triangles(b);
}

// FUNCTION: SPEL 0x4543b0
void c_mesh::release()
{
    release_vertices();
    release_triangles();
}

// What it holds is not known.
class MeshPart {
public:
    MeshPart();
    ~MeshPart();
    int f00;
};

// FUNCTION: SPEL 0x455f00
MeshPart::MeshPart()
{
    f00 = 0;
}

// FUNCTION: SPEL 0x455f10
MeshPart::~MeshPart()
{
}

// FUNCTION: SPEL 0x456300
void fn_456300()
{
}
