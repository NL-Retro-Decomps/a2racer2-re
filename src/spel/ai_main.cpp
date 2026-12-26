// ai_main.cpp: the traffic's AI (discoveries "handle_basic_ai", "The AI instance records"). The
// file is named by its asserts' __FILE__.
#include <stdlib.h>
#include "spel.h"

// GLOBAL: SPEL 0x4a5b88
T_ARRAY<t_ai_behavior> ai_behaviours("AI Behaviors", "t_ai_behavior");

// The initialiser of ai_behaviours, and its destructor, run at exit.
// SYNTHETIC: SPEL 0x405960
// $E12
// SYNTHETIC: SPEL 0x405a30
// $E10

// GLOBAL: SPEL 0x4a5b40
T_ARRAY<t_ai_state> ai_instances("AI_States", "t_ai_state");

// The initialiser of ai_instances, and its destructor.
// SYNTHETIC: SPEL 0x405a90
// $E17
// SYNTHETIC: SPEL 0x405b60
// $E15

// A behaviour's top speed; the name is the game's own ("bh_top_speed(p_behavior) = %f.\n",
// 0x4069b9). An inline function: its result is copied with fld/fstp.
inline float bh_top_speed(int p_behavior)
{
    return ai_behaviours[p_behavior].preferred_speed;
}

// An AI's speed limit; the name is the game's own ("After clipping against
// ai_max_speed_allowed", 0x4073e0). Inline: ai_read_triggers (0x407fc0) copies its result first.
inline float ai_max_speed_allowed(int p_ai)
{
    return ai_instances[p_ai].max_speed;
}

// More of these; ai_chosen_speed and bh_brake_speed are the game's own names (0x407370).
inline float ai_chosen_speed(int p_ai)
{
    return ai_instances[p_ai].chosen_speed;
}
inline float ai_skill(int p_ai)
{
    return ai_instances[p_ai].skill;
}
inline float bh_brake_speed(int p_behavior)
{
    return ai_behaviours[p_behavior].brake_speed;
}
inline float bh_range(int p_behavior)
{
    return ai_behaviours[p_behavior].range;
}

inline float top_speed(int behavior)
{
    return ai_behaviours[behavior].preferred_speed;
}

// GLOBAL: SPEL 0x483850
int start_chunk = -1;
// FUNCTION: SPEL 0x429a20
int find_finish_chunk();
// FUNCTION: SPEL 0x4026c0
int new_cop(int object);
// FUNCTION: SPEL 0x402200
void RESET_COP(int object, int cop);

