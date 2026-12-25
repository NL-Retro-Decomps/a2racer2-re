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
    float x, y, z;
    float nx, ny, nz;
    float u, v;
};
struct LVertex {
    float x, y, z;
    unsigned long reserved;
    unsigned long colour;
    unsigned long specular;
    float u, v;
};
struct ScreenVertex {
    float x, y, z, rhw;
    unsigned long colour;
    unsigned long specular;
    float u, v;
    ScreenVertex() {}
};

#define MESH_INL "c:\\visual~1\\dplib\\mesh.inl"

class c_mesh {
public:
    void draw_clipped();
    void prepare();
    void draw();
    c_mesh();
    ~c_mesh();
    void create(int vertices, int triangles);
    void release();
    int create_vertices(int n);
    int create_triangles(int n);
    void release_vertices();
    void release_triangles();
    int load(const char *file);
    void set_type(int t)
    {
        if (!allocated)
            type = t;
        else
            fatal_error(" %s(%d) : illegal change of mesh type\n", MESH_INL, 17);
    }
    // FUNCTION: SPEL 0x455ea0
    void find_bounds();
    void restore(int from);
    // FUNCTION: SPEL 0x463a50
    void check(const char *file, int line)
    {
        if (!allocated)
            fatal_error(" %s(%d) : mesh has not been initialised\n", file, line);
    }
    unsigned short get_index(int i)
    {
        check(MESH_INL, 46);
        if (i < 0 || i >= index_count)
            fatal_error(" %s(%d) : getting index [ %d ] is out of INDEX bounds [0..%d]\n", MESH_INL, 50, i, vertex_count);
        return indices[i];
    }
    // SYNTHETIC: SPEL 0x463bc0
    // ?set_index@c_mesh@@QAEXHG@Z
    void set_index(int i, unsigned short index)
    {
        check(MESH_INL, 60);
        if (i < 0 || i >= index_count)
            fatal_error(" %s(%d) : getting index [ %d ] is out of INDEX bounds [0..%d]\n", MESH_INL, 64, i, vertex_count);
        indices[i] = index;
    }
    // FUNCTION: SPEL 0x463c20
    Vertex get_vertex(int i);
    // FUNCTION: SPEL 0x463db0
    LVertex get_lvertex(int i);
    // SYNTHETIC: SPEL 0x463a80
    // ?set_vertex@c_mesh@@QAEXHUVertex@@@Z
    void set_vertex(int i, Vertex v)
    {
        check(MESH_INL, 89);
        // Without effect. The game's function had about this much more in it that left no instructions: the
        // compiler puts it inline in 0x452c00 but calls it in 0x453390. What it was is not known.
        v.x = v.x;
        v.y = v.y;
        v.z = v.z;
        switch (type) {
        case 2:
            if (i < 0 || i >= lvertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 95, i, lvertex_count);
            lvertices[i].x = v.x;
            lvertices[i].y = v.y;
            lvertices[i].z = v.z;
            lvertices[i].u = v.u;
            lvertices[i].v = v.v;
            lvertices[i].colour = 0xffffff;
            lvertices[i].specular = 0;
            break;
        case 1:
            if (i < 0 || i >= vertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 107, i, lvertex_count);
            vertices[i] = v;
            break;
        }
    }
    // SYNTHETIC: SPEL 0x463ca0
    // ?set_lvertex@c_mesh@@QAEXHULVertex@@@Z
    void set_lvertex(int i, LVertex v)
    {
        check(MESH_INL, 118);
        switch (type) {
        case 2:
            if (i < 0 || i >= lvertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 124, i, lvertex_count);
            lvertices[i] = v;
            break;
        case 1:
            if (i < 0 || i >= vertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 130, i, lvertex_count);
            vertices[i].x = v.x;
            vertices[i].y = v.y;
            vertices[i].z = v.z;
            vertices[i].nx = v.x;
            vertices[i].ny = v.y;
            vertices[i].nz = v.z;
            vertices[i].u = v.u;
            vertices[i].v = v.v;
            break;
        }
    }
    void set_file_vertex(int i, Vertex v)
    {
        check(MESH_INL, 148);
        switch (type) {
        case 2:
            if (i < 0 || i >= lvertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 154, i, lvertex_count);
            lvertices[i].x = v.x;
            lvertices[i].y = v.y;
            lvertices[i].z = v.z;
            lvertices[i].u = v.u;
            lvertices[i].v = v.v;
            lvertices[i].colour = 0xffffff;
            lvertices[i].specular = 0;
            break;
        case 1:
            if (i < 0 || i >= vertex_count)
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, 166, i, lvertex_count);
            vertices[i].x = v.x;
            vertices[i].y = v.y;
            vertices[i].z = v.z;
            vertices[i].nx = v.nx;
            vertices[i].ny = v.ny;
            vertices[i].nz = v.nz;
            vertices[i].u = v.u;
            vertices[i].v = v.v;
            break;
        }
    }
    void place_on_texture(int texture);
    void take_off_texture(int texture);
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
    unsigned char *flags;    // +0x90 for each vertex, whether it is on the screen
    char *flags2;            // +0x94
    short *indices;          // +0x98
    int index_count;         // +0x9c
    short *drawn;            // +0xa0
    int drawn_count;         // +0xa4
    char *name;              // +0xa8 a String
    int name_state, name_size;
    char padb4[4];
    int texture;             // +0xb8 the texture its corners are placed on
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

