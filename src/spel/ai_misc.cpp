// ai_misc.cpp: the racers' progress, their triggers and their cars' tuning. The file's name is not
// known; this one and the functions' names are ours.
#include <math.h>
#include "spel.h"

// GLOBAL: SPEL 0x4d9ed4
extern int injection_upgrade;
// GLOBAL: SPEL 0x4d9b1c
extern int difficulty_modifier;
// FUNCTION: SPEL 0x40b030
void check_trigger(int trigger, int ai, int object);
// FUNCTION: SPEL 0x408780
int is_behind(int object, const D3DVECTOR *p);

// FUNCTION: SPEL 0x40af90
void check_racer_trigger(int object, int chunk)
{
    trace("\ncheck_racer_trigger(%d, %d).\n", object, chunk);
    int c;
    if (chunk == -1)
        c = vehicles[object].chunk;
    else
        c = chunk;
    int ai = vehicles[object].ai;
    for (int i = 0; i < 2; i++)
        check_trigger(chunks[c].trigger[i], ai, object);
    check_trigger(((int *)&waypoints[vehicles[object].waypoint])[1], ai, object);
}

// The start of a racer's progress. The name and the fields' are ours.
struct RacerProgress {
    int f00;
    int chunk;               // +0x04
    int f08, f0c, f10;
    AIControl control;       // +0x14
    void init(int ai);
};

#pragma auto_inline(off)
// FUNCTION: SPEL 0x409500
void RacerProgress::init(int ai)
{
    f00 = -1;
    chunk = vehicles[ai_records[ai].object].chunk;
    f08 = -1;
    f0c = 0;
    f10 = 0;
}
#pragma auto_inline(on)

// FUNCTION: SPEL 0x409540
void track_racer_progress(int ai)
{
    AIRecord &r = ai_records[ai];
    if (vehicles[ai_records[ai].object].chunk != ai_records[ai].chunk) {
        ai_records[ai].prev_chunk = ai_records[ai].chunk;
        ai_records[ai].chunk = vehicles[ai_records[ai].object].chunk;
        ai_records[ai].chunk_time = 0;
        if (ai < 3) {
            if (chunk_after(ai_records[ai].chunk, ai_records[ai].prev_chunk) == 1)
                ai_instances[vehicles[racer_slots[ai].object].ai].progress += chunk_distance(ai_records[ai].prev_chunk, ai_records[ai].chunk);
            else
                ai_instances[vehicles[racer_slots[ai].object].ai].progress -= chunk_distance(ai_records[ai].prev_chunk, ai_records[ai].chunk);
        }
    } else
        ai_records[ai].chunk_time += game_timer.get_dt();
}

#pragma auto_inline(off)
// FUNCTION: SPEL 0x408c00
int racers_ahead()
{
    int n = 0;
    for (int i = 0; i < 3; i++) {
        int progress = ai_instances[vehicles[racer_slots[i].object].ai].progress;
        if (player_progress < progress)
            n++;
        else if (player_progress == progress) {
            D3DVECTOR p;
            p.x = pos_x(ai_records[i].object);
            p.z = pos_z(ai_records[i].object);
            if (!is_behind(player_object, &p))
                n++;
        }
    }
    return n;
}
#pragma auto_inline(on)

// FUNCTION: SPEL 0x4108d0
void tune_racers()
{
    float factors[10] = {0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.1f, 1.2f, 1.3f, 1.4f, 1.5f};
    int upgrades = 0;
    if (motor_upgrade)
        upgrades = 1;
    if (gearbox_upgrade)
        upgrades++;
    if (injection_upgrade)
        upgrades++;
    for (int i = 0; i < 3; i++) {
        int n = player_car + upgrades - ai_records[i].control.car_type;
        if (n < 0)
            n = 0;
        if (n > 3)
            n = 3;
        if (difficulty_modifier > 9)
            fatal_error("Difficulty modifier has invalid value");
        *(float *)&ai_records[i].control.f2c = n * 4.0f;
        if (gearbox_upgrade) {
            for (int g = 0; g < 6; g++)
                car_tweaks[ai_records[i].control.car_type].field[18 + g] *= factors[difficulty_modifier];
        } else {
            for (int g = 0; g < 5; g++)
                car_tweaks[ai_records[i].control.car_type].field[12 + g] *= factors[difficulty_modifier];
        }
    }
}