// FUNCTION: SPEL 0x406800
void add_ai(int object, int behavior, int waypoint, int lane)
{
    if (start_chunk == -1)
        start_chunk = find_finish_chunk();
    int ai = ai_instances.get_new();
    ai_instances[ai].skill = 1.0f;
    int speed_trigger = 8;
    int lane_trigger;
    if (vehicles[object].side != 1 && vehicles[object].side != 0)
        fatal_error("%s(%d): obj_side(%d) = %d is illegal!.\n", "C:\\work\\A2racII\\Game\\ai_main.CPP", 630, object, vehicles[object].side);
    if (vehicles[object].side == 1)
        lane_trigger = 18;
    if (vehicles[object].side == 0)
        lane_trigger = 40;
    trace("Adding ai to object %d, at waypoint %d. AI-INDEX = %d, behavior = %d\n", object, waypoint, ai, behavior);
    ai_instances[ai].behaviour = behavior;
    ai_instances[ai].waypoint = waypoint;
    ai_instances[ai].next_waypoint = waypoint;
    if (behavior == 0)
        ai_instances[ai].max_speed = 0;
    else
        ai_instances[ai].max_speed = 500.0f;
    ai_instances[ai].f20 = 15;
    trace("bh_top_speed(p_behavior) = %f.\n", top_speed(behavior));
    ai_instances[ai].chosen_speed = top_speed(behavior);
    trace("ai_chosen_speed(l_ai) = %f.\n", ai_instances[ai].chosen_speed);
    ai_instances[ai].lane = lane;
    ai_instances[ai].f10 = 10;
    ai_instances[ai].state = 0;
    ai_instances[ai].f0c = 0;
    ai_instances[ai].f2c = 0;
    ai_instances[ai].f30 = 0;
    ai_instances[ai].racer_state = 0;
    ai_instances[ai].wish = 1;
    ai_instances[ai].finish_armed = 0;
    ai_instances[ai].lanes = 2;
    vehicles[object].ai = ai;
    vehicles[object].f38 = 1;
    if (behavior >= 2 && behavior <= 5) {
        backtrack_speed_trigger(object, &speed_trigger, &lane_trigger);
        ai_trigger(ai, vehicles[object].side, speed_trigger);
        ai_trigger(ai, vehicles[object].side, lane_trigger);
        ai_instances[ai].skill = (rand() * (1.0f / 32767.0f)) * 0.2f - -0.9f;
    }
    if (behavior == 14) {
        ai_instances[ai].cop = new_cop(object);
        ai_instances[ai].max_speed = 0;
        RESET_COP(object, ai_instances[ai].cop);
    } else
        ai_instances[ai].cop = -1;
    ai_instances[ai].old_sample = vehicles[object].sample;
    ai_instances[ai].sample_loop = 1;
    ai_instances[ai].stuck_time = 0;
    ai_instances[ai].f54 = 0;
    ai_instances[ai].collisions = 0;
    ai_instances[ai].progress = vehicles[object].chunk - start_chunk;
    ai_instances[ai].chunk = vehicles[object].chunk;
    ai_instances[ai].laps = 0;
}

// Puts an AI in a lane and reads the last speed and lane signs behind it again. The name is
// ours.
// FUNCTION: SPEL 0x406bf0
void ai_reset_triggers(int object, int lane)
{
    int speed_trigger = 8;
    int lane_trigger;
    if (vehicles[object].side != 1 && vehicles[object].side != 0)
#line 743 "C:\\work\\A2racII\\Game\\ai_main.CPP"
        fatal_error("%s(%d): obj_side(%d) = %d is illegal!.\n", __FILE__, __LINE__, object, vehicles[object].side);
    if (vehicles[object].side == 1)
        lane_trigger = 18;
    if (vehicles[object].side == 0)
        lane_trigger = 40;
    int ai = vehicles[object].ai;
    int behaviour = ai_instances[ai].behaviour;
    ai_instances[ai].lane = lane;
    if (ai_instances[ai].behaviour == 0)
        ai_instances[ai].max_speed = 0;
    else
        ai_instances[ai].max_speed = bh_top_speed(behaviour);
    vehicles[object].f38 = 1;
    if (behaviour >= 2 && behaviour <= 5) {
        backtrack_speed_trigger(object, &speed_trigger, &lane_trigger);
        ai_trigger(ai, vehicles[object].side, speed_trigger);
        ai_trigger(ai, vehicles[object].side, lane_trigger);
    }
}

// Moves the AI car's waypoint to the next lane on the right (lane + 1); 1 when it did. The name
// is ours.
// FUNCTION: SPEL 0x406d10
int lane_right(int ai)
{
    int waypoint = ai_instances[ai].waypoint;
    int prev = waypoints[waypoint].prev;
    if (prev != -1) {
        int other = waypoints[prev].lane_up;
        if (other != -1 && waypoint != other) {
            if (ai_instances[ai].next_waypoint == waypoint)
                ai_instances[ai].next_waypoint = waypoint;
            ai_instances[ai].waypoint = other;
            ai_instances[ai].f0c = 0;
            return 1;
        }
    }
    return 0;
}

// The same to the left (lane - 1).
// FUNCTION: SPEL 0x406d90
int lane_left(int ai)
{
    int waypoint = ai_instances[ai].waypoint;
    int prev = waypoints[waypoint].prev;
    if (prev != -1) {
        int other = waypoints[prev].lane_down;
        if (other != -1 && waypoint != other) {
            if (ai_instances[ai].next_waypoint == waypoint)
                ai_instances[ai].next_waypoint = waypoint;
            ai_instances[ai].waypoint = other;
            ai_instances[ai].f0c = 0;
            return 1;
        }
    }
    return 0;
}

