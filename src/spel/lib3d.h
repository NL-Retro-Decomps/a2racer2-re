// lib3d.h: the 3D library's meshes, frames and matrices, as the game's own code and the library use
// them. The names are ours but those that a string gives.
#ifndef LIB3D_H
#define LIB3D_H

#ifndef ARRAY_FILE
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#endif
#include "spel.h"

// GLOBAL: SPEL 0x4ea468
extern Matrix identity;

// FUNCTION: SPEL 0x45e450
Matrix multiply(const Matrix &a, const Matrix &b);
// FUNCTION: SPEL 0x45e060
Matrix table_rotate_x(int angle);
// FUNCTION: SPEL 0x45e0d0
Matrix table_rotate_y(int angle);
// FUNCTION: SPEL 0x45e140
Matrix table_rotate_z(int angle);
// FUNCTION: SPEL 0x45df40
Matrix rotate_x(float angle);
// FUNCTION: SPEL 0x45dfa0
Matrix rotate_y(float angle);

// GLOBAL: SPEL 0x49b014
extern float angle_units;        // 4096, a whole turn
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { angle &= angle_mask; return sin_table[angle]; }
inline float cosine(int angle) { angle &= angle_mask; return cos_table[angle]; }
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;

// D3DVERTEX
struct Vertex {
    float x, y, z;
    float nx, ny, nz;
    float u, v;
};
// D3DLVERTEX
struct LVertex {
    float x, y, z;
    unsigned long reserved;
    unsigned long colour;
    unsigned long specular;
    float u, v;
    LVertex() {}
};

#define MESH_INL "c:\\visual~1\\dplib\\mesh.inl"

// A mesh, 188 bytes. Its inline methods are in mesh.inl.
class c_mesh {
public:
    c_mesh();
    ~c_mesh();

    int type;                // +0x00 1 vertices, 2 lit vertices
    int allocated;           // +0x04 the type of the vertices it has, 0 for none
    char pad08[8];
    D3DVECTOR box[8];        // +0x10 the corners of its box
    float depth;             // +0x70 what the draw order is sorted by
    float radius;            // +0x74
    Vertex *vertices;        // +0x78
    int vertex_count;        // +0x7c
    LVertex *lvertices;      // +0x80
    int lvertex_count;       // +0x84
    char pad88[0x10];
    unsigned short *indices; // +0x98
    int index_count;         // +0x9c
    char padA0[0x1c];

    float get_radius() { return radius; }
    void set_type(int t)
    {
        if (!allocated)
            type = t;
        else
#line 17
            fatal_error(" %s(%d) : illegal change of mesh type\n", MESH_INL, __LINE__);
    }
    Vertex &get_vertex(int i)
    {
        if (type != 1)
#line 75
            fatal_error(" %s(%d) : mesh is not of requested VERTEX type\n", MESH_INL, __LINE__);
        if (allocated != 1)
#line 78
            fatal_error(" %s(%d) : vertices were not (yet) allocated\n", MESH_INL, __LINE__);
        if (i < 0 || i >= vertex_count)
#line 81
            fatal_error(" %s(%d) : index %d is out of VERTEX bounds [0..%d]\n", MESH_INL, __LINE__, i, vertex_count);
        return vertices[i];
    }
    void set_vertex(int i, const Vertex &v)
    {
        switch (type) {
        case 2:
            if (i < 0 || i >= lvertex_count)
#line 95
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, __LINE__, i, lvertex_count);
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
#line 107
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, __LINE__, i, lvertex_count);
            vertices[i] = v;
            break;
        }
    }
    void set_lvertex(int i, const LVertex &v)
    {
        switch (type) {
        case 2:
            if (i < 0 || i >= lvertex_count)
#line 124
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, __LINE__, i, lvertex_count);
            lvertices[i] = v;
            break;
        case 1:
            if (i < 0 || i >= vertex_count)
#line 130
                fatal_error(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_INL, __LINE__, i, lvertex_count);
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
    LVertex &get_lvertex(int i)
    {
        if (type != 2)
#line 185
            fatal_error(" %s(%d) : mesh is not of requested LVERTEX type\n", MESH_INL, __LINE__);
        if (allocated != 2)
#line 188
            fatal_error(" %s(%d) : vertices were not (yet) allocated\n", MESH_INL, __LINE__);
        if (i < 0 || i >= lvertex_count)
#line 191
            fatal_error(" %s(%d) : index %d is out of LVERTEX bounds [0..%d]\n", MESH_INL, __LINE__, i, vertex_count);
        return lvertices[i];
    }
};
// GLOBAL: SPEL 0x4ea898
extern T_ARRAY<c_mesh> d3d_meshes;

// An animation: its frames' numbers.
#pragma pack(push, 1)
struct anim3d_t {
    int count;               // +0x00
    int *frames;             // +0x04
    char f08;                // +0x08
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4ea4f8
extern T_ARRAY<anim3d_t> anims3d_ptr;
struct frame3d_t {
    int mesh;                // +0x00
    int material;            // +0x04 or the texture (anmsets.cpp)
    int lm_mesh;             // +0x08 index into lm_meshes
    int lt_texture;          // +0x0c index into lt_textures
};
// GLOBAL: SPEL 0x4ea420
extern T_ARRAY<frame3d_t> frame3d_ptr;

#endif
