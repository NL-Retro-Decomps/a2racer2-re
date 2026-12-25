// ai_traf.cpp: the traffic's step. The file's name is not known; this one is ours. The function's
// name is by its log, HANDLE_TRAFFIC_AI.
#include <stdlib.h>
#include "spel.h"

// FUNCTION: SPEL 0x40ebd0
void roll_spring(int object);
// FUNCTION: SPEL 0x40ece0
void pitch_spring(int object);
// FUNCTION: SPEL 0x4084b0
void check_collision(int object);
// FUNCTION: SPEL 0x407fc0
void ai_read_triggers(int object);
// FUNCTION: SPEL 0x407de0
void ai_trigger_fewer_lanes(int ai, int side, int trigger);
// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk);
// FUNCTION: SPEL 0x4076b0
int handle_basic_ai(int p_object);
// FUNCTION: SPEL 0x40ede0
float keep_above_road(int object);

// FUNCTION: SPEL 0x40b770
int handle_traffic_ai(int object)
{
    pitch_spring(object);
    roll_spring(object);
    if (!flag_4d9a78)
        return 1;
    int ai = vehicles[object].ai;
    trace("\nSTART --> HANDLE_TRAFFIC_AI(object %d)\n", object);
    if (ai_instances[ai].state == 1 && ignore_stop) {
        ai_instances[ai].max_speed = 500.0f;
        ai_instances[ai].state = 0;
        trace("Current ai_state = %d. Max speed allowed = %f.\n", ai_instances[ai].state, ai_instances[ai].max_speed);
    }
    check_collision(object);
    if (!ai_instances[ai].f2c) {
        trace("\tCalling check_triggers.\n");
        if (vehicles[object].chunk != vehicles[object].prev_chunk)
            ai_read_triggers(object);
        ai_trigger_fewer_lanes(ai, vehicles[object].side, chunks[wrap_chunk(vehicles[object].chunk + 10)].trigger[0]);
        ai_trigger_fewer_lanes(ai, vehicles[object].side, chunks[wrap_chunk(vehicles[object].chunk + 10)].trigger[1]);
        trace("\tCalling change_lane.\n");
        change_lane(object, 0, ai_instances[ai].lanes);
        trace("\tCalling handle_basic_ai.\n");
        handle_basic_ai(object);
    }
    trace("\tCalling sndfx_play_object_sample.\n");
    sndfx_play_object_sample(object, ai_instances[ai].sample_loop);
    trace("FINISH -> HANDLE_TRAFFIC_AI(object %d)\n", object);
    d3d_objects[vehicles[object].d3d].pos.y = keep_above_road(object);
    return 1;
}

struct TrafficType {
    int type;                // +0x00 into the table of cars
    int behaviour;           // +0x04
};
// GLOBAL: SPEL 0x484a48
extern TrafficType traffic_types[12];
// How many cars drive along with the player and against it.
// GLOBAL: SPEL 0x484aa8
extern int cars_along;
// GLOBAL: SPEL 0x484aac
extern int cars_against;
// GLOBAL: SPEL 0x4d9ac4
extern int reversed;
// GLOBAL: SPEL 0x4d9a88
extern int grid_chunk;
// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// FUNCTION: SPEL 0x427ad0
int mesh_damage_collision_func(int object);

// Puts the traffic on the road, every third chunk behind and before the part that is drawn at the start.
// The name is ours.
// Not matching yet.
// FUNCTION: SPEL 0x40ca70
void init_traffic()
{
    int side, direction, behaviour, i;
    if (!reversed) {
        side = 1;
        direction = 1;
    } else {
        side = 0;
        direction = 0;
    }
    for (i = 0; i < cars_along / 2; i++) {
        int chunk = wrap_chunk(grid_chunk - chunks_visible - i * 3 - 5);
        int type = traffic_types[rand() % 12].type;
        behaviour = traffic_types[rand() % 12].behaviour;
        int object = add_car(type, chunk, 0, side, direction, handle_traffic_ai, mesh_damage_collision_func, 2);
        add_ai(object, behaviour, waypoint_at(chunk, 0, side), 0);
        vehicles[object].on = 0;
    }
    for (i = 0; i < cars_along / 2; i++) {
        int type = traffic_types[rand() % 12].type;
        behaviour = traffic_types[rand() % 12].behaviour;
        int chunk = wrap_chunk(grid_chunk + chunks_visible + i * 3 + 5);
        int object = add_car(type, chunk, 0, side, direction, handle_traffic_ai, mesh_damage_collision_func, 2);
        add_ai(object, behaviour, waypoint_at(chunk, 0, side), 0);
        vehicles[object].on = 0;
    }
    if (!reversed) {
        side = 0;
        direction = 0;
    } else {
        side = 1;
        direction = 1;
    }
    for (i = 0; i < cars_against / 2; i++) {
        int type = traffic_types[rand() % 12].type;
        behaviour = traffic_types[rand() % 12].behaviour;
        int chunk = wrap_chunk(grid_chunk - chunks_visible - i * 3 - 5);
        int object = add_car(type, chunk, 0, side, direction, handle_traffic_ai, mesh_damage_collision_func, 2);
        add_ai(object, behaviour, waypoint_at(chunk, 0, side), 0);
        vehicles[object].on = 0;
    }
    for (i = 0; i < cars_against / 2; i++) {
        int type = traffic_types[rand() % 12].type;
        behaviour = traffic_types[rand() % 12].behaviour;
        int chunk = wrap_chunk(grid_chunk + chunks_visible + i * 3 + 5);
        int object = add_car(type, chunk, 0, side, direction, handle_traffic_ai, mesh_damage_collision_func, 2);
        add_ai(object, behaviour, waypoint_at(chunk, 0, side), 0);
        vehicles[object].on = 0;
    }
}