// Has the car come within p_range of its next waypoint? The nearer p_interval (the numbers
// between the two waypoints) is to 128, a chunk, the wider the range: up to 1.5 times. The
// function's name and those in the traces are the game's own.
// FUNCTION: SPEL 0x406e10
int check_for_new_target_waypoint(float p_range, int p_next_wp, const D3DVECTOR *pos, float p_interval)
{
    trace("START --> check_for_new_target_waypoint()\n");
    trace("p_range = %f, p_next_wp = %d, p_interval = %f.\n", p_range, p_next_wp, p_interval);
    D3DVECTOR wp = waypoints[p_next_wp].pos;
    D3DVECTOR d = wp - *pos;
    float l_delta = 128 - p_interval;
    trace("l_delta = %f.\n", l_delta);
    if (l_delta < 0)
        l_delta *= -1;
    trace("l_delta = %f.\n", l_delta);
    if (l_delta > 8)
        l_delta = 8;
    trace("l_delta = %f.\n", l_delta);
    float l_factor = (8 - l_delta) / 8;
    l_factor = 1 - l_factor * -0.5f;
    trace("l_factor = %f.\n", l_factor);
    p_range *= l_factor;
    trace("p_range = %f.\n", p_range);
    if (Magnitude(d) < p_interval * p_range) {
        trace("Switching to next waypoint.\n");
        return 1;
    }
    trace("FINISH -> check_for_new_target_waypoint()\n");
    return 0;
}

// The yaw rate that turns the car towards a waypoint: the behaviour's gain times the sine of
// the angle (discoveries "The yaw rate +0x7c"). The name is ours.
// FUNCTION: SPEL 0x406fd0
float yaw_rate_to(int object, int waypoint, int ai)
{
    int behaviour = ai_instances[ai].behaviour;
    int o = vehicles[object].d3d;
    D3DVECTOR wp = waypoints[waypoint].pos;
    D3DVECTOR pos = d3d_objects[o].pos;
    D3DVECTOR d = wp - pos;
    D3DVECTOR f;
    f = matrix_row2(d3d_objects[o].matrix);
    d = d / Magnitude(d);
    f = f / Magnitude(f);
    return (d.z * f.x - d.x * f.z) * ai_behaviours[behaviour].turn;
}

