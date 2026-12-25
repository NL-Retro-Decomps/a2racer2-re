// rceng.h: the road engine's data (rceng.cpp). The names are ours, but m_chunks.
#ifndef RCENG_H
#define RCENG_H

#include <stdlib.h>
#include <string.h>
#include "lib3d.h"

#include <stdio.h>

// D3DLVERTEX triangles of one texture.
struct TriangleGroup {
    LVertex *vertices;       // +0x00
    short *indices;          // +0x04
    int vertex_count;        // +0x08
    int index_count;         // +0x0c

    void add(int i, int j, int k)
    {
        indices[index_count++] = i;
        indices[index_count++] = j;
        indices[index_count++] = k;
    }
};

#pragma pack(push, 1)
class RoadEngine {
public:
    // FUNCTION: SPEL 0x444550
    RoadEngine();
    // FUNCTION: SPEL 0x444600
    ~RoadEngine();
    // FUNCTION: SPEL 0x444bf0
    void load(const char *name);
    // The chunk a position is in; the search starts from the hint.
    // FUNCTION: SPEL 0x445a10
    int find_chunk(int hint, D3DVECTOR pos);

    // FUNCTION: SPEL 0x444650
    void alloc(int n_b, int n_c, int n_a, int n_d);
    // FUNCTION: SPEL 0x444790
    int count_b();
    // FUNCTION: SPEL 0x4447a0
    void add_triangle_b(int i, int j, int k);
    // FUNCTION: SPEL 0x4447f0
    int count_c();
    // FUNCTION: SPEL 0x444800
    void add_triangle_c(int i, int j, int k);
    // FUNCTION: SPEL 0x444860
    int count_a();
    // FUNCTION: SPEL 0x444870
    void add_triangle_a(int i, int j, int k);
    // FUNCTION: SPEL 0x4448c0
    int count_d();
    // FUNCTION: SPEL 0x4448d0
    void add_triangle_d(int i, int j, int k);
    // FUNCTION: SPEL 0x444940
    int add_vertex_c(LVertex *v);
    // FUNCTION: SPEL 0x4449c0
    int add_vertex_b(LVertex *v);
    // FUNCTION: SPEL 0x444a30
    int add_vertex_a(LVertex *v);
    // FUNCTION: SPEL 0x444aa0
    int add_vertex_d(LVertex *v);
    // FUNCTION: SPEL 0x444b20
    void free();
    // FUNCTION: SPEL 0x444cd0
    void load_waypoints(const char *name);
    // FUNCTION: SPEL 0x444ce0
    void load_rails(const char *name);
    // FUNCTION: SPEL 0x444cf0
    void load_road(const char *draw_name, const char *data_name);
    // FUNCTION: SPEL 0x4451d0
    void load_objects(const char *name);
    // FUNCTION: SPEL 0x4454f0
    void draw(int chunk, int n);
    // FUNCTION: SPEL 0x445550
    void draw_chunks(int from, int to);
    // FUNCTION: SPEL 0x445ea0
    void clear_light(int from, int to);
    // FUNCTION: SPEL 0x445fb0
    void add_light(D3DVECTOR pos, float strength, float ambient, float r, float g, float b);

    int f00;                 // +0x00
    T_ARRAY<int> m_chunks;   // +0x04 the chunk numbers in driving order; its count is chunk_count
    int texture_b;           // +0x4a "settings textures", one per group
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

// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;

struct StaticHandler {
    void *object;
    void *collision;
};

typedef void (*trigger_handler)(int object);

struct PhysicsEntry {
    int used;
    int object;
};

// GLOBAL: SPEL 0x4e4988
extern PhysicsEntry physics_list[500];
// GLOBAL: SPEL 0x4e5928
extern trigger_handler trigger_handlers[256];
// Called for each active vehicle (0x440d6b).
// GLOBAL: SPEL 0x4e5dc8
extern trigger_handler vehicle_hook;
// By the .omp type.
// GLOBAL: SPEL 0x4e5dd0
extern StaticHandler static_handlers[256];
// GLOBAL: SPEL 0x4e65d0
extern int g_4e65d0;
// GLOBAL: SPEL 0x4e65d4
extern int rceng_ready;
// GLOBAL: SPEL 0x4e65d8
extern int g_4e65d8;

// FUNCTION: SPEL 0x43f6e0
void fn_43f6e0(int v);
// FUNCTION: SPEL 0x43f6f0
void fn_43f6f0();
// FUNCTION: SPEL 0x443da0
int closest_waypoint(int object, int side);
// FUNCTION: SPEL 0x442940
void init_chunks(int n);
// FUNCTION: SPEL 0x4429e0
int load_chunk(FILE *draw, FILE *data);
// FUNCTION: SPEL 0x443ab0
void init_waypoints(int n);
// FUNCTION: SPEL 0x4426c0
void add_to_physics_list(int object);
// FUNCTION: SPEL 0x441f60
void *rceng_get_static_object_handler(int index);
// FUNCTION: SPEL 0x441f90
void *rceng_get_static_collision_handler(int index);
// FUNCTION: SPEL 0x44bc20
void init_planes(int n);
// The road engine that is loading.
// GLOBAL: SPEL 0x4e6670
extern RoadEngine *current_road;

// A square of road: four vertices and two triangles.
class c_plane {
public:
    LVertex v[4];            // +0x00
    short index[2][3];          // +0x80
    c_plane();
    ~c_plane();
    void read(FILE *file);
    void load(FILE *file);
};
// GLOBAL: SPEL 0x4ea2f8
extern T_ARRAY<c_plane> g_planes;
// FUNCTION: SPEL 0x44bcb0
int new_plane(FILE *file);
// FUNCTION: SPEL 0x44bc30
void exit_planes();
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *file);
// FUNCTION: SPEL 0x41c410
void progress_step();
void clear_physics_list();
int rceng_get_waypoint_index(int chunk, int lane, int side);

#endif
