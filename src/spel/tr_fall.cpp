// tr_fall.cpp: an object that was hit flies away. The file's name is not known; this one and the
// function's name are ours.
#include "spel.h"

typedef T_ARRAY<int> ChunkList;
// GLOBAL: SPEL 0x4e5d2c
extern ChunkList chunk_list;
// FUNCTION: SPEL 0x442020
void rceng_update_object_chunk(int object);
// The 3D library's lists, as far as they are used here.
struct MeshT {
    char pad00[0x74];
    float radius;            // +0x74
    char pad78[0x44];
};
#pragma pack(push, 1)
struct AnimT {
    int count;
    int *frames;             // +0x04
    char f08;
};
#pragma pack(pop)
struct FrameT {
    int mesh;                // +0x00
    int f04, f08, f0c;
};
// GLOBAL: SPEL 0x4ea898
extern T_ARRAY<MeshT> d3d_meshes;
// GLOBAL: SPEL 0x4ea4f8
extern T_ARRAY<AnimT> anims3d_ptr;
// GLOBAL: SPEL 0x4ea420
extern T_ARRAY<FrameT> frame3d_ptr;

inline int chunk_of(int object) { return chunk_list[vehicles[object].chunk]; }
inline float road_height(int chunk, float x, float z) { return chunks[chunk].height(x, z); }
inline float fall(int object) { return *(float *)vehicles[object].pad30; }
inline MeshT &mesh_of(int d3d)
{
    return d3d_meshes[frame3d_ptr[anims3d_ptr[d3d_objects[d3d].anim].frames[d3d_objects[d3d].f08]].mesh];
}

inline void add_vector(D3DVECTOR &a, const D3DVECTOR &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

// Moves an object that was hit through the air; it bounces and stays down when it is slow. 1 when it
// touched the road.
// FUNCTION: SPEL 0x429020
int tumble_object(int object, int angle, float height)
{
    int down = 0;
    vehicles[object].lateral *= 0.98f;
    vehicles[object].speed *= 0.98f;
    vehicles[object].f70 -= fall(object);
    add_vector(d3d_objects[vehicles[object].d3d].pos, *(D3DVECTOR *)&vehicles[object].lateral);
    rceng_update_object_chunk(object);
    float road = road_height(chunk_of(object), d3d_objects[vehicles[object].d3d].pos.x, d3d_objects[vehicles[object].d3d].pos.z);
    const float &radius = mesh_of(vehicles[object].d3d).radius;
    float above = d3d_objects[vehicles[object].d3d].pos.y - road;
    if (above * above < radius * radius) {
        vehicles[object].f70 *= -0.6f;
        d3d_objects[vehicles[object].d3d].pos.y = road - -1.0;
        if (vehicles[object].f70 < 2.0) {
            d3d_objects[vehicles[object].d3d].pos.y = road + height;
            vehicles[object].f10 = 2;
            d3d_objects[vehicles[object].d3d].pitch = (float)angle;
            d3d_objects[vehicles[object].d3d].roll = 0.0f;
        }
        *(float *)vehicles[object].pad30 *= 0.5f;
        down = 1;
    }
    d3d_objects[vehicles[object].d3d].pitch -= -64.0f;
    d3d_objects[vehicles[object].d3d].yaw -= -32.0f;
    d3d_objects[vehicles[object].d3d].roll -= -48.0f;
    d3d_objects[vehicles[object].d3d].update_lod();
    return down;
}