// The change of the car's speed in this frame: towards its chosen speed, less in a corner (by
// the sine of the angle to p_target_wp). The names are the game's own.
// Not matching yet (79 instructions). The game builds d in a temporary and copies it.
// FUNCTION: SPEL 0x407140
float calc_speed(int p_target_wp, int p_ai_index, int p_object)
{
    trace("\nSTART --> calc_speed()\n");
    trace("p_object = %d, p_target_wp = %d, p_ai_index = %d.\n", p_object, p_target_wp, p_ai_index);
    float l_current_speed = vehicles[p_object].speed;
    trace("l_current_speed = %f.\n", l_current_speed);
    int l_object3d = vehicles[p_object].d3d;
    trace("object3d index = %d.\n", l_object3d);
    int l_behavior = ai_instances[p_ai_index].behaviour;
    trace("behavior index = %d.\n", l_behavior);
    D3DVECTOR wp = waypoints[p_target_wp].pos;
    D3DVECTOR d = wp - d3d_objects[l_object3d].pos;
    D3DVECTOR nd = Normalize(d);
    D3DVECTOR f = Normalize(matrix_row2(d3d_objects[l_object3d].matrix));
    float l_cross = nd.z * f.x - nd.x * f.z;
    trace("cross product = %f.\n", l_cross);
    if (l_cross < 0)
        l_cross *= -1;
    trace("absolute cross product = %f.\n", l_cross);
    trace("Calculating desired speed:\n\tai_chosen_speed    = %f\n\tbh_brake_speed     = %f\n\tbh_preferred_speed = %f\n",
          ai_chosen_speed(p_ai_index), bh_brake_speed(l_behavior),
          bh_top_speed(l_behavior));
    float l_desired_speed = ai_chosen_speed(p_ai_index)
        - bh_brake_speed(l_behavior) * l_cross * ai_chosen_speed(p_ai_index)
            / bh_top_speed(l_behavior);
    trace("desired speed = %f.\n", l_desired_speed);
    if (l_desired_speed > ai_max_speed_allowed(p_ai_index))
        l_desired_speed = ai_max_speed_allowed(p_ai_index);
    trace("After clipping against ai_max_speed_allowed -> l_desired_speed = %f.\n", l_desired_speed);
    float l_new_speed;
    if (l_desired_speed != l_current_speed) {
        trace("Not equal to l_current_speed.\n");
        if (l_desired_speed > l_current_speed) {
            trace("Accelerating, acceleration = %f.\n", ai_behaviours[l_behavior].acceleration);
            l_new_speed = game_timer.get_dt() * ai_behaviours[l_behavior].acceleration + l_current_speed;
            trace("new speed = %f.\n", l_new_speed);
            trace("Checking against top speed %f.\n", bh_top_speed(l_behavior));
            if (l_new_speed > ai_skill(p_ai_index) * bh_top_speed(l_behavior)) {
                trace("Setting speed to top-speed.\n");
                l_new_speed = ai_skill(p_ai_index) * bh_top_speed(l_behavior);
            }
        } else if (l_desired_speed > 0) {
            trace("Braking, deceleration = %f.\n", ai_behaviours[l_behavior].deceleration);
            l_new_speed = l_current_speed - game_timer.get_dt() * ai_behaviours[l_behavior].deceleration;
            if (l_new_speed < 0) {
                trace("Speed set to zero.\n");
                l_new_speed = 0;
            }
        } else
            l_new_speed = l_desired_speed;
    } else
        l_new_speed = l_desired_speed;
    float l_return = l_new_speed - l_current_speed;
    trace("l_new_speed = %f, l_current_speed = %f.\nReturn-value = %f.\n", l_new_speed, l_current_speed, l_return);
    trace("FINISH -> calc_speed()\n");
    return l_return;
}

// The waypoint after wp; at the end of a lane one beside it, else wp itself. It never writes
// *lane_modifier (its caller calls it that). The name is ours.
// FUNCTION: SPEL 0x4075f0
int following_waypoint(int wp, int *lane_modifier)
{
    int side = (int)game_timer.get_dt();
    if (waypoints[wp].next != -1)
        return waypoints[wp].next;
    if (side % 2) {
        if (waypoints[wp].lane_up != -1)
            return waypoints[wp].lane_up;
        if (waypoints[wp].lane_down != -1)
            return waypoints[wp].lane_down;
        return wp;
    }
    if (waypoints[wp].lane_down != -1)
        return waypoints[wp].lane_down;
    if (waypoints[wp].lane_up != -1)
        return waypoints[wp].lane_up;
    return wp;
}

// Is chunk a past chunk b, the short way round? The name is ours.
// FUNCTION: SPEL 0x407660
int chunk_after(int a, int b)
{
    int n = chunk_count;
    if (a > b && a - b < n / 2)
        return 1;
    if (a < b && b - a > n / 2)
        return 1;
    return 0;
}

// The waypoint n steps on. handle_basic_ai does not match with the loop written out in it; the name is ours.
inline int waypoint_ahead(int from, int n, int *mod)
{
    for (; n > 0; n--)
        from = following_waypoint(from, mod);
    return from;
}

