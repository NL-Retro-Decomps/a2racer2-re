// rd_part.cpp: a stretch of road that is drawn at once: its chunks and four groups of triangles. The
// file's name is not known; "m_chunks" is the game's name, the others are ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <math.h>
#include <array.hpp>

struct LVertex {
    float x, y, z;
    int reserved;
    unsigned color, specular;
    float tu, tv;            // +0x18
};
struct TextureInfo {
    char pad00[0x34];
    float u, v;              // +0x34
    char pad3c[12];
};
struct TextureArray {
    TextureInfo *data;
};
// GLOBAL: SPEL 0x4eaa28
extern TextureArray d3d_texture_list;
// GLOBAL: SPEL 0x4eab9c
extern float texel_u;
// GLOBAL: SPEL 0x4eaba0
extern float texel_v;

struct TriangleGroup {
    LVertex *vertices;       // +0x00
    unsigned short *indices; // +0x04
    int vertex_count;        // +0x08
    int index_count;         // +0x0c

    void add(unsigned short a, unsigned short b, unsigned short c)
    {
        indices[index_count++] = a;
        indices[index_count++] = b;
        indices[index_count++] = c;
    }
};
#pragma pack(push, 1)
class RoadStretch {
public:
    RoadStretch();
    ~RoadStretch();
    void add_triangle_a(unsigned short a, unsigned short b, unsigned short c);
    void add_triangle_b(unsigned short a, unsigned short b, unsigned short c);
    void add_triangle_c(unsigned short a, unsigned short b, unsigned short c);
    void add_triangle_d(unsigned short a, unsigned short b, unsigned short c);
    void add_vertex_a(LVertex *v);
    void add_vertex_b(LVertex *v);
    void add_vertex_c(LVertex *v);
    void add_vertex_d(LVertex *v);

    int f00;                 // +0x00
    T_ARRAY<int> m_chunks;   // +0x04
    int texture_b;           // +0x4a
    int texture_c;           // +0x4e
    int texture_a;           // +0x52
    int texture_d;           // +0x56
    TriangleGroup a;         // +0x5a
    TriangleGroup b;         // +0x6a
    TriangleGroup c;         // +0x7a
    TriangleGroup d;         // +0x8a
    int whole_textures;      // +0x9a
};
#pragma pack(pop)

// FUNCTION: SPEL 0x444550
RoadStretch::RoadStretch() : m_chunks("m_chunks", "int")
{
    texture_b = -1;
    texture_c = -1;
    texture_a = -1;
    texture_d = -1;
    f00 = 0;
    whole_textures = 0;
}

// FUNCTION: SPEL 0x444600
RoadStretch::~RoadStretch()
{
}

// FUNCTION: SPEL 0x4447a0
void RoadStretch::add_triangle_b(unsigned short i, unsigned short j, unsigned short k)
{
    b.add(i, j, k);
}

// FUNCTION: SPEL 0x444800
void RoadStretch::add_triangle_c(unsigned short i, unsigned short j, unsigned short k)
{
    c.add(i, j, k);
}

// FUNCTION: SPEL 0x444870
void RoadStretch::add_triangle_a(unsigned short i, unsigned short j, unsigned short k)
{
    a.add(i, j, k);
}

// FUNCTION: SPEL 0x4448d0
void RoadStretch::add_triangle_d(unsigned short i, unsigned short j, unsigned short k)
{
    d.add(i, j, k);
}

// FUNCTION: SPEL 0x444940
void RoadStretch::add_vertex_c(LVertex *v)
{
    if (!whole_textures) {
        v->tu = (float)fabs(v->tu) * texel_u + d3d_texture_list.data[texture_c].u;
        v->tv = (float)fabs(v->tv) * texel_v + d3d_texture_list.data[texture_c].v;
    }
    c.vertices[c.vertex_count++] = *v;
}

// FUNCTION: SPEL 0x4449c0
void RoadStretch::add_vertex_b(LVertex *v)
{
    if (!whole_textures) {
        v->tu = (float)fabs(v->tu) * texel_u + d3d_texture_list.data[texture_b].u;
        v->tv = (float)fabs(v->tv) * texel_v + d3d_texture_list.data[texture_b].v;
    }
    b.vertices[b.vertex_count++] = *v;
}

// FUNCTION: SPEL 0x444a30
void RoadStretch::add_vertex_a(LVertex *v)
{
    if (!whole_textures) {
        v->tu = (float)fabs(v->tu) * texel_u + d3d_texture_list.data[texture_a].u;
        v->tv = (float)fabs(v->tv) * texel_v + d3d_texture_list.data[texture_a].v;
    }
    a.vertices[a.vertex_count++] = *v;
}

// FUNCTION: SPEL 0x444aa0
void RoadStretch::add_vertex_d(LVertex *v)
{
    if (!whole_textures) {
        v->tu = (float)fabs(v->tu) * texel_u + d3d_texture_list.data[texture_d].u;
        v->tv = (float)fabs(v->tv) * texel_v + d3d_texture_list.data[texture_d].v;
    }
    d.vertices[d.vertex_count++] = *v;
}
