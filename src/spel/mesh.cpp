// mesh.cpp: the meshes. The file is named by its __FILE__ (MESH.CPP, 0x452330).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#define STRING_IN_CLASS
#include "str.h"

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
    // FUNCTION: SPEL 0x455b50
    void load(const char *file);
    void set_type(int t)
    {
        if (!allocated)
            type = t;
        else
            fatal_error(" %s(%d) : illegal change of mesh type\n", "c:\\visual~1\\dplib\\mesh.inl", 17);
    }
    int type;                // +0x00
    int allocated;           // +0x04 the type of the vertices it has, 0 for none
    char pad08[0xa0];
    char *name;              // +0xa8 a String
    int name_state, name_size;
    char padb4[8];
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

// FUNCTION: SPEL 0x452330
int find_mesh(const char *name)
{
    for (int i = 0; i < d3d_meshes.count; i++)
        if (d3d_meshes.get_used(i))
            if (((String &)d3d_meshes.get_data(i, "MESH.CPP", 40).name) == name)
                return i;
    return -1;
}

// FUNCTION: SPEL 0x4525c0
int new_mesh();

// FUNCTION: SPEL 0x452470
int load_plain_mesh(const char *file)
{
    int i = new_mesh();
    d3d_meshes.get_data(i, "MESH.CPP", 54).set_type(1);
    d3d_meshes.get_data(i, "MESH.CPP", 55).load(file);
    return i;
}

// FUNCTION: SPEL 0x4525c0
int new_mesh()
{
    return d3d_meshes.get_new();
}

// FUNCTION: SPEL 0x452660
int load_mesh(int type, const char *file)
{
    int i = new_mesh();
    d3d_meshes.get_data(i, "MESH.CPP", 64).set_type(type);
    d3d_meshes.get_data(i, "MESH.CPP", 65).load(file);
    return i;
}

// FUNCTION: SPEL 0x4537b0
void free_mesh(int i)
{
    d3d_meshes.get_data(i, "MESH.CPP", 166).release();
    d3d_meshes.free(i);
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