// Drives a traffic car for one frame (discoveries "Traffic driving: handle_basic_ai"). The
// names are the game's own.
// FUNCTION: SPEL 0x4076b0
int handle_basic_ai(int p_object)
{
    trace("\nSTART --> handle_basic_ai()\n");
    trace("Object index = %d.\n", p_object);
    int l_ai_index = vehicles[p_object].ai;
    int l_chunk = vehicles[p_object].chunk;
    int l_behavior = ai_instances[l_ai_index].behaviour;
    trace("AI - index = %d.\n", l_ai_index);
    if (l_chunk != ai_instances[l_ai_index].chunk) {
        if (chunk_after(l_chunk, ai_instances[l_ai_index].chunk))
            ai_instances[l_ai_index].progress += chunk_distance(l_chunk, ai_instances[l_ai_index].chunk);
        else
            ai_instances[l_ai_index].progress -= chunk_distance(l_chunk, ai_instances[l_ai_index].chunk);
    }
    ai_instances[l_ai_index].chunk = l_chunk;
    if (chunks[l_chunk].trigger[0] == 44 || chunks[l_chunk].trigger[1] == 44) {
        trace("Chunk %d, EINDE_WEG trigger, turning off object %d.\n", l_chunk, p_object);
        return 1;
    }
    if (!vehicles[p_object].on)
        fatal_error("SANITY CHECK ENTERING handle_basic_ai()\n\tCar (object %d) is off.\n", p_object);
    if (!vehicles[p_object].visible && (l_behavior < 7 || l_behavior > 13))
        fatal_error("SANITY CHECK ENTERING handle_basic_ai()\n\tCar (object %d) is invisible.\n\tai = %d. behavior = %d.\n\tvisible = %d. on = %d.\n", p_object, l_ai_index, l_behavior, vehicles[p_object].visible, vehicles[p_object].on);
    int l_waypoint = ai_instances[l_ai_index].waypoint;
    trace("Current waypoint (ai) = %d.\n", l_waypoint);
    int l_next = following_waypoint(l_waypoint, 0);
    trace("Next waypoint = %d.\n", l_next);
    int l_lane_modifier = 0;
    int l_target = waypoint_ahead(l_waypoint, ai_behaviours[l_behavior].look_ahead, &l_lane_modifier);
    trace("###\nai_chosen_lane(l_ai_index) = %d, l_lane_modifier = %d.\n###\n", ai_instances[l_ai_index].lane, l_lane_modifier);
    ai_instances[l_ai_index].lane += l_lane_modifier;
    trace("Target waypoint = %d.\n", l_target);
    if (l_next != -1 && l_target != -1) {
        if (vehicles[p_object].speed > bh_top_speed(l_behavior) * 4)
            vehicles[p_object].speed = bh_top_speed(l_behavior);
        vehicles[p_object].lateral = 0;
        vehicles[p_object].f70 = 0;
        float l_speed = calc_speed(l_target, l_ai_index, p_object);
        vehicles[p_object].speed += l_speed;
        if (vehicles[p_object].speed > bh_top_speed(l_behavior) * 4)
            vehicles[p_object].speed = bh_top_speed(l_behavior);
        vehicles[p_object].yaw_rate = yaw_rate_to(p_object, l_next, l_ai_index);
        if (vehicles[p_object].speed < 1.5f || (p_object == player_object && game_mode == 7))
            vehicles[p_object].yaw_rate = 0;
        D3DVECTOR next = waypoints[l_next].pos;
        D3DVECTOR current = waypoints[ai_instances[l_ai_index].waypoint].pos;
        float l_interval = (Magnitude(current - next));
        if (check_for_new_target_waypoint(bh_range(l_behavior), l_next,
                                          &d3d_objects[vehicles[p_object].d3d].pos, l_interval) == 1) {
            ai_instances[l_ai_index].waypoint = l_next;
            ai_instances[l_ai_index].next_waypoint = following_waypoint(ai_instances[l_ai_index].next_waypoint, 0);
        }
    } else {
        trace("End of road: quiting\n");
        trace("Braking, deceleration = %f.\n", ai_behaviours[l_behavior].deceleration);
        vehicles[p_object].lateral = 0;
        vehicles[p_object].f70 = 0;
        float l_deceleration = ai_behaviours[l_behavior].deceleration;
        vehicles[p_object].speed -= l_deceleration;
        if (vehicles[p_object].speed < 0) {
            trace("Speed set to zero.\n");
            vehicles[p_object].speed = 0;
        }
    }
    trace("FINISH -> handle_basic_ai()\n");
    return 1;
}

