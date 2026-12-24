// rceng.h: the road engine's data (rceng.cpp). The names are ours, but m_chunks.
#ifndef RCENG_H
#define RCENG_H

#include <stdlib.h>
#include <string.h>
#include "spel.h"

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

    int f00;                 // +0x00
    T_ARRAY<int> m_chunks;   // +0x04 the chunk numbers in driving order; its count is chunk_count
    int f4a;                 // +0x4a "settings textures"
    int f4e;                 // +0x4e
    int f52;                 // +0x52
    int f56;                 // +0x56
    char pad5a[0x40];
    int f9a;                 // +0x9a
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
// FUNCTION: SPEL 0x44bc20
void fn_44bc20(int n);
void clear_physics_list();
int rceng_get_waypoint_index(int chunk, int lane, int side);

#endif