// FUNCTION: SPEL 0x446a10
int in_reach(int object, int other);

struct CarEntry {
    int used;                // +0x00
    int object;              // +0x04
    int kind;                // +0x08 4 = police
};
// GLOBAL: SPEL 0x4a64a0
extern CarEntry car_list[250];

// May something come at this waypoint now? Not when the ones before and beside it are taken, nor
// near another racer.
// FUNCTION: SPEL 0x40b650
int waypoint_free(int waypoint, int object, int always)
{
    if (!always) {
        if (rand() % 30)
            return 0;
        if (1.0f / game_timer.get_dt() < 14.5f)
            return 0;
    }
    if (waypoint != -1) {
        if (waypoints[waypoint].obstacle_count != 0 || waypoints[waypoints[waypoint].next].obstacle_count != 0 || waypoints[waypoints[waypoint].prev].obstacle_count != 0)
            return 0;
        int next = waypoints[waypoint].next;
        if (next != -1)
            if (waypoints[next].obstacle_count)
                return 0;
        int prev = waypoints[waypoint].prev;
        if (prev != -1)
            if (waypoints[prev].obstacle_count)
                return 0;
    }
    for (int i = 0; i < 250; i++) {
        if (car_list[i].used && vehicles[car_list[i].object].on && in_reach(object, car_list[i].object) && car_list[i].object != object)
            return 0;
    }
    return 1;
}

// The rules' tests.
// FUNCTION: SPEL 0x401960
int ai_target_behind(int idx);
// FUNCTION: SPEL 0x4019f0
int ai_target_caught(int idx);
// FUNCTION: SPEL 0x434140
int path_true(int idx);
// FUNCTION: SPEL 0x401b00
int ai_wait_over(int idx);
// FUNCTION: SPEL 0x401ef0
int ai_stopped(int idx);
// FUNCTION: SPEL 0x401f60
int ai_target_wrong_way(int idx);
// FUNCTION: SPEL 0x402080
int ai_target_right_way(int idx);
// FUNCTION: SPEL 0x401d70
int ai_target_turned(int idx);
// FUNCTION: SPEL 0x401d90
int ai_target_back(int idx);
// FUNCTION: SPEL 0x401ff0
int ai_stuck_in_chase(int idx);
// FUNCTION: SPEL 0x402050
int ai_stuck(int idx);
// FUNCTION: SPEL 0x401e20
int ai_chase_over(int idx);
// FUNCTION: SPEL 0x401fb0
int ai_target_reversing(int idx);
// FUNCTION: SPEL 0x401b60
int ai_too_far(int idx);
// FUNCTION: SPEL 0x401cf0
int ai_near_player(int idx);
// FUNCTION: SPEL 0x401780
int ai_player_behind(int idx);
// FUNCTION: SPEL 0x4018b0
int ai_lead_chance(int idx);
// FUNCTION: SPEL 0x403420
int ai_fsm_racer_rule(int i, int from, int to, int result, int (*test)(int));
// FUNCTION: SPEL 0x403460
int ai_fsm_cop_rule(int i, int from, int to, int result, int (*test)(int));

// The rules by which the police change what they do.
// FUNCTION: SPEL 0x409200
void init_cop_rules()
{
    ai_fsm_cop_rule(0, 3, 4, 1, ai_target_behind);
    ai_fsm_cop_rule(1, 4, 3, 0, ai_target_behind);
    ai_fsm_cop_rule(2, 4, 5, 1, ai_target_caught);
    ai_fsm_cop_rule(3, 3, 5, 1, ai_target_caught);
    ai_fsm_cop_rule(4, 5, 6, 1, path_true);
    ai_fsm_cop_rule(5, 6, 17, 1, ai_wait_over);
    ai_fsm_cop_rule(6, 17, 8, 1, ai_stopped);
    ai_fsm_cop_rule(7, 3, 16, 1, ai_target_wrong_way);
    ai_fsm_cop_rule(8, 4, 16, 1, ai_target_wrong_way);
    ai_fsm_cop_rule(9, 16, 3, 1, ai_target_right_way);
    ai_fsm_cop_rule(10, 4, 14, 1, ai_target_turned);
    ai_fsm_cop_rule(11, 16, 14, 1, ai_target_turned);
    ai_fsm_cop_rule(13, 14, 3, 1, ai_target_back);
    ai_fsm_cop_rule(14, 16, 10, 1, ai_stuck_in_chase);
    ai_fsm_cop_rule(15, 3, 10, 1, ai_stuck);
    ai_fsm_cop_rule(16, 3, 15, 1, ai_chase_over);
    ai_fsm_cop_rule(17, 15, 8, 1, ai_stopped);
    ai_fsm_cop_rule(18, 3, 14, 1, ai_target_reversing);
    ai_fsm_cop_rule(19, 4, 14, 1, ai_target_reversing);
    ai_fsm_cop_rule(20, 16, 14, 1, ai_target_reversing);
}

