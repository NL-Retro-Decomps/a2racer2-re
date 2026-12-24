// tr_objs.cpp: what the player's car does to objects on the road, and some triggers. The file's name
// is not known; this one and the functions' names are ours.
#include "spel.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4dc964
extern int cops_hit;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// GLOBAL: SPEL 0x4dc968
extern int blink;
// GLOBAL: SPEL 0x4dc9a8
extern int f_4dc9a8;
// GLOBAL: SPEL 0x4dc9ac
extern int f_4dc9ac;
// GLOBAL: SPEL 0x4dc9b0
extern int f_4dc9b0;
// GLOBAL: SPEL 0x4dc9b4
extern int f_4dc9b4;
// GLOBAL: SPEL 0x4dc9b8
extern int f_4dc9b8;
// GLOBAL: SPEL 0x4dc9bc
extern float f_4dc9bc;
// GLOBAL: SPEL 0x4dc9c0
extern float f_4dc9c0;
// GLOBAL: SPEL 0x4d9e34
extern int player_speed;
// GLOBAL: SPEL 0x48c480
extern int posted_limit;
// GLOBAL: SPEL 0x4d9ec8
extern int has_turbo;
// GLOBAL: SPEL 0x4d9e6c
extern int f_4d9e6c;
struct ChunkList {
    int *data;
    int count;
};
// GLOBAL: SPEL 0x4e5d2c
extern ChunkList chunk_list;

// FUNCTION: SPEL 0x429020
int near_object(int object, int angle, float distance);
// FUNCTION: SPEL 0x428ea0
int hit_object(int object, float speed);
// FUNCTION: SPEL 0x428de0
void fn_428de0(int object);
// FUNCTION: SPEL 0x421870
int timer_done(int timer);
// FUNCTION: SPEL 0x421680
void restart_timer(int timer, int ms);
// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk);
// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);
typedef void (*sequence_step)();
// FUNCTION: SPEL 0x416760
void add_sequence(int steps, sequence_step begin, sequence_step tick, sequence_step end);
// FUNCTION: SPEL 0x4156d0
void flash_begin();
// FUNCTION: SPEL 0x415750
void flash_tick();
// FUNCTION: SPEL 0x415710
void flash_end();
// FUNCTION: SPEL 0x428060
void set_turbo_tank(int n);
// FUNCTION: SPEL 0x4281c0
void set_damage(int n);

struct StaticObject {
    char pad00[0x10];
    int f10;
    int sample;              // +0x14
};
inline Vehicle &vehicle(int i) { return vehicles.data[i]; }

// FUNCTION: SPEL 0x428d30
int hit_cop(int object)
{
    switch (vehicles.data[object].f10) {
    case 0:
        if (hit_object(object, 10.0f)) {
            fn_428de0(object);
            vehicles.data[object].sample = 0x12;
            cops_hit++;
            radio_message = 0x33;
        }
        break;
    case 1:
        if (near_object(object, 0x400, 4.0f))
            vehicles.data[object].sample = 0x13;
        break;
    }
    if (sndfx_play_object_sample(object, 0))
        vehicles.data[object].sample = 0;
    return 1;
}

// FUNCTION: SPEL 0x4293a0
int slow_object(int object)
{
    D3DVECTOR *v = (D3DVECTOR *)&vehicles.data[object].lateral;
    v->x *= 0.9f;
    v->y *= 0.9f;
    v->z *= 0.9f;
    vehicles.data[object].yaw_rate *= 0.9f;
    return 1;
}

// FUNCTION: SPEL 0x4293f0
int hit_sign(int object)
{
    switch (vehicles.data[object].f10) {
    case 0:
        if (hit_object(object, 4.0f))
            vehicles.data[object].sample = 0x10;
        break;
    case 1:
        if (near_object(object, 0x4fb, 4.0f))
            vehicles.data[object].sample = 0x11;
        break;
    }
    if (sndfx_play_object_sample(object, 0))
        vehicles.data[object].sample = 0;
    return 1;
}

// FUNCTION: SPEL 0x4297d0
int hit_barrier(int object)
{
    switch (vehicles.data[object].f10) {
    case 0:
        if (hit_object(object, 8.0f))
            vehicles.data[object].sample = 0x12;
        break;
    case 1:
        if (near_object(object, 0x400, 2.0f))
            vehicles.data[object].sample = 0x13;
        break;
    }
    if (sndfx_play_object_sample(object, 0))
        vehicles.data[object].sample = 0;
    return 1;
}

// FUNCTION: SPEL 0x4295d0
int blink_object(int object)
{
    switch (blink) {
    case 0:
        d3d_objects.data[vehicles.data[object].d3d].f08 = 0;
        break;
    case 1:
        d3d_objects.data[vehicles.data[object].d3d].f08 = 0;
        break;
    }
    if (timer_done(5)) {
        if (blink == 0) {
            blink = 1;
            restart_timer(5, 1000);
        } else {
            blink = 0;
            restart_timer(5, 500);
        }
    }
    return 1;
}

// FUNCTION: SPEL 0x429a20
int find_finish_chunk()
{
    for (int i = 0; i < chunk_list.count; i++) {
        if (chunks.data[chunk_list.data[i]].trigger[0] == 14)
            return wrap_chunk(i);
        if (chunks.data[chunk_list.data[i]].trigger[1] == 14)
            return wrap_chunk(i);
    }
    fatal_error("(trigger_find_start_position) unable to find finish trigger in map");
    return 0;
}

// FUNCTION: SPEL 0x429ad0
void trigger_16(int object)
{
    if (player_object == object) {
        f_4dc9b8 = 255;
        f_4dc9b0 = 0;
        f_4dc9b4 = 0;
        f_4dc9bc = 3.5f;
        f_4dc9c0 = 2000.0f;
        f_4dc9a8 = 1;
        f_4dc9ac = 0;
    }
}

// FUNCTION: SPEL 0x42a2e0
void trigger_speed_camera(int object)
{
    Vehicle *v = &vehicles.data[object];
    int before = v->prev_chunk;
    int now = v->chunk;
    if (player_speed > posted_limit && before < now) {
        sndfx_play(11);
        add_sequence(0, flash_begin, flash_tick, flash_end);
    }
}

// FUNCTION: SPEL 0x42a460
int find_start_chunk()
{
    for (int i = 0; i < chunk_list.count; i++) {
        if (chunks.data[chunk_list.data[i]].trigger[0] == 13)
            return wrap_chunk(i - 1);
        if (chunks.data[chunk_list.data[i]].trigger[1] == 13)
            return wrap_chunk(i - 1);
    }
    return 0;
}

// FUNCTION: SPEL 0x42a4d0
void trigger_pit(int object)
{
    if (waypoints.data[vehicles.data[object].waypoint].trigger == 2) {
        if (has_turbo)
            set_turbo_tank(100);
        set_damage(0);
        sndfx_play(0x2f);
        radio_message = 0x30;
    }
}