// The lanes of the road by a lane trigger: 18..21 on carriageway 1, 40..43 on 0. An inline
// function: ai_trigger reads its trigger argument again for the second switch. The name is ours.
inline void ai_lane_trigger(int ai, int side, int trigger)
{
    if (side == 1) {
        switch (trigger) {
        case 18:
            trace("\n1-baans\n");
            ai_instances[ai].lanes = 1;
            break;
        case 19:
            trace("\n2-baans\n");
            ai_instances[ai].lanes = 2;
            break;
        case 20:
            trace("\n3-baans\n");
            ai_instances[ai].lanes = 3;
            break;
        case 21:
            trace("\n4-baans\n");
            ai_instances[ai].lanes = 4;
            break;
        }
    }
    if (side == 0) {
        switch (trigger) {
        case 40:
            trace("\n1-baans\n");
            ai_instances[ai].lanes = 1;
            break;
        case 41:
            trace("\n2-baans\n");
            ai_instances[ai].lanes = 2;
            break;
        case 42:
            trace("\n3-baans\n");
            ai_instances[ai].lanes = 3;
            break;
        case 43:
            trace("\n4-baans\n");
            ai_instances[ai].lanes = 4;
            break;
        }
    }
}

// The game calls ai_trigger out of line from its two callers, where VC 5.0 /Ob2 inlines it now that
// its second half is a function of its own. As in ai_lane.cpp, automatic inlining is off for it;
// whether the original did it this way is not known.
#pragma auto_inline(off)

// Reads a trigger for an AI: 4, 5, 6 limit its speed to 60, 80, 120 km/h, 8 lifts the limit and
// 10 stops it; 18..21 (on carriageway 1) and 40..43 (on 0) give the road's lanes. The name is
// ours.
// FUNCTION: SPEL 0x407ba0
void ai_trigger(int ai, int side, int trigger)
{
    switch (trigger) {
    case 4:
        ai_instances[ai].max_speed = 16.67f;
        break;
    case 5:
        ai_instances[ai].max_speed = 22.22f;
        break;
    case 6:
        ai_instances[ai].max_speed = 33.33f;
        break;
    case 8:
        ai_instances[ai].max_speed = 500;
        break;
    case 10:
        if (!ignore_stop) {
            ai_instances[ai].max_speed = 0;
            ai_instances[ai].state = 1;
        }
        break;
    }
    ai_lane_trigger(ai, side, trigger);
}

#pragma auto_inline(on)

// The same for the lanes alone, and only down. The name is ours.
// FUNCTION: SPEL 0x407de0
void ai_trigger_fewer_lanes(int ai, int side, int trigger)
{
    if (side == 1) {
        switch (trigger) {
        case 18:
            trace("\n1-baans\n");
            if (ai_instances[ai].lanes > 1)
                ai_instances[ai].lanes = 1;
            break;
        case 19:
            trace("\n2-baans\n");
            if (ai_instances[ai].lanes > 2)
                ai_instances[ai].lanes = 2;
            break;
        case 20:
            trace("\n3-baans\n");
            if (ai_instances[ai].lanes > 3)
                ai_instances[ai].lanes = 3;
            break;
        case 21:
            trace("\n4-baans\n");
            if (ai_instances[ai].lanes > 4)
                ai_instances[ai].lanes = 4;
            break;
        }
    }
    if (side == 0) {
        switch (trigger) {
        case 40:
            trace("\n1-baans\n");
            if (ai_instances[ai].lanes > 1)
                ai_instances[ai].lanes = 1;
            break;
        case 41:
            trace("\n2-baans\n");
            if (ai_instances[ai].lanes > 2)
                ai_instances[ai].lanes = 2;
            break;
        case 42:
            trace("\n3-baans\n");
            if (ai_instances[ai].lanes > 3)
                ai_instances[ai].lanes = 3;
            break;
        case 43:
            trace("\n4-baans\n");
            if (ai_instances[ai].lanes > 4)
                ai_instances[ai].lanes = 4;
            break;
        }
    }
}