// SYNTHETIC: SPEL 0x464890
// ?get_data@?$T_ARRAY@Vc_mesh@@@@QAEAAVc_mesh@@HPBDH@Z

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

// FUNCTION: SPEL 0x4527b0
int copy_mesh(int from)
{
    int mesh = new_mesh();
    int type = d3d_meshes.get_data(from, "MESH.CPP", 74).type;
    d3d_meshes.get_data(mesh, "MESH.CPP", 74).set_type(type);
    d3d_meshes.get_data(mesh, "MESH.CPP", 75).restore(from);
    ((String &)d3d_meshes.get_data(mesh, "MESH.CPP", 76).name) = "copy mesh";
    return mesh;
}

// FUNCTION: SPEL 0x452a20
int copy_mesh_as(int type, int from)
{
    int mesh = new_mesh();
    d3d_meshes.get_data(mesh, "MESH.CPP", 85).set_type(type);
    d3d_meshes.get_data(mesh, "MESH.CPP", 86).restore(from);
    ((String &)d3d_meshes.get_data(mesh, "MESH.CPP", 87).name) = "copy mesh";
    return mesh;
}

// FUNCTION: SPEL 0x452c00
int make_mesh(const Vertex *vertices, int n, const unsigned short *indices, int index_count)
{
    int mesh = new_mesh();
    d3d_meshes.get_data(mesh, "MESH.CPP", 101).set_type(1);
    d3d_meshes.get_data(mesh, "MESH.CPP", 102).create(n, index_count);
    int i;
    for (i = 0; i < n; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 106).set_vertex(i, vertices[i]);
    for (i = 0; i < index_count; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 109).set_index(i, indices[i]);
    d3d_meshes.get_data(mesh, "MESH.CPP", 111).find_bounds();
    ((String &)d3d_meshes.get_data(mesh, "MESH.CPP", 112).name) = "static mesh";
    return mesh;
}

// FUNCTION: SPEL 0x452fc0
int make_lit_mesh(const LVertex *vertices, int n, const unsigned short *indices, int index_count)
{
    int mesh = new_mesh();
    d3d_meshes.get_data(mesh, "MESH.CPP", 125).set_type(2);
    d3d_meshes.get_data(mesh, "MESH.CPP", 126).create(n, index_count);
    int i;
    for (i = 0; i < n; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 130).set_lvertex(i, vertices[i]);
    for (i = 0; i < index_count; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 133).set_index(i, indices[i]);
    d3d_meshes.get_data(mesh, "MESH.CPP", 135).find_bounds();
    ((String &)d3d_meshes.get_data(mesh, "MESH.CPP", 136).name) = "static mesh";
    return mesh;
}

// GLOBAL: SPEL 0x4ea388
extern T_ARRAY<Vertex> vertex_ptr;

