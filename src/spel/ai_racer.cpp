// ai_racer.cpp: the racers under the new AI. The file is named by its __FILE__.
#include "spel.h"

// GLOBAL: SPEL 0x4a5c00
extern int temp_camera_object;
// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// FUNCTION: SPEL 0x413be0
void move_racer_wheels(int object);
// FUNCTION: SPEL 0x40af90
void check_racer_trigger(int object, int chunk);
// FUNCTION: SPEL 0x406bf0
void ai_reset_triggers(int object, int lane);
// FUNCTION: SPEL 0x4083d0
void ai_collision(int object);
// FUNCTION: SPEL 0x411650
void racer_finished(int object);
// FUNCTION: SPEL 0x42ae20
void car_at_zero(int object);

inline void finish_collision(int object)
{
    trace("FRAME: %06d.\n", frame);
    trace("Finishing collision for object %d.\n");
    vehicles[object].lateral = 0;
    vehicles[object].f70 = 0;
    vehicles[object].speed = 0;
    vehicles[object].yaw_rate = 0;
    int side, lane;
    waypoint_side(vehicles[object].chunk, vehicles[object].waypoint, &side, &lane);
    ai_reset_triggers(object, lane);
}

// A car that hit something slows down, and is put back on its lane after half a second. When that
// goes on more than five times it drives back first.
// Not matching yet.
// FUNCTION: SPEL 0x4084b0
void check_collision(int object)
{
    int ai = vehicles[object].ai;
    trace("FRAME: %06d.\n", frame);
    trace("Checking collisions for object %d.\n", object);
    if (ai_instances[ai].f2c == 1) {
        trace("AI Collision (object %d) is true.\n", object);
        trace("Ontrack = %d.\n", vehicles[object].f38);
        if (ai_instances[ai].collisions == -1) {
            ai_instances[ai].stuck_time = ai_instances[ai].stuck_time + game_timer.get_dt();
            if (ai_instances[ai].stuck_time > 5.0f) {
                ai_instances[ai].collisions = 0;
                finish_collision(object);
            }
        } else if (vehicles[object].f3c == 0) {
            trace("Object collision is false.\n");
            ai_instances[ai].f30 += game_timer.get_dt();
            trace("New timer value = %f.\n", ai_instances[ai].f30);
            ai_collision(object);
            if (ai_instances[ai].f30 > 0.5f) {
                vehicles[object].f38 = 1;
                ai_instances[ai].f2c = 0;
                ai_instances[ai].f30 = 0;
                finish_collision(object);
            }
            ai_instances[ai].collisions = 0;
        } else {
            trace("Object %d collision is true. Resetting timer.\n", object);
            ai_instances[ai].f30 = 0;
            ai_instances[ai].collisions++;
            if (ai_instances[ai].collisions > 5) {
                vehicles[object].f38 = 1;
                vehicles[object].speed = -3.0f;
                ai_instances[ai].collisions = -1;
            }
        }
    }
}

inline float preferred_speed(int behaviour)
{
    return ai_behaviours[behaviour].preferred_speed;
}
inline float allowed_speed(int ai)
{
    return ai_instances[ai].max_speed;
}

