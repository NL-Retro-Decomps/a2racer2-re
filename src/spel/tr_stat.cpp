// tr_stat.cpp: the handlers for the static objects along the road and their timers. The file's
// name is not known; this one and the functions' names are ours.
#include "spel.h"

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

struct StaticHandler {
    int index;
    void *object;
    void *collision;
};
// GLOBAL: SPEL 0x48c2a8
extern StaticHandler static_table[11];
// GLOBAL: SPEL 0x4dc998
extern int finish_valid;

// FUNCTION: SPEL 0x441f20
void rceng_set_static_handler(int index, void *object, void *collision);
// FUNCTION: SPEL 0x446930
int objects_touch(int object, int other);
// FUNCTION: SPEL 0x421260
void start_timer(int timer);
// FUNCTION: SPEL 0x421770
void set_timer(int timer, int ms, int a);
// FUNCTION: SPEL 0x4295a0
void start_stop_sign_timer();
// FUNCTION: SPEL 0x429690
void start_timer_5();
// FUNCTION: SPEL 0x4297b0
void start_timer_7();

// FUNCTION: SPEL 0x429310
void init_static_handlers()
{
    for (int i = 0; i < 11; i++)
        rceng_set_static_handler(static_table[i].index, static_table[i].object, static_table[i].collision);
    start_timer_5();
    start_timer_7();
    start_stop_sign_timer();
}

// FUNCTION: SPEL 0x429350
int hits_player(int object, int *other)
{
    if (objects_touch(object, player_object)) {
        *other = player_object;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x429380
int play_static_sound(int object)
{
    sndfx_play_object_sample(object, 1);
    return 1;
}

// FUNCTION: SPEL 0x4295a0
void start_stop_sign_timer()
{
    set_timer(1, 5000, 1);
    start_timer(1);
    ignore_stop = 0;
}

// FUNCTION: SPEL 0x429690
void start_timer_5()
{
    set_timer(5, 500, 1);
    start_timer(5);
}

// FUNCTION: SPEL 0x4297b0
void start_timer_7()
{
    set_timer(7, 500, 1);
    start_timer(7);
}

// FUNCTION: SPEL 0x429a10
void set_finish_valid()
{
    finish_valid = 1;
}


// GLOBAL: SPEL 0x4dc96c
extern int arrow_on;
// FUNCTION: SPEL 0x421870
int timer_done(int timer);
// FUNCTION: SPEL 0x421680
void restart_timer(int timer, int ms);

inline void operator*=(D3DVECTOR &v, float f)
{
    v.x *= f;
    v.y *= f;
    v.z *= f;
}

// An arrow beside the road: its movement dies out and it blinks.
// FUNCTION: SPEL 0x4296b0
int update_arrow(int object)
{
    *(D3DVECTOR *)&vehicles[object].lateral *= 0.95f;
    vehicles[object].yaw_rate *= 0.95f;
    switch (arrow_on) {
    case 0:
        d3d_objects[vehicles[object].d3d].f08 = 1;
        break;
    case 1:
        d3d_objects[vehicles[object].d3d].f08 = 0;
        break;
    }
    if (timer_done(7)) {
        if (!arrow_on) {
            arrow_on = 1;
            restart_timer(7, 1000);
            return 1;
        }
        arrow_on = 0;
        restart_timer(7, 500);
    }
    return 1;
}

// The traffic light: three pictures, each for its own time.
// FUNCTION: SPEL 0x429480
int update_traffic_light(int object)
{
    switch (ignore_stop) {
    case 0:
        d3d_objects[vehicles[object].d3d].f08 = 2;
        break;
    case 2:
        d3d_objects[vehicles[object].d3d].f08 = 1;
        break;
    case 3:
        d3d_objects[vehicles[object].d3d].f08 = 0;
        break;
    }
    if (timer_done(1)) {
        switch (ignore_stop) {
        case 0:
            restart_timer(1, 5000);
            ignore_stop = 3;
            break;
        case 2:
            restart_timer(1, 5000);
            ignore_stop = 0;
            break;
        case 3:
            restart_timer(1, 500);
            ignore_stop = 2;
            break;
        }
    }
    return 1;
}

// GLOBAL: SPEL 0x49b010
extern int angle_steps;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
extern "C" int __cdecl rand();
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }

// Whether the player hits the object; it then flies away.
// FUNCTION: SPEL 0x428ea0
int object_flyup_check_collision(int object, float mass)
{
    int other = player_object;
    if (mass == 0.0f)
        fatal_error("(object_flyup_check_collision) massa is zero\n");
    if (hits_player(object, &other)) {
        D3DVECTOR v = *(D3DVECTOR *)&vehicles[other].lateral;
        int spread = 125 - rand() % 250;
        int angle = (int)d3d_objects[vehicles[other].d3d].yaw + spread;
        if (angle > angle_steps)
            angle -= angle_steps;
        float up = (v.x + v.z) / mass;
        vehicles[object].lateral = cosine(angle) * v.x - sine(angle) * v.z * 1.5;
        vehicles[object].speed = sine(angle) * v.x - cosine(angle) * v.z * -1.5;
        vehicles[object].f70 = up;
        *(float *)vehicles[object].pad30 = 1.0f;
        vehicles[object].f10 = 1;
        return 1;
    }
    return 0;
}
