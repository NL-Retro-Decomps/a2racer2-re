// pth_cops.cpp: the paths of the cameras and of the police cars with their sirens on. The file's name
// is not known; this one and the functions' names are ours.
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
int add_object(D3DVECTOR pos, D3DVECTOR rotation, int anim, int a, int (*tick)(int object), int c, int d, int e);
// FUNCTION: SPEL 0x434220
int start_path(const PathObject *p);
// FUNCTION: SPEL 0x433b10
D3DVECTOR path_point(int path, int steps, int step, float t, int closed);

class c_camera {
public:
    // FUNCTION: SPEL 0x4474f0
    void set_position(D3DVECTOR p);
    // FUNCTION: SPEL 0x4477f0
    void lock_target(int object, D3DVECTOR offset);
    char pad00[0x160];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<c_camera> cameras;
class RoadEngine {
public:
    // FUNCTION: SPEL 0x445a10
    int find_chunk(int hint, D3DVECTOR pos);
};
// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;

// FUNCTION: SPEL 0x4293a0
int slow_object(int object);
// FUNCTION: SPEL 0x43f8a0
void init_physics(int object, D3DVECTOR velocity, float yaw_rate, float mass, float e, float width, float length);
// FUNCTION: SPEL 0x4426c0
void add_to_physics_list(int object);
// FUNCTION: SPEL 0x451000
void vec_length(float *to, const D3DVECTOR *v);
// FUNCTION: SPEL 0x448e30
D3DVECTOR rotate_around_y(D3DVECTOR v, int angle);

// Moves a camera a step along its path; it looks at the path's object, or else along the path.
// FUNCTION: SPEL 0x432a80
int move_camera_path(PathObject *p)
{
    int camera = p->camera;
    D3DVECTOR pos, target;
    pos = path_point(p->path, p->steps, p->step % p->steps, p->t, p->closed);
    if (p->object == -1)
        target = path_point(p->path, p->steps, (p->step + 1) % p->steps, p->t, p->closed);
    p->step++;
    if (!p->again && p->step >= p->steps - 2) {
        p->running = 0;
        return 1;
    }
    cameras[camera].set_position(pos);
    if (p->object == -1)
        cameras[camera].lock_target(p->object, target);
    else
        cameras[camera].lock_target(p->object, D3DVECTOR(0, 0, 0));
    return 0;
}

// FUNCTION: SPEL 0x432bd0
int start_police_path(int path)
{
    PathObject p;
    int anim = get_anim_name_index("MPOLIZEI_ANIM");
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, slow_object, 0, 0, 0);
    init_physics(object, D3DVECTOR(0, 0, 0), 0.0f, 1300.0f, 0.2f, 4.0f, 1.0f);
    add_to_physics_list(object);
    vehicles[object].f38 = 1;
    siren(object, 1);
    p.running = 1;
    p.t = 0.5f;
    p.camera = -1;
    p.object = object;
    p.path = path;
    p.again = 1;
    p.closed = 0;
    start_path(&p);
    d3d_objects[vehicles[object].d3d].pos = path_point(p.path, p.steps, p.step, p.t, p.closed);
    return 1;
}

// Drives a police car to the next point of its path; 1 when the player reaches the path's last chunk.
// FUNCTION: SPEL 0x432db0
int move_police_path(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos = d3d_objects[vehicles[object].d3d].pos;
    D3DVECTOR next;
    if (p->step < p->steps - 2)
        next = path_point(p->path, p->steps, p->step, p->t, p->closed);
    police_light_update();
    sndfx_play_object_sample(object, 1);
    float dx = next.x - pos.x;
    float dz = next.z - pos.z;
    if ((float)sqrt(dx * dx + dz * dz) <= 3.0f) {
        p->step++;
        next = path_point(p->path, p->steps, p->step, p->t, p->closed);
    }
    if (p->step >= p->steps - 2) {
        if (p->again) {
            p->step = 0;
            d3d_objects[vehicles[object].d3d].pos = path_point(p->path, p->steps, 0, p->t, p->closed);
        }
    } else {
        D3DVECTOR d = next - pos;
        D3DVECTOR direction = d;
        float yaw = (float)((atan2(d.z, d.x) - pi * 0.5f) * angle_units / two_pi);
        float turn = yaw;
        if (fabs(turn) > 2048.0)
            turn = d3d_objects[vehicles[object].d3d].yaw - yaw;
        vehicles[object].yaw_rate = turn * ((pi + pi) / angle_units);
        vehicles[object].chunk = road_engine.find_chunk(player_chunk, pos);
        float length;
        vec_length(&length, &direction);
        if (length != 0.0f) {
            direction.x /= length;
            direction.y /= length;
            direction.z /= length;
        }
        if (length > 10.0f)
            length = 10.0f;
        if (length < -10.0f)
            length = -10.0f;
        D3DVECTOR v;
        v = rotate_around_y(direction, (int)-d3d_objects[vehicles[object].d3d].yaw);
        *(D3DVECTOR *)&vehicles[object].lateral = v * length;
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}