// GLOBAL: SPEL 0x4d9b20
extern int f_4d9b20;
// FUNCTION: SPEL 0x408080
void backtrack_speed_trigger(int object, int *speed, int *lane);
// FUNCTION: SPEL 0x4088f0
void ai_handle_trigger(int rec, int trigger);
// FUNCTION: SPEL 0x40be40
int clear_mappers();
inline RacerProgress &progress_of(int i) { return *(RacerProgress *)&ai_records[i].waypoint; }

// FUNCTION: SPEL 0x4093b0
void init_ai_records()
{
    int i;
    for (i = 0; i < 3; i++) {
        int speed, lane;
        progress_of(i).control.reset();
        ai_records[i].set_state(0);
        progress_of(i).init(i);
        ai_instances[i].progress = 0;
        backtrack_speed_trigger(ai_records[i].object, &speed, &lane);
        ai_handle_trigger(i, speed);
    }
    for (i = 3; i < 15; i++) {
        ai_records[i].object = -1;
        progress_of(i).control.reset();
        progress_of(i).init(i);
    }
    if (!f_4d9b20) {
        ai_fsm_racer_rule(0, 0, 11, 2, ai_too_far);
        ai_fsm_racer_rule(1, 11, 0, 1, ai_near_player);
    }
    ai_fsm_racer_rule(2, 7, 0, 1, ai_wait_over);
    ai_fsm_racer_rule(3, 0, 10, 1, ai_stuck);
    ai_fsm_racer_rule(4, 0, 1, 1, ai_player_behind);
    ai_fsm_racer_rule(5, 1, 2, 1, ai_lead_chance);
    ai_fsm_racer_rule(6, 2, 0, 0, ai_player_behind);
    init_cop_rules();
    tune_racers();
    clear_mappers();
}

// State 3 handler. The name is ours.
// FUNCTION: SPEL 0x409df0
void ai_state_3(int rec_idx);

// Does what a record's state asks for.
// FUNCTION: SPEL 0x408a50
void ai_run_state(int rec)
{
    switch (ai_records[rec].state) {
    case 3:
        ai_state_3(rec);
        break;
    case 2:
        ai_state_cut_in(rec);
        break;
    case 9:
        ai_state_9(rec);
        break;
    case 0:
    case 1:
        ai_state_drive(rec);
        break;
    case 4:
        ai_state_cop_ahead(rec);
        break;
    case 10:
        ai_state_unstick(rec);
        break;
    case 6:
        ai_state_6(rec);
        break;
    case 7:
        ai_state_7(rec);
        break;
    case 8:
        ai_state_coast_down(rec);
        break;
    case 5:
        ai_state_caught(rec);
        break;
    case 15:
        ai_state_15(rec);
        break;
    case 11:
        ai_state_pinned(rec);
        break;
    case 14:
        ai_state_14(rec);
        break;
    case 17:
        ai_state_17(rec);
        break;
    case 16:
        ai_state_16(rec);
        break;
    default:
        fatal_error("Illegal state. Function: HandleAIObject");
    }
    track_racer_progress(rec);
}