// Reads the triggers of the chunk and the waypoint a traffic car is on. The name is ours.
// FUNCTION: SPEL 0x407fc0
void ai_read_triggers(int object)
{
    int ai = vehicles[object].ai;
    ai_trigger(ai, vehicles[object].side, chunks[vehicles[object].chunk].trigger[0]);
    ai_trigger(ai, vehicles[object].side, chunks[vehicles[object].chunk].trigger[1]);
    ai_trigger(ai, vehicles[object].side, waypoints[vehicles[object].waypoint].trigger);
    trace("Current ai_state = %d. Max speed allowed = %f.\n", ai_instances[ai].state, ai_max_speed_allowed(ai));
}

// How often BACKTRACK_SPEED_TRIGGER found no lane trigger.
// GLOBAL: SPEL 0x4a5bd0
int no_lane_trigger;

// The last speed and lane triggers behind an object, chunk by chunk back to the start of the
// road; the defaults are "no limit" and two lanes. The names are the game's own.
// Not matching yet: 22 instructions use other registers, from the "Side" trace on.
// FUNCTION: SPEL 0x408080
void backtrack_speed_trigger(int p_object, int *p_speed_trigger, int *p_lane_trigger)
{
    trace("\nBACKTRACK_SPEED_TRIGGER\n");
    *p_speed_trigger = 0;
    *p_lane_trigger = 0;
    int l_chunk = vehicles[p_object].chunk;
    trace("Chunk = %d.\n", l_chunk);
    trace("Side = %d.\n", vehicles[p_object].side);
    int l_step = -1;
    if (reversed)
        l_step = 1;
    trace("Side is right.\n");
    trace("Starting loop...\n");
    trace("Checking chunk %d.\n", l_chunk);
    while (l_chunk <= chunk_count - 1 && l_chunk >= 0) {
        for (int i = 0; i < 2; i++) {
            trace("Checking trigger %d.\n", i);
            int l_trigger = chunks[l_chunk].trigger[i];
            switch (l_trigger) {
            case 4:
            case 5:
            case 6:
            case 8:
                trace("Speed trigger found: %d.\n", l_trigger);
                trace("*p_speed_trigger = %d.\n", *p_speed_trigger);
                trace("NO_TRIGGER = %d.\n", 0);
                if (*p_speed_trigger == 0) {
                    trace("Speed trigger not yet set.\n");
                    *p_speed_trigger = l_trigger;
                    if (*p_lane_trigger != 0) {
                        goto found;
                    }
                }
                break;
            case 18:
            case 19:
            case 20:
            case 21:
                if (vehicles[p_object].side == 1) {
                    trace("Lane trigger found: %d.\n", l_trigger);
                    trace("*p_lane_trigger = %d.\n", *p_lane_trigger);
                    trace("NO_TRIGGER = %d.\n", 0);
                    if (*p_lane_trigger == 0) {
                        trace("Lane trigger not set yet.\n");
                        *p_lane_trigger = l_trigger;
                        if (*p_speed_trigger != 0) {
                            goto found;
                        }
                    }
                }
                break;
            case 40:
            case 41:
            case 42:
            case 43:
                if (vehicles[p_object].side == 0) {
                    trace("Lane trigger found: %d.\n", l_trigger);
                    trace("*p_lane_trigger = %d.\n", *p_lane_trigger);
                    trace("NO_TRIGGER = %d.\n", 0);
                    if (*p_lane_trigger == 0) {
                        trace("Lane trigger not set yet.\n");
                        *p_lane_trigger = l_trigger;
                        if (*p_speed_trigger != 0) {
                            goto found;
                        }
                    }
                }
                break;
            }
        }
        l_chunk += l_step;
        trace("Checking chunk %d.\n", l_chunk);
    }
    trace("Illegal chunk, returning defaults...\n");
    if (*p_speed_trigger == 0)
        *p_speed_trigger = 8;
    if (*p_lane_trigger == 0) {
        trace("(%04d) No lane trigger found.\n", no_lane_trigger++);
        if (vehicles[p_object].side == 1)
            *p_lane_trigger = 19;
        if (vehicles[p_object].side == 0)
            *p_lane_trigger = 41;
    }
    return;
found:
    trace("All triggers found, returning.\n");
}