// FUNCTION: SPEL 0x453390
int make_mesh_from_list(int first, int n, const unsigned short *indices, int index_count)
{
    int mesh = new_mesh();
    d3d_meshes.get_data(mesh, "MESH.CPP", 149).set_type(1);
    d3d_meshes.get_data(mesh, "MESH.CPP", 150).create(n, index_count);
    int i;
    for (i = 0; i < n; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 152).set_vertex(i, vertex_ptr[first + i]);
    for (i = 0; i < index_count; i++)
        d3d_meshes.get_data(mesh, "MESH.CPP", 155).set_index(i, indices[i]);
    d3d_meshes.get_data(mesh, "MESH.CPP", 157).find_bounds();
    ((String &)d3d_meshes.get_data(mesh, "MESH.CPP", 158).name) = "static mesh";
    return mesh;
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

// As arrays of them are made: with a constructor, which does nothing. These two types are ours.
struct NewVertex : Vertex {
    NewVertex() {}
};
struct NewLVertex : LVertex {
    NewLVertex() {}
};

// FUNCTION: SPEL 0x4543d0
int c_mesh::create_vertices(int n)
{
    if (n <= 0)
        fatal_error(" %s(%d) : trying to allocate negative or zero vertices %d\n", "MESH.CPP", 308, vertex_count);
    release_vertices();
    switch (type) {
    case 1:
        vertices = new NewVertex[n];
        vertex_count = n;
        allocated = 1;
        break;
    case 2:
        lvertices = new NewLVertex[n];
        lvertex_count = n;
        allocated = 2;
        break;
    }
    screen = new ScreenVertex[n];
    flags = new unsigned char[n];
    flags2 = new char[n];
    screen_count = n;
    return 0;
}

// FUNCTION: SPEL 0x4544b0
int c_mesh::create_triangles(int n)
{
    release_triangles();
    indices = new short[n];
    index_count = n;
    drawn = new short[n];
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

// The string's conversion to its text; str.h does not have it.
inline const char *text_of(String &s)
{
    if (!s.state) fatal_error(string_not_initialised, "c:\\visual~1\\dplib\\str.h", 34);
    return s.data;
}

// Makes it a copy of another mesh.
// FUNCTION: SPEL 0x4545d0
void c_mesh::restore(int from)
{
    int n = 0;
    release();
    int index_count = d3d_meshes.get_data(from, "MESH.CPP", 406).index_count;
    switch (d3d_meshes.get_data(from, "MESH.CPP", 408).type) {
    case 1:
        n = d3d_meshes.get_data(from, "MESH.CPP", 410).vertex_count;
        break;
    case 2:
        n = d3d_meshes.get_data(from, "MESH.CPP", 413).lvertex_count;
        break;
    default:
        fatal_error(" %s(%d) : corrupt mesh type, during copy : filename[%s] mesh number [%d]\n", "MESH.CPP", 416, text_of((String &)d3d_meshes.get_data(from, "MESH.CPP", 416).name), from);
    }
    create(n, index_count);
    int i;
    for (i = 0; i < n; i++)
        if (d3d_meshes.get_data(from, "MESH.CPP", 423).type == 1)
            set_vertex(i, d3d_meshes.get_data(from, "MESH.CPP", 424).get_vertex(i));
        else
            set_lvertex(i, d3d_meshes.get_data(from, "MESH.CPP", 426).get_lvertex(i));
    for (i = 0; i < index_count; i++)
        set_index(i, d3d_meshes.get_data(from, "MESH.CPP", 432).get_index(i));
    find_bounds();
}

#include <math.h>
#pragma intrinsic(fabs, sqrt)

struct Corner {
    float x, y, z;
    void set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
// The box around a mesh.
class MeshPart {
public:
    MeshPart();
    ~MeshPart();
    void find_bounds(const Vertex *vertices, int count);
    void find_lit_bounds(const LVertex *vertices, int count);
    // FUNCTION: SPEL 0x456310
    int on_screen();
    int known;               // +0x00
    Corner corners[8];       // +0x04
    float f64;               // +0x64 on_screen leaves the depth of the last corner here
    float radius;            // +0x68 its height does not count
};

// FUNCTION: SPEL 0x455f00
MeshPart::MeshPart()
{
    known = 0;
}

// FUNCTION: SPEL 0x455f10
MeshPart::~MeshPart()
{
}

// FUNCTION: SPEL 0x455f20
void MeshPart::find_bounds(const Vertex *vertices, int count)
{
    float min_x = vertices[0].x, max_x = vertices[0].x;
    float min_y = vertices[0].y, max_y = vertices[0].y;
    float min_z = vertices[0].z, max_z = vertices[0].z;
    for (int i = 0; i < count; i++) {
        if (min_x > vertices[i].x)
            min_x = vertices[i].x;
        if (min_y > vertices[i].y)
            min_y = vertices[i].y;
        if (min_z > vertices[i].z)
            min_z = vertices[i].z;
        if (max_x < vertices[i].x)
            max_x = vertices[i].x;
        if (max_y < vertices[i].y)
            max_y = vertices[i].y;
        if (max_z < vertices[i].z)
            max_z = vertices[i].z;
    }
    known = 1;
    corners[0].set(min_x, min_y, min_z);
    corners[1].set(max_x, min_y, min_z);
    corners[2].set(max_x, max_y, min_z);
    corners[3].set(min_x, max_y, min_z);
    corners[4].set(min_x, min_y, max_z);
    corners[5].set(max_x, min_y, max_z);
    corners[6].set(max_x, max_y, max_z);
    corners[7].set(min_x, max_y, max_z);
    float x = (max_x - min_x) * 0.5f;
    float z = (max_z - min_z) * 0.5f;
    radius = sqrt((x * x) + (z * z));
}

// FUNCTION: SPEL 0x456110
void MeshPart::find_lit_bounds(const LVertex *vertices, int count)
{
    float min_x = vertices[0].x, max_x = vertices[0].x;
    float min_y = vertices[0].y, max_y = vertices[0].y;
    float min_z = vertices[0].z, max_z = vertices[0].z;
    for (int i = 0; i < count; i++) {
        if (min_x > vertices[i].x)
            min_x = vertices[i].x;
        if (min_y > vertices[i].y)
            min_y = vertices[i].y;
        if (min_z > vertices[i].z)
            min_z = vertices[i].z;
        if (max_x < vertices[i].x)
            max_x = vertices[i].x;
        if (max_y < vertices[i].y)
            max_y = vertices[i].y;
        if (max_z < vertices[i].z)
            max_z = vertices[i].z;
    }
    known = 1;
    corners[0].set(min_x, min_y, min_z);
    corners[1].set(max_x, min_y, min_z);
    corners[2].set(max_x, max_y, min_z);
    corners[3].set(min_x, max_y, min_z);
    corners[4].set(min_x, min_y, max_z);
    corners[5].set(max_x, min_y, max_z);
    corners[6].set(max_x, max_y, max_z);
    corners[7].set(min_x, max_y, max_z);
    float x = (max_x - min_x) * 0.5f;
    float z = (max_z - min_z) * 0.5f;
    radius = sqrt((x * x) + (z * z));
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
struct Matrix {
    float m[4][4];
};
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
    virtual long __stdcall SetTransform(int state, const Matrix *m) = 0; // +0x68
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual void __stdcall m74() = 0;
    virtual long __stdcall DrawIndexedPrimitive(int type, int vertex_type, void *vertices, unsigned long count, short *indices, unsigned long index_count, unsigned long flags) = 0; // +0x78
};
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
// A texture's record.
struct TextureInfo {
    unsigned long handle;    // +0x00
    char pad04[0x30];
    float u, v;              // +0x34 where it is in its page
    char pad3c[8];
    int in_page;             // +0x44
};
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureInfo> d3d_texture_list;

class D3Device {
public:
    char pad00[0x19c];
    Matrix projection;           // +0x19c
    Matrix view;                 // +0x1dc
    Matrix world;                // +0x21c
    IDirect3DDevice_ *device;    // +0x25c
    char pad260[0x14];
    int ready;                   // +0x274
    char pad278[0x1c];
    int texture;                 // +0x294 the texture that is set
    char pad298[0x2c];
    int fill_mode;               // +0x2c4 1 corners, 2 lines, 3 whole
    // FUNCTION: SPEL 0x463b90
    void check(const char *file, int line)
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }
    void set_world(Matrix m)
    {
        check(D3DEV_INL, 17);
        world = m;
        long result = device->SetTransform(1, &world);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 20, d3d_error(result));
    }
    void set_texture(int index)
    {
        check(D3DEV_INL, 282);
        if (texture != index) {
            texture = index;
            long result = device->SetRenderState(1, d3d_texture_list.get_data(index, D3DEV_INL, 289).handle);
            if (result)
                fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_INL, 290, d3d_error(result));
        }
    }
    void set_fill_mode(int mode)
    {
        check(D3DEV_INL, 455);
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

#include <string.h>
#include <stdlib.h>
// GLOBAL: SPEL 0x4ea4b8
extern Matrix zero;
inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m = zero;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                m.m[i][j] += (b.m[i][k] * a.m[k][j]);
    return m;
}
struct Vec4 {
    float x, y, z, w;
    Vec4() { x = 0; y = 0; z = 0; w = 1; }
    float &operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
    Vec4(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    Vec4(const Corner &v) { x = v.x; y = v.y; z = v.z; w = 1; }
};
inline Vec4 operator*(const Vec4 &v, const Matrix &m)
{
    Vec4 to;
    for (int j = 0; j < 4; j++) {
        float sum = 0;
        for (int k = 0; k < 4; k++)
            sum += v[k] * m.m[k][j];
        to[j] = sum;
    }
    return to;
}

inline int outside(float at, int size)
{
    return at < 0.0 || at > size;
}
// A triangle in the order it is drawn in without a z-buffer.
struct SortedTriangle {
    int a, b, c;
    float key;
};
// FUNCTION: SPEL 0x454a60
int compare_keys(const void *a, const void *b);
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4ea83c
extern int zbuffer_on;

inline Corner *corner_of(int type, Vertex *vertices, LVertex *lvertices, int i)
{
    if (type == 2)
        return (Corner *)&lvertices[i];
    return (Corner *)&vertices[i];
}

// Works out where the corners are on the screen and which triangles have one there.
// Not matching yet.
// FUNCTION: SPEL 0x454ab0
void c_mesh::prepare()
{
    float half_width = display_width / 2;
    float half_height = display_height / 2;
    Matrix world = d3_device.world;
    Matrix view = d3_device.view;
    Matrix m = view * world;
    Matrix projection = d3_device.projection;
    m = projection * m;
    memset(flags, 0, screen_count);
    memset(flags2, 0, screen_count);
    int i;
    for (i = 0; i < screen_count; i++) {
        unsigned char inside = 1;
        Vec4 v(*corner_of(type, vertices, lvertices, i));
        v = v * m;
        float scale = half_width / v.w;
        screen[i].x = v.x * scale + half_width;
        if (outside(screen[i].x, display_width))
            inside = 0;
        screen[i].y = v.y * scale + half_height;
        screen[i].z = v.z;
        if (outside(screen[i].y, display_height))
            inside = 0;
        if (v.w < 1.0) {
            inside = 0;
            if (v.w >= 0.0)
                v.w = 1;
            if (v.w >= -1.0 && v.w < 0.0)
                v.w = -1;
        }
        screen[i].rhw = scale;
        if (type == 2) {
            screen[i].colour = lvertices[i].colour;
            screen[i].specular = lvertices[i].specular;
            screen[i].u = lvertices[i].u;
            screen[i].v = lvertices[i].v;
        } else {
            screen[i].colour = 0xffffff;
            screen[i].specular = 0xff000000;
            screen[i].u = vertices[i].u;
            screen[i].v = vertices[i].v;
        }
        flags[i] = inside;
    }
    int n = index_count / 3;
    if (n * 3 != index_count)
        fatal_error(" %s(%d) : illegal index count\n");
    if (zbuffer_on) {
        int at = 0;
        for (i = 0; i < n; i++) {
            short *t = &indices[i * 3];
            int a = t[0];
            int b = t[1];
            int c = t[2];
            if (flags[a] + flags[b] + flags[c]) {
                drawn[at++] = a;
                drawn[at++] = b;
                drawn[at++] = c;
            }
        }
        drawn_count = at;
    } else {
        int count = 0;
        SortedTriangle *list = (SortedTriangle *)malloc(n * sizeof(SortedTriangle));
        for (i = 0; i < n; i++) {
            short *t = &indices[i * 3];
            int a = t[0];
            int b = t[1];
            int c = t[2];
            if (flags[a] + flags[b] + flags[c]) {
                list[count].a = a;
                list[count].b = b;
                list[count].c = c;
                list[count].key = screen[c].z;
                count++;
            }
        }
        qsort(list, count, sizeof(SortedTriangle), compare_keys);
        int at = 0;
        for (i = 0; i < count; i++) {
            drawn[at++] = list[i].a;
            drawn[at++] = list[i].b;
            drawn[at++] = list[i].c;
        }
        drawn_count = at;
        free(list);
    }
}

// A D3DMATERIAL and its interface.
class Material {
public:
    char pad00[0x48];
    unsigned long texture;       // +0x48
    char pad4c[8];
    IDirect3DMaterial_ *material; // +0x54
    int changed;                 // +0x58
    int live;                    // +0x5c
    int texture_index;           // +0x60

    // FUNCTION: SPEL 0x41b230
    long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    // FUNCTION: SPEL 0x41e710
    void set_texture(const unsigned long &t)
    {
        texture = t;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_texture_index(int index)
    {
        texture_index = index;
        set_texture(d3d_texture_list.get_data(index, "c:\\visual~1\\dplib\\material.inl", 192).handle);
    }
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<Material *> material_ptr;
// The material in use.
// GLOBAL: SPEL 0x49b008
extern int current_material;
// When set, a mesh does not stay placed on its texture's page. The name is ours.
// GLOBAL: SPEL 0x4eab88
extern int keep_unplaced;

// FUNCTION: SPEL 0x4538c0
void draw_mesh_at(int mesh, int texture, const Matrix &m)
{
    d3_device.set_world(m);
    if (!d3d_texture_list.get_data(texture, "MESH.CPP", 178).in_page) {
        material_ptr.get_data(current_material, "MESH.CPP", 179)->set_texture_index(texture);
        d3_device.set_texture(texture);
    } else if (d3d_meshes.get_data(mesh, "MESH.CPP", 182).texture != texture) {
        d3d_meshes.get_data(mesh, "MESH.CPP", 183).place_on_texture(texture);
        d3d_meshes.get_data(mesh, "MESH.CPP", 184).texture = texture;
    }
    if (clip_meshes)
        d3d_meshes.get_data(mesh, "MESH.CPP", 190).draw_clipped();
    else
        d3d_meshes.get_data(mesh, "MESH.CPP", 192).draw();
    if (keep_unplaced)
        if (d3d_texture_list.get_data(texture, "MESH.CPP", 196).in_page) {
            d3d_meshes.get_data(mesh, "MESH.CPP", 197).take_off_texture(texture);
            d3d_meshes.get_data(mesh, "MESH.CPP", 198).texture = -1;
        }
}

// FUNCTION: SPEL 0x453d10
void draw_mesh_with(int mesh, int texture)
{
    if (!d3d_texture_list.get_data(texture, "MESH.CPP", 207).in_page) {
        material_ptr.get_data(current_material, "MESH.CPP", 208)->set_texture_index(texture);
        d3_device.set_texture(texture);
    } else if (d3d_meshes.get_data(mesh, "MESH.CPP", 211).texture != texture) {
        d3d_meshes.get_data(mesh, "MESH.CPP", 212).place_on_texture(texture);
        d3d_meshes.get_data(mesh, "MESH.CPP", 213).texture = texture;
    }
    if (clip_meshes)
        d3d_meshes.get_data(mesh, "MESH.CPP", 219).draw_clipped();
    else
        d3d_meshes.get_data(mesh, "MESH.CPP", 221).draw();
    if (keep_unplaced)
        if (d3d_texture_list.get_data(texture, "MESH.CPP", 225).in_page) {
            d3d_meshes.get_data(mesh, "MESH.CPP", 226).take_off_texture(texture);
            d3d_meshes.get_data(mesh, "MESH.CPP", 227).texture = -1;
        }
}

// The size of a texture in its page.
// GLOBAL: SPEL 0x4eab9c
extern float texel_u;
// GLOBAL: SPEL 0x4eaba0
extern float texel_v;

// From a texture's own coordinates to those in the page it is in.
// FUNCTION: SPEL 0x455080
void c_mesh::place_on_texture(int texture)
{
    int i;
    if (type == 2) {
        for (i = 0; i < lvertex_count; i++) {
            float u = d3d_texture_list.get_data(texture, "MESH.CPP", 624).u;
            lvertices[i].u = fabs(lvertices[i].u) * texel_u + u;
            float v = d3d_texture_list.get_data(texture, "MESH.CPP", 625).v;
            lvertices[i].v = fabs(lvertices[i].v) * texel_v + v;
        }
    } else {
        for (i = 0; i < vertex_count; i++) {
            float u = d3d_texture_list.get_data(texture, "MESH.CPP", 629).u;
            vertices[i].u = fabs(vertices[i].u) * texel_u + u;
            float v = d3d_texture_list.get_data(texture, "MESH.CPP", 630).v;
            vertices[i].v = fabs(vertices[i].v) * texel_v + v;
        }
    }
}

// And back.
// FUNCTION: SPEL 0x4553b0
void c_mesh::take_off_texture(int texture)
{
    int i;
    if (type == 2) {
        for (i = 0; i < lvertex_count; i++) {
            float u = d3d_texture_list.get_data(texture, "MESH.CPP", 639).u;            lvertices[i].u -= u;
            float v = d3d_texture_list.get_data(texture, "MESH.CPP", 640).v;            lvertices[i].v -= v;
            lvertices[i].u = fabs(lvertices[i].u) / texel_u;
            lvertices[i].v = fabs(lvertices[i].v) / texel_v;
        }
    } else {
        for (i = 0; i < vertex_count; i++) {
            float u = d3d_texture_list.get_data(texture, "MESH.CPP", 646).u;            vertices[i].u -= u;
            float v = d3d_texture_list.get_data(texture, "MESH.CPP", 647).v;            vertices[i].v -= v;
            vertices[i].u = fabs(vertices[i].u) / texel_u;
            vertices[i].v = fabs(vertices[i].v) / texel_v;
        }
    }
}

// FUNCTION: SPEL 0x455700
void c_mesh::draw()
{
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
    long result;
    switch (type) {
    case 1:
        result = d3_device.device->DrawIndexedPrimitive(4, 1, vertices, vertex_count, indices, index_count, 8);
        if (result)
            fatal_error(" %s(%d) : D3DError DrawPrimitive (mesh:%s): %s\n", "MESH.CPP", 693, text_of((String &)name), d3d_error(result));
        break;
    case 2:
        result = d3_device.device->DrawIndexedPrimitive(4, 2, lvertices, lvertex_count, indices, index_count, 8);
        if (result)
            fatal_error(" %s(%d) : D3DError DrawPrimitive (mesh:%s): %s\n", "MESH.CPP", 705, text_of((String &)name), d3d_error(result));
        break;
    }
    if (changed)
        d3_device.set_fill_mode(old);
}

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

// A corner and a triangle in the file.
#pragma pack(push, 1)
struct FileVertex {
    Vertex v;
    char f20;
};
struct FileTriangle {
    unsigned short a, b, c;
    char f06[3];
};
#pragma pack(pop)

#include <stdio.h>
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *file);

// FUNCTION: SPEL 0x455b50
int c_mesh::load(const char *file)
{
    FileVertex v;
    FileTriangle t;
    int vertex_total, triangle_total;
    (String &)name = file;
    trace("**** LOADING MESH ****\n");
    trace("mesh      : [%s]\n", file);
    FILE *f = open_resource(file);
    if (!f)
        fatal_error("%s(%d) : Unable to load object, can't open file %s", "MESH.CPP", 791, file);
    fread(&vertex_total, 1, 4, f);
    fread(&triangle_total, 1, 4, f);
    create(vertex_total, triangle_total * 3);
    trace("vertices  : %d\n", vertex_total);
    trace("triangles : %d\n", triangle_total);
    trace("load vertex data {\n");
    int i;
    for (i = 0; i < vertex_total; i++) {
        fread(&v, 1, 33, f);
        set_file_vertex(i, v.v);
        if (ferror(f))
            fatal_error(" %s(%d) : error reading <%s>\n", "MESH.CPP", 814, file);
    }
    trace("}\n");
    trace("loading triangle data {\n");
    for (i = 0; i < triangle_total; i++) {
        fread(&t, 1, 9, f);
        indices[i * 3] = t.a;
        indices[i * 3 + 1] = t.b;
        indices[i * 3 + 2] = t.c;
        if (ferror(f))
            fatal_error(" %s(%d) : error reading <%s>\n", "MESH.CPP", 828, file);
    }
    trace("}\n");
    find_bounds();
    close_resource(f);
    return 0;
}

#define sign(d) ((d) > 0.0 ? 1.0 : (d) == 0.0 ? 0.0 : -1.0)
// The compiler puts the first five of on_screen's tests inline and calls these two for the other seven.
// Is the point in the right-angled triangle with the corners 1 and 2 and the right angle at (x1, y2)?
// FUNCTION: SPEL 0x456c80
inline int in_triangle_a(float px, float py, float x1, float x2, float y1, float y2)
{
    float a = (float)sign((px - x1) * (x2 - x1) + (py - y1) * (y2 - y1));
    float b = (float)sign((py - y2) * (y1 - y2));
    float c = (float)sign((px - x2) * (x1 - x2));
    if (a == b && a == c)
        return 1;
    return 0;
}

inline int in_triangle_b(float px, float py, float x1, float x2, float y1, float y2);
// FUNCTION: SPEL 0x456da0
inline int in_triangle_b(float px, float py, float x1, float x2, float y1, float y2)
{
    float a = (float)sign((px - x1) * (x2 - x1));
    float b = (float)sign((px - x2) * (x1 - x2) + (py - y2) * (y1 - y2));
    float c = (float)sign((py - y1) * (y2 - y1));
    if (a == b && a == c)
        return 1;
    return 0;
}

// Is any of the box on the screen? The box's corners are put on the screen and the rectangle around them is
// compared with the screen: a corner of the one in the other is enough.
// FUNCTION: SPEL 0x456310
int MeshPart::on_screen()
{
    float half_width = display_width / 2;
    float half_height = display_height / 2;
    Matrix world = d3_device.world;
    Matrix view = d3_device.view;
    Matrix m = view * world;
    Matrix projection = d3_device.projection;
    m = projection * m;
    Corner points[8];
    bool in_front = false;
    bool first = true;
    if (known != 1)
        fatal_error(" %s(%d) : bounding box was not initialised\n", "MESH.CPP", 1075);
    float min_x, max_x, min_y, max_y;
    for (int i = 0; i < 8; i++) {
        Vec4 v(corners[i].x, corners[i].y, corners[i].z, 1);
        v = v * m;
        float scale = half_width / v.w;
        points[i].x = v.x * scale + half_width;
        points[i].y = v.y * scale + half_height;
        points[i].z = v.z;
        f64 = v.w;
        if (first) {
            first = false;
            min_x = max_x = points[i].x;
            min_y = max_y = points[i].y;
        } else {
            if (min_x > points[i].x)
                min_x = points[i].x;
            if (max_x < points[i].x)
                max_x = points[i].x;
            if (min_y > points[i].y)
                min_y = points[i].y;
            if (max_y < points[i].y)
                max_y = points[i].y;
        }
        if (v.w > 1.0)
            in_front = true;
    }
    if (!in_front)
        return 0;
    if (in_triangle_a(0, 0, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_b(0, 0, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_a(0, display_height, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_b(0, display_height, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_a(display_width, 0, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_b(display_width, 0, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_a(display_width, display_height, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_b(display_width, display_height, min_x, max_x, min_y, max_y))
        return 1;
    if (in_triangle_a(min_x, min_y, 0, display_width, 0, display_height))
        return 1;
    if (in_triangle_a(min_x, max_y, 0, display_width, 0, display_height))
        return 1;
    if (in_triangle_b(max_x, max_y, 0, display_width, 0, display_height))
        return 1;
    return in_triangle_b(max_x, min_y, 0, display_width, 0, display_height) != 0;
}