// GLOBAL: SPEL 0x4d9e54
extern int f_4d9e54;
// GLOBAL: SPEL 0x4d9e60
extern int player_position;
// The places of the racers, 0 for the first; equal ones, the player's too, are made different.
// FUNCTION: SPEL 0x408cb0
void set_positions()
{
    int i, j;
    D3DVECTOR p;
    for (i = 0; i < 3; i++) {
        int place = 0;
        if (player_progress > ai_instances[vehicles[racer_slots[i].object].ai].progress)
            place = 1;
        else if (player_progress == ai_instances[vehicles[racer_slots[i].object].ai].progress) {
            p.x = pos_x(player_object);
            p.z = pos_z(player_object);
            if (!is_behind(ai_records[i].object, &p))
                place = 1;
        }
        for (j = 0; j < 3; j++) {
            if (j == i)
                continue;
            if (ai_instances[vehicles[racer_slots[j].object].ai].progress > ai_instances[vehicles[racer_slots[i].object].ai].progress)
                place++;
            else if (ai_instances[vehicles[racer_slots[j].object].ai].progress == ai_instances[vehicles[racer_slots[i].object].ai].progress) {
                    p.x = d3d_objects[vehicles[ai_records[j].object].d3d].pos.x;
                p.z = d3d_objects[vehicles[ai_records[j].object].d3d].pos.z;
                if (!is_behind(ai_records[i].object, &p))
                    place++;
            }
        }
        racer_slots[i].position = place;
    }
    for (int place = 0; place < 4; place++) {
        int same = 0;
        for (i = 0; i < 3; i++)
            if (place == racer_slots[i].position)
                same++;
        if (place == player_position)
            same++;
        if (same <= 1)
            same = 0;
        else
            same--;
        if (same) {
            int moved = 0;
            for (i = 0; moved < same; i++)
                if (racer_slots[i].position == place) {
                    racer_slots[i].position += moved + 1;
                    moved++;
                }
        }
    }
}

// Every frame: the racers and the police that have a record.
// FUNCTION: SPEL 0x408ed0
void ai_run()
{
    if (race_running && flag_4d9a78) {
        for (int i = 0; i < 15; i++) {
            if (ai_records[i].object == -1)
                continue;
            ai_run_state(i);
            if (i < 3) {
                int chunk = vehicles[ai_records[i].object].chunk;
                for (int j = 0; j < 2; j++)
                    ai_handle_trigger(i, chunks[chunk].trigger[j]);
                ai_handle_trigger(i, waypoints[vehicles[ai_records[i].object].waypoint].trigger);
            } else {
                if (game_mode == 3 || game_mode == 6)
                    siren(ai_records[i].object, 0);
                int chunk = vehicles[ai_records[i].object].chunk;
                for (int j = 0; j < 2; j++) {
                    int trigger = chunks[chunk].trigger[j];
                    if (trigger >= 14 && trigger <= 15 && !tracks[etappe].city)
                        ai_records[i].state = 9;
                }
                int trigger = waypoints[vehicles[ai_records[i].object].waypoint].trigger;
                if (trigger >= 14 && trigger <= 15 && !tracks[etappe].city)
                    ai_records[i].state = 9;
            }
        }
        if (!f_4d9e54)
            player_position = racers_ahead();
        set_positions();
    }
}

// GLOBAL: SPEL 0x4e5d30
extern int chunk_count;
// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// FUNCTION: SPEL 0x445d70
int chunks_around(int chunk, int n, int *from, int *to, int *from2, int *to2);
// FUNCTION: SPEL 0x40c5f0
void turn_off_adac();
// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk);
// FUNCTION: SPEL 0x442150
int rceng_get_waypoint_index(int chunk, int lane, int side);
// FUNCTION: SPEL 0x4420f0
D3DVECTOR rceng_get_waypoint_position(int chunk, int lane, int side);
// FUNCTION: SPEL 0x442230
void rceng_set_object_to_chunk_angle(int object, int chunk, int direction);
// FUNCTION: SPEL 0x442520
void rceng_remove_object_in_waypoint_obstacle_list(int object);
// FUNCTION: SPEL 0x4424b0
void rceng_add_object_in_waypoint_obstacle_list(int object, int is_player);
// FUNCTION: SPEL 0x406bf0
void ai_reset_triggers(int object, int lane);

