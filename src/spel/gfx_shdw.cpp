// gfx_shdw.cpp: the shadow under a car. The file is named by its __FILE__; the function's name is ours.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

typedef T_ARRAY<int> ChunkList;
// GLOBAL: SPEL 0x4e5d2c
extern ChunkList chunk_list;
// GLOBAL: SPEL 0x4d9b18
extern int f_4d9b18;

inline int chunk_of(int object)
{
    return chunk_list[vehicles[object].chunk];
}
inline float height_at(int chunk, float x, float z)
{
    return chunks[chunk].height(x, z);
}
inline int mesh_index(int d3d)
{
    return frame3d_ptr[anims3d_ptr[d3d_objects[d3d].anim].frames[d3d_objects[d3d].f08]].mesh;
}

// A square of the size of the car's mesh, flat on the road, with the car's direction.
// Not matching yet.
// FUNCTION: SPEL 0x41d460
void draw_shadow(int object)
{
    int shadow = vehicles[object].shadow;
    int mesh = mesh_index(shadow);
    int car = mesh_index(vehicles[object].d3d);
    if (d3d_meshes[mesh].lvertex_count != 4)
        fatal_error("%s[%d] : Object (%d) has a shadow mesh (%d) that's not square\n", "C:\\work\\A2racII\\Game\\gfx_shdw.cpp", 121, object, mesh);
    D3DVECTOR corners[4];
    corners[0] = d3d_meshes[car].box[5];
    corners[1] = d3d_meshes[car].box[4];
    corners[2] = d3d_meshes[car].box[0];
    corners[3] = d3d_meshes[car].box[1];
    d3d_meshes[mesh].lvertices[0].x = corners[0].x;
    d3d_meshes[mesh].lvertices[0].z = corners[0].z;
    d3d_meshes[mesh].lvertices[1].x = corners[1].x;
    d3d_meshes[mesh].lvertices[1].z = corners[1].z;
    d3d_meshes[mesh].lvertices[2].x = corners[2].x;
    d3d_meshes[mesh].lvertices[2].z = corners[2].z;
    d3d_meshes[mesh].lvertices[3].x = corners[3].x;
    d3d_meshes[mesh].lvertices[3].z = corners[3].z;
    d3d_objects[shadow].pos = d3d_objects[vehicles[object].d3d].pos;
    d3d_objects[shadow].pos.y = height_at(chunk_of(object), d3d_objects[vehicles[object].d3d].pos.x, d3d_objects[vehicles[object].d3d].pos.z) - -0.5f;
    d3d_objects[shadow].pos.x -= -2.0f;
    d3d_objects[shadow].pos.z -= -2.0f;
    d3d_objects[shadow].pitch = 0.0f;
    d3d_objects[shadow].yaw = d3d_objects[vehicles[object].d3d].yaw;
    d3d_objects[shadow].roll = 0.0f;
    *(Matrix *)d3d_objects[shadow].matrix = *(Matrix *)d3d_objects[vehicles[object].d3d].matrix;
    d3d_objects[shadow].matrix[12] -= -2.0f;
    d3d_objects[shadow].matrix[13] = height_at(chunk_of(object), d3d_objects[vehicles[object].d3d].pos.x, d3d_objects[vehicles[object].d3d].pos.z) - -0.5f;
    d3d_objects[shadow].matrix[14] -= -2.0f;
    if (f_4d9b18) {
        d3_device.device->SetRenderState(27, 1);
        d3_device.device->SetRenderState(19, 5);
        d3_device.device->SetRenderState(20, 6);
        d3d_objects[shadow].draw();
        d3_device.device->SetRenderState(27, 0);
    } else
        d3d_objects[shadow].draw();
}
