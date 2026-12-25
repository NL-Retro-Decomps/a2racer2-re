// ai_traf.cpp: the traffic's step. The file's name is not known; this one is ours. The function's
// name is by its log, HANDLE_TRAFFIC_AI.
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