// HANDLE_RACER_AI, by its log.
// Not matching yet.
// FUNCTION: SPEL 0x40ac90
int racer_tick(int object)
{
    if (ai_model == 1) {
        if (!race_running || !flag_4d9a78)
            return 1;
        int ai = vehicles[object].ai;
        trace("\nSTART --> HANDLE_RACER_AI(object %d)\n", object);
        trace("ai_object_index = %d.\n", temp_camera_object);
        trace("Checking for collision.\n");
        check_collision(object);
        if (!ai_instances[ai].f2c) {
            trace("No collision.\n");
            if (vehicles[object].chunk != vehicles[object].prev_chunk)
                check_racer_trigger(object, -1);
            int behaviour = ai_instances[ai].behaviour;
            switch (ai_instances[ai].racer_state) {
            case 0: {
                int lead = ai_instances[ai].progress - player_progress;
                if (lead > 5)
                    ai_instances[ai].max_speed = preferred_speed(behaviour) - (lead - 5) * 2;
                else
                    ai_instances[ai].max_speed = preferred_speed(behaviour);
                if (ai_instances[ai].max_speed < 5.0f)
                    ai_instances[ai].max_speed = 5.0f;
                break;
            }
            case 1: {
                int lead = vehicles[object].chunk - vehicles[player_object].chunk;
                if (lead < -9) {
                    ai_instances[ai].max_speed = player_top_speed;
                    if (allowed_speed(ai) < preferred_speed(behaviour))
                        ai_instances[ai].max_speed = preferred_speed(behaviour);
                } else if (lead < -3) {
                    ai_instances[ai].max_speed = preferred_speed(behaviour);
                    ai_instances[ai].racer_state = 0;
                } else {
                    if (lead > 0)
                        ai_instances[ai].max_speed = (1.0f - lead / 15 * 0.2f) * vehicles[player_object].speed;
                    else
                        ai_instances[ai].max_speed = vehicles[player_object].speed;
                    if (ai_instances[ai].max_speed < 15.0f)
                        ai_instances[ai].max_speed = 15.0f;
                }
                break;
            }
            case 2:
                break;
            default:
                fatal_error("%s(%d): Illegal racer state.\n", "C:\\work\\A2racII\\Game\\ai_racer.cpp", 134);
            }
            trace("\tCalling change_lane.\n");
            change_lane(object, ai_instances[ai].wish, -1);
            if (ai_instances[ai].wish != 7) {
                trace("\tCalling handle_basic_ai.\n");
                handle_basic_ai(object);
            }
        }
        trace("\tCalling sndfx_play_object_sample.\n");
        sndfx_play_object_sample(object, ai_instances[ai].sample_loop);
        trace("FINISH -> HANDLE_RACER_AI(object %d)\n", object);
        move_racer_wheels(object);
    } else
        move_racer_wheels(object);
    return 1;
}

// What a trigger on the road does to a racer.
// FUNCTION: SPEL 0x40b030
void check_trigger(int trigger, int ai, int object)
{
    switch (trigger) {
    case 14:
        trace("\tTRIGGER_FINISH_POSITION.\n");
        if (ai_instances[ai].finish_armed == 1) {
            ai_instances[ai].laps++;
            if (ai_instances[ai].laps == nr_laps && ai_instances[ai].behaviour != 0) {
                ai_instances[ai].behaviour = 0;
                ai_instances[ai].max_speed = 0;
                vehicles[object].tick = (void (*)(int))handle_basic_ai;
                ai_instances[ai].racer_state = 2;
                trace("Racer (obj %d) has finished.\n", object);
                racer_finished(object);
            }
        }
        break;
    case 15:
        trace("\tTRIGGER_FINISH_VALID.\n");
        ai_instances[ai].finish_armed = 1;
        break;
    case 9:
        trace("\tTRIGGER_ZERO_CHUNK_MARKER.\n");
        car_at_zero(object);
        break;
    case 46:
        trace("Object %d.\n", object);
        trace("\tTRIGGER_FUEL_APPROACH.\n");
        ai_instances[ai].wish = 5;
        ai_instances[ai].max_speed = ai_behaviours[ai_instances[ai].behaviour].preferred_speed * 0.5f;
        break;
    case 47:
        trace("Object %d.\n", object);
        trace("\tTRIGGER_FINAL_APPROACH.\n");
        ai_instances[ai].wish = 1;
        ai_instances[ai].max_speed = ai_behaviours[ai_instances[ai].behaviour].preferred_speed * 0.25f;
        break;
    case 2:
        trace("Object %d.\n", object);
        trace("\tTRIGGER_BENZINE_STATION.\n");
        ai_instances[ai].max_speed = 0;
        vehicles[object].speed = 0;
        ai_instances[ai].wish = 7;
        break;
    default:
        trace("Object %d.\n", object);
        trace("Unknown trigger %d.\n", trigger);
    }
}
