// inl3d.cpp: the inline methods of the 3D library's meshes, materials and device (mesh.inl,
// material.inl, d3dev.inl, d3dev.h) that it also holds out of line, with the checks the library is
// built with. The file's name and the methods' are ours; here they are defined out of the class only
// to make the compiler write them.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#include "com.h"

#pragma auto_inline(off)

#define MESH_INL "c:\\visual~1\\dplib\\mesh.inl"
#define MATERIAL_INL "c:\\visual~1\\dplib\\material.inl"
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
#define D3DEV_H_ "c:\\visual~1\\dplib\\d3dev.h"

struct Matrix_ {
    float m[16];
};
struct LibVertex {
    float x, y, z;
    float nx, ny, nz;
    float u, v;
};
struct LibLVertex {
    float x, y, z;
    unsigned long reserved;
    unsigned long colour;
    unsigned long specular;
    float u, v;
};

class LibMesh {
public:
    int type;                // +0x00 1 vertices, 2 lit vertices
    int allocated;           // +0x04
    char pad08[0x70];
    LibVertex *vertices;     // +0x78
    int vertex_count;        // +0x7c
    LibLVertex *lvertices;   // +0x80
    int lvertex_count;       // +0x84
    char pad88[0x10];
    unsigned short *indices; // +0x98
    int index_count;         // +0x9c

    void check(const char *file, int line);
    void set_index(int i, unsigned short index);
    LibVertex get_vertex(int i);
    LibLVertex get_lvertex(int i);
    void set_vertex(int i, LibVertex v);
    void set_lvertex(int i, LibLVertex v);
};

// FUNCTION: SPEL 0x463a50
void LibMesh::check(const char *file, int line)
{
    if (!allocated)
        fatal_error(" %s(%d) : mesh has not been initialised\n", file, line);
}

#define MESH_CHECK(line) if (!allocated) fatal_error(" %s(%d) : mesh has not been initialised\n", MESH_INL, line)

// FUNCTION: SPEL 0x463a80
void LibMesh::set_vertex(int i, LibVertex v)
{
    MESH_CHECK(89);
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

// FUNCTION: SPEL 0x463bc0
void LibMesh::set_index(int i, unsigned short index)
{
    MESH_CHECK(60);
    if (i < 0 || i >= index_count)
        fatal_error(" %s(%d) : getting index [ %d ] is out of INDEX bounds [0..%d]\n", MESH_INL, 64, i, vertex_count);
    indices[i] = index;
}

// FUNCTION: SPEL 0x463c20
LibVertex LibMesh::get_vertex(int i)
{
    if (type != 1)
        fatal_error(" %s(%d) : mesh is not of requested VERTEX type\n", MESH_INL, 75);
    if (allocated != 1)
        fatal_error(" %s(%d) : vertices were not (yet) allocated\n", MESH_INL, 78);
    if (i < 0 || i >= vertex_count)
        fatal_error(" %s(%d) : index %d is out of VERTEX bounds [0..%d]\n", MESH_INL, 81, i, vertex_count);
    return vertices[i];
}

// FUNCTION: SPEL 0x463ca0
void LibMesh::set_lvertex(int i, LibLVertex v)
{
    MESH_CHECK(118);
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

// FUNCTION: SPEL 0x463db0
LibLVertex LibMesh::get_lvertex(int i)
{
    if (type != 2)
        fatal_error(" %s(%d) : mesh is not of requested LVERTEX type\n", MESH_INL, 185);
    if (allocated != 2)
        fatal_error(" %s(%d) : vertices were not (yet) allocated\n", MESH_INL, 188);
    if (i < 0 || i >= lvertex_count)
        fatal_error(" %s(%d) : index %d is out of LVERTEX bounds [0..%d]\n", MESH_INL, 191, i, vertex_count);
    return lvertices[i];
}

struct TextureInfo {
    unsigned long handle;    // +0x00
    char pad04[0x44];
};
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureInfo> d3d_texture_list;

class LibMaterial;
struct IMaterial_ : IUnknown_ {
    virtual long __stdcall SetMaterial(LibMaterial *m) = 0;   // +0x0c
};
class LibMaterial {
public:
    int size;                // +0x00
    char pad04[0x44];
    unsigned long texture;   // +0x48
    char pad4c[8];
    IMaterial_ *material;    // +0x54
    int changed;             // +0x58
    int live;                // +0x5c
    int texture_index;       // +0x60

    inline long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    inline void set_texture(const unsigned long &t)
    {
        texture = t;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_texture_index(int index);
};

// FUNCTION: SPEL 0x463e90
void LibMaterial::set_texture_index(int index)
{
    texture_index = index;
    set_texture(d3d_texture_list.get_data(index, MATERIAL_INL, 192).handle);
}

struct IDevice_ : IUnknown_ {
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
    virtual long __stdcall SetTransform(int state, const Matrix_ *m) = 0;        // +0x68
};
class LibDevice {
public:
    char pad00[0x21c];
    Matrix_ world;           // +0x21c
    IDevice_ *device;        // +0x25c
    char pad260[0x14];
    int ready;               // +0x274
    char pad278[0x1c];
    int texture;             // +0x294

    void set_world(const Matrix_ &m);
    void set_texture(int index);
};
// GLOBAL: SPEL 0x4ea5a0
extern LibDevice d3_device;

#define DEVICE_CHECK() if (ready != 1) fatal_error(" %s(%d) : device was not initialised\n", D3DEV_H_, 175)

// FUNCTION: SPEL 0x463f60
void LibDevice::set_world(const Matrix_ &m)
{
    DEVICE_CHECK();
    world = m;
    IDevice_ *d = d3_device.device;
    long result = d->SetTransform(1, &m);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 35, d3d_error(result));
}

// FUNCTION: SPEL 0x463fd0
void LibDevice::set_texture(int index)
{
    DEVICE_CHECK();
    if (texture != index) {
        texture = index;
        long result = device->SetRenderState(1, d3d_texture_list.get_data(index, D3DEV_INL, 289).handle);
        if (result)
            fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_INL, 290, d3d_error(result));
    }
}