#pragma auto_inline(off)
// Puts a car on the first lane of another chunk, or switches it off when there is no room.
// FUNCTION: SPEL 0x40b480
void move_car_to(int object, int chunk, int always)
{
    int direction;
    chunk = wrap_chunk(chunk);
    if (vehicles[object].ai == -1)
        return;
    int side = vehicles[object].side;
    switch (side) {
    case 0:
        direction = reversed != 0;
        break;
    case 1:
        direction = reversed == 0;
        break;
    }
    if (!reversed) {
        if (chunks[chunk].n_waypoints[1] == 1)
            return;
    } else {
        if (chunks[chunk].n_waypoints[0] == 1)
            return;
    }
    int waypoint = rceng_get_waypoint_index(chunk, 0, side);
    if (waypoint_free(waypoint, object, always)) {
        rceng_remove_object_in_waypoint_obstacle_list(object);
        D3DVECTOR pos;
        pos = rceng_get_waypoint_position(chunk, 0, side);
        rceng_set_object_to_chunk_angle(object, chunk, direction);
        d3d_objects[vehicles[object].d3d].pos = pos;
        vehicles[object].prev_chunk = chunk;
        vehicles[object].chunk = chunk;
        ai_reset_triggers(object, 0);
        vehicles[object].waypoint = waypoint;
        ai_instances[vehicles[object].ai].waypoint = waypoint;
        ai_instances[vehicles[object].ai].next_waypoint = waypoint;
        rceng_add_object_in_waypoint_obstacle_list(object, 0);
        vehicles[object].on = 1;
    } else
        vehicles[object].on = 0;
}
#pragma auto_inline(on)

// Cars that are left behind come back at the other end of what is seen of the road.
// FUNCTION: SPEL 0x40b2d0
void move_cars(int object)
{
    int half = chunk_count / 2;
    int from, to, from2, to2;
    int wraps = chunks_around(vehicles[object].chunk, chunks_visible - 1, &from, &to, &from2, &to2);
    for (int i = 0; i < 250; i++) {
        if (!car_list[i].used || car_list[i].object == object)
            continue;
        int chunk = vehicles[car_list[i].object].chunk;
        if (wraps) {
            if (chunk < half) {
                if (chunk > to2) {
                    switch (car_list[i].kind) {
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
                        turn_off_adac();
                        break;
                    default:
                        move_car_to(car_list[i].object, from, 0);
                    }
                }
            } else {
                if (chunk < from) {
                    switch (car_list[i].kind) {
                    case 3:
                        break;
                    case 4:
                        if (cop_states[ai_instances[vehicles[car_list[i].object].ai].cop].state == 1)
                            siren(car_list[i].object, 0);
                        break;
                    case 5:
                        turn_off_adac();
                        break;
                    default:
                        move_car_to(car_list[i].object, to2, 0);
                    }
                }
            }
        } else {
            if (chunk < from) {
                switch (car_list[i].kind) {
                case 3:
                    break;
                case 4:
                    if (cop_states[ai_instances[vehicles[car_list[i].object].ai].cop].state == 1)
                        siren(car_list[i].object, 0);
                    break;
                case 5:
                    turn_off_adac();
                    break;
                default:
                    move_car_to(car_list[i].object, to, 0);
                }
            } else if (chunk > to) {
                switch (car_list[i].kind) {
                case 3:
                    break;
                case 4:
                    break;
                case 5:
                    turn_off_adac();
                    break;
                default:
                    move_car_to(car_list[i].object, from, 0);
                }
            }
        }
    }
}

// Whether a point lies behind the car, by the road's direction at its waypoint. On a waypoint without
// links the game asks for the bearing of a point it has not set.
// FUNCTION: SPEL 0x408780
int is_behind(int object, const D3DVECTOR *point)
{
    D3DVECTOR p, d;
    int waypoint = vehicles[object].waypoint;
    int next = waypoints[waypoint].next;
    if (next < 0) {
        next = waypoints[waypoint].lane_down;
        if (next < 0) {
            next = waypoints[waypoint].lane_up;
            if (next < 0) {
                next = waypoints[waypoint].prev;
                if (next < 0) {
                    int angle = bearing(object, &p.x);
                    if (angle > 1024 && angle < 3072)
                        return 1;
                    return 0;
                }
            }
        }
    }
    get_waypoint_pos(next, &p.x);
    d.x = p.x;
    d.z = p.z;
    get_waypoint_pos(waypoint, &p.x);
    d.x -= p.x;
    d.z -= p.z;
    int d3d = vehicles[object].d3d;
    D3DVECTOR q;
    q.x = point->x - d3d_objects[d3d].pos.x;
    q.z = point->z - d3d_objects[d3d].pos.z;
    double a = sqrt(d.x * d.x + d.z * d.z);
    double b = sqrt(q.x * q.x + q.z * q.z);
    float n = d.x * q.x + d.z * q.z;
    float l = a + b;
    if (n / l < 0.0f)
        return 1;
    return 0;
}
