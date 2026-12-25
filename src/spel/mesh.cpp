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

// D3DVERTEX, D3DLVERTEX and D3DTLVERTEX, 32 bytes each.
struct Vertex {
    float d[8];
    Vertex() {}
};
struct LVertex {
    float d[8];
    LVertex() {}
};
struct ScreenVertex {
    float d[8];
    ScreenVertex() {}
};

class c_mesh {
public:
    void draw_clipped();
    // FUNCTION: SPEL 0x454ab0
    void prepare();
    // FUNCTION: SPEL 0x455700
    void draw();
    c_mesh();
    ~c_mesh();
    void create(int vertices, int triangles);
    void release();
    int create_vertices(int n);
    int create_triangles(int n);
    void release_vertices();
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
    int fill;                // +0x08 1 only its lines, 2 only its corners
    char pad0c[0x6c];
    Vertex *vertices;        // +0x78
    int vertex_count;        // +0x7c
    LVertex *lvertices;      // +0x80
    int lvertex_count;       // +0x84
    ScreenVertex *screen;    // +0x88 the corners on the screen
    int screen_count;        // +0x8c
    char *flags;             // +0x90 a byte for each vertex
    char *flags2;            // +0x94
    unsigned short *indices; // +0x98
    int index_count;         // +0x9c
    unsigned short *drawn;   // +0xa0
    int drawn_count;         // +0xa4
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
void c_mesh::create(int vertices, int triangles)
{
    if (type == 0)
        fatal_error(" %s(%d) : error unknown mesh type init\n", "MESH.CPP", 288);
    create_vertices(vertices);
    create_triangles(triangles);
}

// FUNCTION: SPEL 0x4543b0
void c_mesh::release()
{
    release_vertices();
    release_triangles();
}

// FUNCTION: SPEL 0x4543d0
int c_mesh::create_vertices(int n)
{
    if (n <= 0)
        fatal_error(" %s(%d) : trying to allocate negative or zero vertices %d\n", "MESH.CPP", 308, vertex_count);
    release_vertices();
    switch (type) {
    case 1:
        vertices = new Vertex[n];
        vertex_count = n;
        allocated = 1;
        break;
    case 2:
        lvertices = new LVertex[n];
        lvertex_count = n;
        allocated = 2;
        break;
    }
    screen = new ScreenVertex[n];
    flags = new char[n];
    flags2 = new char[n];
    screen_count = n;
    return 0;
}

// FUNCTION: SPEL 0x4544b0
int c_mesh::create_triangles(int n)
{
    release_triangles();
    indices = new unsigned short[n];
    index_count = n;
    drawn = new unsigned short[n];
    drawn_count = n;
    return 0;
}

// The two lists of flags stay allocated.
// FUNCTION: SPEL 0x454500
void c_mesh::release_vertices()
{
    switch (allocated) {
    case 1:
        if (vertex_count) {
            delete[] vertices;
            vertex_count = 0;
            vertices = 0;
        }
        break;
    case 2:
        if (lvertex_count) {
            delete[] lvertices;
            lvertex_count = 0;
            lvertices = 0;
        }
        break;
    }
    if (screen_count) {
        delete[] screen;
        screen_count = 0;
        screen = 0;
    }
    allocated = 0;
}

// FUNCTION: SPEL 0x454580
void c_mesh::release_triangles()
{
    if (index_count) {
        delete[] indices;
        index_count = 0;
        indices = 0;
        delete[] drawn;
        drawn_count = 0;
        drawn = 0;
    }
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

// GLOBAL: SPEL 0x4eab84
extern int clip_meshes;
// FUNCTION: SPEL 0x454110
void draw_mesh(int i)
{
    if (clip_meshes)
        d3d_meshes.get_data(i, "MESH.CPP", 238).draw_clipped();
    else
        d3d_meshes.get_data(i, "MESH.CPP", 240).draw();
}

#include "com.h"
struct IDirect3DDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual void __stdcall m74() = 0;
    virtual long __stdcall DrawIndexedPrimitive(int type, int vertex_type, void *vertices, unsigned long count, unsigned short *indices, unsigned long index_count, unsigned long flags) = 0; // +0x78
};
class D3Device {
public:
    char pad00[0x25c];
    IDirect3DDevice_ *device;    // +0x25c
    char pad260[0x14];
    int ready;                   // +0x274
    char pad278[0x4c];
    int fill_mode;               // +0x2c4 1 corners, 2 lines, 3 whole
    void check_ready()
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }
    void set_fill_mode(int mode)
    {
        check_ready();
        if (fill_mode != mode) {
            fill_mode = mode;
            long result = device->SetRenderState(8, mode);
            if (result)
                fatal_error(" %s(%d) : *FILL MODE* error setting light state <%s>\n", "c:\\visual~1\\dplib\\d3dev.inl", 462, d3d_error(result));
        }
    }
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;

// FUNCTION: SPEL 0x455970
void c_mesh::draw_clipped()
{
    prepare();
    int old = d3_device.fill_mode;
    int changed = 0;
    switch (fill) {
    case 0:
        break;
    case 2:
        if (old != 1) {
            d3_device.set_fill_mode(1);
            changed = 1;
        }
        break;
    case 1:
        if (old != 2) {
            changed = 1;
            d3_device.set_fill_mode(2);
        }
        break;
    }
    if (drawn_count && type > 0 && type <= 2) {
        long result = d3_device.device->DrawIndexedPrimitive(4, 3, screen, screen_count, drawn, drawn_count, 8);
        if (result)
            fatal_error(" %s(%d) : D3DError DrawPrimitive : %s\n", "MESH.CPP", 761, d3d_error(result));
    }
    if (changed)
        d3_device.set_fill_mode(old);
}