// Slows a car down after a collision, by 5% each time. The name is ours.
// FUNCTION: SPEL 0x4083d0
void ai_collision(int object)
{
    trace("FRAME: %06d.\n", frame);
    trace("Handling collision for object %d.\n", object);
    trace("Object speed: (%f,%f,%f).\n", vehicles[object].lateral, vehicles[object].f70, vehicles[object].speed);
    vehicles[object].lateral *= 0.95f;
    vehicles[object].f70 *= 0.95f;
    vehicles[object].speed *= 0.95f;
    trace("After handling:\n");
    trace("Object speed: (%f,%f,%f).\n", vehicles[object].lateral, vehicles[object].f70, vehicles[object].speed);
}

// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// FUNCTION: SPEL 0x4034a0
int ai_start_chase(int object, int target);
// FUNCTION: SPEL 0x411650
void racer_finished(int object);

// What a trigger on the road does to a record: 14 is the finish, 15 lets it count again, the others
// are speed limits.
// FUNCTION: SPEL 0x4088f0
void ai_handle_trigger(int rec, int trigger)
{
    switch (trigger) {
    case 14:
        if (!tracks[etappe].city) {
            racer_slots[rec].finished = 1;
            racer_finished(ai_records[rec].object);
            ai_records[rec].state = 9;
        } else if (ai_records[rec].finish_flags == 15) {
            ai_records[rec].laps++;
            ai_records[rec].finish_flags = 14;
            if (ai_records[rec].laps >= nr_laps) {
                racer_slots[rec].finished = 1;
                racer_finished(ai_records[rec].object);
                ai_records[rec].state = 9;
            }
        }
        break;
    case 15:
        ai_records[rec].finish_flags = 15;
        break;
    case 4:
        ai_records[rec].cop_speed_limit = 12.5f;
        break;
    case 5:
        ai_records[rec].cop_speed_limit = 17.5f;
        break;
    case 6:
        ai_records[rec].cop_speed_limit = 25.0f;
        break;
    case 8:
        ai_records[rec].cop_speed_limit = 30.0f;
        break;
    }
}

// A cop with a speed trap: it goes after a racer or the player who passes too fast.
// FUNCTION: SPEL 0x409060
void ai_check_speed(int object)
{
    int i;
    int chunk = vehicles[object].chunk;
    for (i = 3; i < 15; i++)
        if (ai_records[i].object == object)
            return;
    for (i = 0; i < 3; i++)
        if (chunk == vehicles[ai_records[i].object].chunk && ai_records[i].cop_speed_limit <= vehicles[ai_records[i].object].speed) {
            ai_start_chase(object, ai_records[i].object);
            return;
        }
    if (chunk == player_chunk) {
        int speed, lane;
        backtrack_speed_trigger(object, &speed, &lane);
        if (speed) {
            switch (speed) {
            case 4:
                if (vehicles[player_object].speed > 12.5f)
                    ai_start_chase(object, player_object);
                break;
            case 5:
                if (vehicles[player_object].speed > 17.5f)
                    ai_start_chase(object, player_object);
                break;
            case 6:
                if (vehicles[player_object].speed > 25.0f)
                    ai_start_chase(object, player_object);
                break;
            case 8:
                if (vehicles[player_object].speed > 30.0f)
                    ai_start_chase(object, player_object);
                break;
            }
        }
    }
}
