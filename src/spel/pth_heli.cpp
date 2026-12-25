// pth_heli.cpp: the helicopter that follows a path. The file is named by its __FILE__; the
// functions' names are ours.
#include "spel.h"
#include <math.h>
#include <stdlib.h>

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

// An object on a path; handlers get a pointer to it.
struct PathObject {
    int running;             // +0x00
    int steps;               // +0x04 the frames from start to end
    int step;                // +0x08
    float t;                 // +0x0c 0.5 at the start
    int object;              // +0x10 index into the vehicles, -1 for none
    int camera;              // +0x14 index into the cameras, -1 for none
    int path;                // +0x18
    int again;               // +0x1c 1: at the end it starts over
    int closed;              // +0x20 the path goes back to its first point
};
struct Path {
    int chunk;               // +0x000 the road chunk that starts it, 0 for none
    int end_chunk;           // +0x004 the one that ends it, 0 for none
    char pad008[0x334];
};
// GLOBAL: SPEL 0x4e0710
extern Path paths[20];
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;

// FUNCTION: SPEL 0x43f770
int add_object(D3DVECTOR pos, D3DVECTOR rotation, int anim, int a, int b, int c, int d, int e);
// FUNCTION: SPEL 0x434220
int start_path(const PathObject *p);
// FUNCTION: SPEL 0x433b10
D3DVECTOR path_point(int path, int steps, int step, float t, int closed);

// FUNCTION: SPEL 0x441630
void add_sub_object(int object, int anim, int frame, D3DVECTOR pos, D3DVECTOR angles);
// FUNCTION: SPEL 0x45e270
void set_matrix_row0(float *m, D3DVECTOR v);
// FUNCTION: SPEL 0x45e290
void set_matrix_row1(float *m, D3DVECTOR v);
// FUNCTION: SPEL 0x45e2b0
void set_matrix_row2(float *m, D3DVECTOR v);

// FUNCTION: SPEL 0x433170
int start_helicopter(int path)
{
    D3DVECTOR large(0, 0, 0);
    D3DVECTOR small(0.026f, 7.06f, -77.584f);
    if (tracks[etappe].city != 1)
        fatal_error("%s (%d) Helicopter paths only available in city tracks!", "C:\\work\\A2racII\\Game\\pth_heli.cpp", 52);
    int anim = get_anim_name_index("C_HELI_ANIM");
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, 0, 0, 0, 0);
    add_sub_object(object, get_anim_name_index("C_LBLADE_ANIM"), 0, large, D3DVECTOR(0, 0, 0));
    add_sub_object(object, get_anim_name_index("C_SBLADE_ANIM"), 0, small, D3DVECTOR(0, 0, 0));
    vehicles[object].sample = 46;
    PathObject p;
    p.running = 1;
    p.t = 0.5f;
    p.camera = -1;
    p.object = object;
    p.path = path;
    p.again = 1;
    p.closed = 0;
    start_path(&p);
    return 1;
}

// It flies a step along its path, 5 lower or higher, and its rotors turn. 1 when the player reaches
// the path's last chunk.
// FUNCTION: SPEL 0x4333b0
int move_helicopter(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos, next;
    sndfx_play_object_sample(object, 1);
    if (p->step < p->steps - 2) {
        pos = path_point(p->path, p->steps, p->step, p->t, p->closed);
        next = path_point(p->path, p->steps, p->step + 1, p->t, p->closed);
        next.y -= 5.0f;
    }
    vehicles[object].chunk = player_chunk;
    if (p->step < p->steps - 2) {
        int id = vehicles[object].d3d;
        D3DVECTOR d;
        d = next - pos;
        d = Normalize(d);
        D3DVECTOR right, up;
        right.x = d.z;
        right.y = 0.0f;
        right.z = -d.x;
        up.x = d.y * right.z;
        up.y = d.z * right.x - d.x * right.z;
        up.z = -d.y * right.x;
        set_matrix_row0(d3d_objects[id].matrix, right);
        set_matrix_row1(d3d_objects[id].matrix, up);
        set_matrix_row2(d3d_objects[id].matrix, d);
        d3d_objects[id].matrix[12] = pos.x;
        d3d_objects[id].matrix[13] = pos.y;
        d3d_objects[id].matrix[14] = pos.z;
        d3d_objects[vehicles[object].d3d].pos = pos;
        p->step++;
        d3d_objects[vehicles[object].sub_object(0)].yaw -= -512.0f;
        d3d_objects[vehicles[object].sub_object(1)].pitch -= -512.0f;
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}
