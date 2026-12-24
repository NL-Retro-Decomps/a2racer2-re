// ai_lane.cpp: the lane choice of the computer cars (discoveries "Traffic lane choice and
// following"). The file is named by its asserts' __FILE__. The names in quotes in the traces
// (scan_lane, find_dead_end, find_obstacle_here, ...) are the game's own.
#include "spel.h"

// The game calls every function of this file out of line, even find_dead_end (151 bytes, one
// caller), which VC 5.0 /Ob2 otherwise inlines into scan_lane. Turning automatic inlining off
// for the file gives the game's calls; whether the original did it this way is not known.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x4040b0
void find_dead_end(t_lane_info *p_lane_info, int p_wp, int p_range);
// FUNCTION: SPEL 0x404150
void find_obstacle_here(t_lane_info *p_lane_info, int p_wp, int object, int own);
// FUNCTION: SPEL 0x404510
int is_ahead(int object, int other);
// FUNCTION: SPEL 0x404600
int find_obstacle(int *obstacle, float *range, int wp, int object);

// Fills one lane's t_lane_info: the dead end within p_range waypoints, the obstacle on this
// waypoint, the nearest one ahead (up to p_range, or to the dead end) and behind (up to 2).
// FUNCTION: SPEL 0x403f60
void scan_lane(t_lane_info *p_lane_info, int p_wp, int p_range, int object, int own)
{
    trace("scan_lane() -> calling 'find_dead_end'\n");
    find_dead_end(p_lane_info, p_wp, p_range);
    trace("Dead End = %d, Range = %d.\n", p_lane_info->m_dead_end, p_lane_info->m_dead_range);
    if (p_lane_info->m_dead_end == 0
        || (p_lane_info->m_dead_end == 1 && p_lane_info->m_dead_range > 0)) {
        trace("scan_lane() -> calling 'find_obstacle_here'\n");
        find_obstacle_here(p_lane_info, p_wp, object, own);
    }
    if (p_lane_info->m_dead_end == 0
        || (p_lane_info->m_dead_end == 1 && p_lane_info->m_dead_range > 1)) {
        trace("scan_lane() -> calling 'find_obstacle_front'\n");
        int l_wp = p_wp;
        int l_range = p_range;
        if (p_lane_info->m_front_obstacle == -1) {
            if (p_lane_info->m_dead_end == 1)
                l_range = p_lane_info->m_dead_range;
            while (l_range) {
                l_wp = waypoints.data[l_wp].next;
                if (l_wp == -1)
                    break;
                if (find_obstacle(&p_lane_info->m_front_obstacle, &p_lane_info->m_front_range,
                                  l_wp, object) == 1)
                    break;
                l_range--;
            }
        }
        trace("scan_lane() -> calling 'find_obstacle_rear'\n");
        l_wp = p_wp;
        int n = 2;
        if (p_lane_info->m_rear_obstacle == -1) {
            while (n) {
                l_wp = waypoints.data[l_wp].prev;
                if (l_wp == -1)
                    break;
                if (find_obstacle(&p_lane_info->m_rear_obstacle, &p_lane_info->m_rear_range,
                                  l_wp, object) == 1)
                    break;
                n--;
            }
        }
    }
}

// Follows the lane up to p_range waypoints (straight on, else lane - 1, else lane + 1):
// m_dead_end 1 and the distance when the links run out, else 0 and -1.
// FUNCTION: SPEL 0x4040b0
void find_dead_end(t_lane_info *p_lane_info, int p_wp, int p_range)
{
    int l_range = p_range;
    trace("find_dead_end(p_lane_info = %08X, p_wp = %d, p_range = %d)\n", p_lane_info, p_wp,
          p_range);
    while (l_range) {
        trace("Checking l_wp = %d.\n", p_wp);
        if (p_wp == -1) {
            p_lane_info->m_dead_end = 1;
            p_lane_info->m_dead_range = p_range - l_range;
            return;
        }
        if (waypoints.data[p_wp].next != -1)
            p_wp = waypoints.data[p_wp].next;
        else if (waypoints.data[p_wp].lane_down != -1)
            p_wp = waypoints.data[p_wp].lane_down;
        else
            p_wp = waypoints.data[p_wp].lane_up;
        if (p_wp != -1)
            l_range--;
    }
    p_lane_info->m_dead_end = 0;
    p_lane_info->m_dead_range = -1;
}

// The nearest car ahead of `object` and the nearest behind among the others on waypoint p_wp,
// into m_front_obstacle/m_front_range and m_rear_obstacle/m_rear_range (-1 and 3.4e38 when
// none). `own` is 1 for the lane `object` is in, where it must itself be on the waypoint.
// The comparison uses the distance of the previous candidate (l_range is set only after
// it, and starts uninitialised): the game's code, kept as it is.
// FUNCTION: SPEL 0x404150
void find_obstacle_here(t_lane_info *p_lane_info, int p_wp, int object, int own)
{
    int l_front, l_rear;
    float l_front_range, l_rear_range;
    float l_range;
    l_rear = l_front = -1;
    l_rear_range = l_front_range = 3.4e38f;
    Waypoint *w = &waypoints.data[p_wp];
    int n = w->obstacle_count;
    if (own == 1) {
        switch (n) {
        case 0:
#line 572
            fatal_error("%s(%d): Zero obstacles in my waypoint is impossible!\n", __FILE__, __LINE__);
            break;
        case 1:
            if (object != w->obstacle(0))
#line 580
                fatal_error("%s(%d): Obstacle found in my waypoint,\nbut it isn't me!\n", __FILE__, __LINE__);
            break;
        default: {
            D3DVECTOR p = d3d_objects.data[vehicles.data[object].d3d].pos;
            for (int i = 0; i < n; i++) {
                int o = waypoints.data[p_wp].obstacle(i);
                if (o != object) {
                    if (is_ahead(o, object) == 1) {
                        if (l_range < l_front_range) {
                            l_front = o;
                            l_range = Magnitude(d3d_objects.data[vehicles.data[o].d3d].pos - p);
                            l_front_range = l_range;
                        }
                    } else {
                        if (l_range < l_rear_range) {
                            l_rear = o;
                            l_range = Magnitude(d3d_objects.data[vehicles.data[o].d3d].pos - p);
                            l_rear_range = l_range;
                        }
                    }
                }
            }
        }
        }
    } else {
        D3DVECTOR p = d3d_objects.data[vehicles.data[object].d3d].pos;
        for (int i = 0; i < n; i++) {
            int o = waypoints.data[p_wp].obstacle(i);
            if (o == object)
#line 651
                fatal_error("%s(%d): Found myself (object %d) in other lane!\n", __FILE__, __LINE__, object);
            if (is_ahead(o, object) == 1) {
                if (l_range < l_front_range) {
                    l_front = o;
                    l_range = Magnitude(d3d_objects.data[vehicles.data[o].d3d].pos - p);
                    l_front_range = l_range;
                }
            } else {
                if (l_range < l_rear_range) {
                    l_rear = o;
                    l_range = Magnitude(d3d_objects.data[vehicles.data[o].d3d].pos - p);
                    l_rear_range = l_range;
                }
            }
        }
    }
    p_lane_info->m_front_obstacle = l_front;
    p_lane_info->m_front_range = l_front_range;
    p_lane_info->m_rear_obstacle = l_rear;
    p_lane_info->m_rear_range = l_rear_range;
}

// 1 when `object` is level with or ahead of `other`: its offset from `other`, in x and z,
// along `other`'s forward vector is not negative. find_obstacle_here sorts the cars beside
// a waypoint with it.
// FUNCTION: SPEL 0x404510
int is_ahead(int object, int other)
{
    D3DVECTOR pos = d3d_objects.data[vehicles.data[other].d3d].pos;
    D3DVECTOR dir;
    dir = matrix_row2(d3d_objects.data[vehicles.data[other].d3d].matrix);
    D3DVECTOR p = d3d_objects.data[vehicles.data[object].d3d].pos;
    D3DVECTOR d = p - pos;
    if (d.x * dir.x + d.z * dir.z >= 0)
        return 1;
    return 0;
}

// The nearest object on waypoint wp to `object` (straight-line distance): its index into
// *obstacle (-1 none) and its distance into *range (3.4e38 none). 1 when there is one.
// FUNCTION: SPEL 0x404600
int find_obstacle(int *obstacle, float *range, int wp, int object)
{
    float best_range = 3.4e38f;
    int best = -1;
    D3DVECTOR p = d3d_objects.data[vehicles.data[object].d3d].pos;
    int n = waypoints.data[wp].obstacle_count;
    for (int i = 0; i < n; i++) {
        int o = waypoints.data[wp].obstacle(i);
        float d = Magnitude(d3d_objects.data[vehicles.data[o].d3d].pos - p);
        if (d < best_range) {
            best_range = d;
            best = o;
        }
    }
    *obstacle = best;
    *range = best_range;
    return best != -1;
}

// Rates a scanned lane for `object`. m_front_status: 0 free, 1 the car ahead is faster, 2 it is
// slower, 3 a dead end further on, 4 a dead end within 2 waypoints, 5 the car ahead faces the
// other way (*oncoming = 1). m_rear_status: 0 none or oncoming, 1 the car behind is slower,
// 2 it is faster. The codes are those of the 'Lane is free/faster/slower/brake/stop/ghost'
// traces; the function's name is jaenster/a2racer2-decomp's, inferred there.
// FUNCTION: SPEL 0x404720
void calc_lane_status(t_lane_info *p_lane_info, int object, int *oncoming)
{
    D3DVECTOR dir, other;
    *oncoming = 0;
    if (p_lane_info->m_front_obstacle != -1) {
        dir = matrix_row2(d3d_objects.data[vehicles.data[object].d3d].matrix);
        other = matrix_row2(
            d3d_objects.data[vehicles.data[p_lane_info->m_front_obstacle].d3d].matrix);
        if (other.x * dir.x + other.z * dir.z >= 0) {
            if (vehicles.data[p_lane_info->m_front_obstacle].speed
                > vehicles.data[object].speed)
                p_lane_info->m_front_status = 1;
            else
                p_lane_info->m_front_status = 2;
        } else {
            p_lane_info->m_front_status = 5;
            *oncoming = 1;
        }
    } else if (p_lane_info->m_dead_end == 1) {
        if (p_lane_info->m_dead_range < 2)
            p_lane_info->m_front_status = 4;
        else
            p_lane_info->m_front_status = 3;
    } else {
        p_lane_info->m_front_status = 0;
    }
    if (p_lane_info->m_rear_obstacle != -1) {
        dir = matrix_row2(d3d_objects.data[vehicles.data[object].d3d].matrix);
        other = matrix_row2(
            d3d_objects.data[vehicles.data[p_lane_info->m_rear_obstacle].d3d].matrix);
        if (other.x * dir.x + other.z * dir.z >= 0) {
            if (vehicles.data[p_lane_info->m_rear_obstacle].speed
                > vehicles.data[object].speed)
                p_lane_info->m_rear_status = 2;
            else
                p_lane_info->m_rear_status = 1;
        } else {
            p_lane_info->m_rear_status = 0;
        }
    } else {
        p_lane_info->m_rear_status = 0;
    }
}

// The distance a car ahead in another lane must have before an AI moves there. The name is ours.
inline float bh_f24(int p_behavior)
{
    return ai_behaviours.data[p_behavior].f24;
}

// The same for a car behind.
inline float bh_f1c(int p_behavior)
{
    return ai_behaviours.data[p_behavior].f1c;
}

// A traffic car's lane choice (lane 0 is the fastest, lanes - 1 the slowest). In an illegal
// lane it moves left when that lane allows; in the slowest lane it stays while that lane is
// free or faster, else looks left; elsewhere it looks left when its own lane is blocked and
// then right. A lane allows a move when nobody is close behind (f1c) and, with a car ahead,
// that car is far enough (f24). The name is the game's own (its trace).
// FUNCTION: SPEL 0x404960
int pick_lane(int object, int lanes, T_ARRAY<t_lane_info> *p_lane_info, int lane, int illegal)
{
    trace("PICK_LANE() -->START\n");
    int ai = vehicles.data[object].ai;
    int behaviour = ai_instances.data[ai].behaviour;
    trace("Object %d, AI %d, behavior %d.\n", object, ai, behaviour);
    if (illegal == 1) {
        trace("In illegal lane...\n");
        switch (p_lane_info->data[lane - 1].m_front_status) {
        case 1:
            trace("Lane is faster.\n");
            if (p_lane_info->data[lane - 1].m_front_range < bh_f24(behaviour))
                return lane;
        case 0:
            trace("Lane is free.\n");
            if (p_lane_info->data[lane - 1].m_rear_status == 0)
                return lane - 1;
            if (ai_behaviours.data[behaviour].f1c < p_lane_info->data[lane - 1].m_rear_range)
                return lane - 1;
            return lane;
        case 2:
            trace("Lane is slower.\n");
            if (p_lane_info->data[lane - 1].m_front_range < bh_f24(behaviour))
                return lane;
            if (p_lane_info->data[lane - 1].m_rear_status == 0)
                return lane - 1;
            if (p_lane_info->data[lane - 1].m_rear_range > bh_f1c(behaviour))
                return lane - 1;
            return lane;
        case 3:
            trace("Lane is brake.\n");
            if (p_lane_info->data[lane].m_front_status < 3)
                return lane - 1;
            return lane;
        case 4:
            trace("Lane is stop.\n");
            if (p_lane_info->data[lane].m_front_status < 4)
                return lane - 1;
            return lane;
        case 5:
            trace("Lane is ghost.\n");
            if (p_lane_info->data[lane].m_front_status == 5)
                return lane - 2;
            return lane;
        }
    }
    if (lane == lanes - 1) {
        trace("Not in illegal lane -> in slowest lane.\n");
        switch (p_lane_info->data[lane].m_front_status) {
        case 0:
            trace("Lane is free, staying.\n");
        case 1:
            trace("Lane is faster, staying.\n");
            return lane;
        case 2: {
            trace("Lane is slower, checking.\n");
            if (lane == 0)
                return 0;
            float speed = vehicles.data[p_lane_info->data[lane].m_front_obstacle].speed;
            switch (p_lane_info->data[lane - 1].m_front_status) {
            case 1:
                if (ai_behaviours.data[behaviour].f24 > p_lane_info->data[lane - 1].m_front_range)
                    return lane;
            case 0:
                if (p_lane_info->data[lane - 1].m_rear_status == 0)
                    return lane - 1;
                if (ai_behaviours.data[behaviour].f1c < p_lane_info->data[lane - 1].m_rear_range)
                    return lane - 1;
                return lane;
            case 2:
                if (vehicles.data[p_lane_info->data[lane - 1].m_front_obstacle].speed <= speed)
                    return lane;
                if (ai_behaviours.data[behaviour].f24 > p_lane_info->data[lane - 1].m_front_range)
                    return lane;
                if (p_lane_info->data[lane - 1].m_rear_status == 0)
                    return lane - 1;
                if (p_lane_info->data[lane - 1].m_rear_range > bh_f1c(behaviour))
                    return lane - 1;
                return lane;
            case 3:
            case 4:
            case 5:
                return lane;
            }
            break;
        }
        case 3:
        case 4:
        case 5:
            trace("Lane is brake, stop or ghost, switching left.\n");
            if (lane == 0)
                return 0;
            switch (p_lane_info->data[lane - 1].m_front_status) {
            case 1:
                if (ai_behaviours.data[behaviour].f24 > p_lane_info->data[lane - 1].m_front_range)
                    return lane;
            case 0:
                if (p_lane_info->data[lane - 1].m_rear_status == 0)
                    return lane - 1;
                if (ai_behaviours.data[behaviour].f1c < p_lane_info->data[lane - 1].m_rear_range)
                    return lane - 1;
                return lane;
            case 2:
                if (ai_behaviours.data[behaviour].f24 > p_lane_info->data[lane - 1].m_front_range)
                    return lane;
                if (p_lane_info->data[lane - 1].m_rear_status == 0)
                    return lane - 1;
                if (p_lane_info->data[lane - 1].m_rear_range > bh_f1c(behaviour))
                    return lane - 1;
                return lane;
            case 3:
            case 4:
            case 5:
                return lane;
            }
            break;
        }
    } else {
        int l_lane;
        switch (p_lane_info->data[lane].m_front_status) {
        case 2:
        case 3:
        case 4:
        case 5:
            l_lane = lane - 1;
            if (l_lane >= 0) {
                switch (p_lane_info->data[lane - 1].m_front_status) {
                case 1:
                    if (ai_behaviours.data[behaviour].f24
                        > p_lane_info->data[lane - 1].m_front_range)
                        break;
                case 0:
                    if (p_lane_info->data[lane - 1].m_rear_status == 0)
                        return l_lane;
                    if (ai_behaviours.data[behaviour].f1c
                        < p_lane_info->data[lane - 1].m_rear_range)
                        return l_lane;
                    break;
                }
            }
        case 0:
        case 1:
            l_lane = lane + 1;
            if (l_lane >= lanes)
#line 1267
                fatal_error("SANITY_CHECK:\n%s(%d): Lanes fucked up!\n", __FILE__, __LINE__);
            switch (p_lane_info->data[lane + 1].m_front_status) {
            case 1:
                if (ai_behaviours.data[behaviour].f24 > p_lane_info->data[lane + 1].m_front_range)
                    return lane;
            case 0:
                if (p_lane_info->data[lane + 1].m_rear_status == 0)
                    return l_lane;
                if (ai_behaviours.data[behaviour].f1c < p_lane_info->data[lane + 1].m_rear_range)
                    return l_lane;
                return lane;
            case 2:
            case 3:
            case 4:
            case 5:
                return lane;
            }
            break;
        }
    }
    trace("STAYING -> END.\n");
    return lane;
}

// A racer's lane choice. The candidates are the lanes with nobody behind, or a car behind
// further than its behaviour's f1c; of those the lanes free ahead, or with a car ahead
// (status 1 or 2) further than f24. Among them it picks as cop_lane does, from the last
// candidate; with none it keeps `lane`. The name is the game's own (its trace).
// FUNCTION: SPEL 0x404ee0
int race_lane(int object, int lanes, T_ARRAY<t_lane_info> *p_lane_info, int lane)
{
    trace("ENTERING race_lane().\n");
    int behaviour = ai_instances.data[vehicles.data[object].ai].behaviour;
    if (lanes < 1)
        fatal_error("No LANES!!!");
    float *value = new float[lanes];
    float *range = new float[lanes];
    float *rear_value = new float[lanes];
    float *rear_range = new float[lanes];
    int *candidates = new int[lanes];
    trace("%d lanes.\n", lanes);
    int i;
    for (i = 0; i < lanes; i++) {
        value[i] = (float)p_lane_info->data[i].m_front_status;
        range[i] = p_lane_info->data[i].m_front_range;
        trace("Lane %d, value = %d.\n", i, value[i]);
    }
    for (i = 0; i < lanes; i++) {
        rear_value[i] = (float)p_lane_info->data[i].m_rear_status;
        rear_range[i] = p_lane_info->data[i].m_rear_range;
        trace("Lane %d, value = %d.\n", i, rear_value[i]);
    }
    int n = 0;
    for (i = 0; i < lanes; i++) {
        if (rear_value[i] == 0)
            candidates[n++] = i;
        if (rear_value[i] > 0 && ai_behaviours.data[behaviour].f1c < rear_range[i])
            candidates[n++] = i;
    }
    int m = 0;
    for (i = 0; i < n; i++) {
        int c = candidates[i];
        if (value[c] == 0)
            candidates[m++] = c;
        if (value[c] > 0 && value[c] < 3 && ai_behaviours.data[behaviour].f24 < range[c])
            candidates[m++] = c;
    }
    int l_lane;
    if (m == 0) {
        l_lane = lane;
    } else {
        l_lane = candidates[m - 1];
        for (i = 0; i < m - 1; i++) {
            int c = candidates[i];
            if (value[l_lane] == 1.0f || value[l_lane] == 2.0f)
                if (value[c] == value[l_lane] && range[c] > range[l_lane])
                    l_lane = c;
            if (value[c] < value[l_lane])
                l_lane = c;
        }
    }
    trace("Picked lane %d.\n", l_lane);
    delete value;
    delete range;
    delete rear_value;
    delete rear_range;
    delete candidates;
    return l_lane;
}

// The police car's lane choice: start from the suspect's lane when on the same carriageway
// (else the last lane), then take the lane with the lowest front status, and between lanes
// with a car ahead (status 1 or 2) of equal status the one with that car furthest away. The
// name is the game's own (its trace). "value = %d" prints a float: the game's.
// FUNCTION: SPEL 0x4051f0
int cop_lane(int object, int lanes, T_ARRAY<t_lane_info> *p_lane_info)
{
    int suspect = cop_states.data[ai_instances.data[vehicles.data[object].ai].cop].suspect;
    trace("ENTERING cop_lane().\n");
    if (lanes < 1)
        fatal_error("No LANES!!!");
    float *value = new float[lanes];
    float *range = new float[lanes];
    trace("%d lanes.\n", lanes);
    int i;
    for (i = 0; i < lanes; i++) {
        value[i] = (float)p_lane_info->data[i].m_front_status;
        range[i] = p_lane_info->data[i].m_front_range;
        trace("Lane %d, value = %d.\n", i, value[i]);
    }
    int side, lane;
    waypoint_side(vehicles.data[suspect].chunk, vehicles.data[suspect].waypoint, &side, &lane);
    int l_lane;
    if (side == vehicles.data[object].side)
        l_lane = rceng_get_valid_lane(vehicles.data[object].chunk, vehicles.data[object].side,
                                      lane);
    else
        l_lane = lanes - 1;
    for (i = 0; i < lanes - 1; i++) {
        if (value[l_lane] == 1.0f || value[l_lane] == 2.0f)
            if (value[i] == value[l_lane] && range[i] > range[l_lane])
                l_lane = i;
        if (value[i] < value[l_lane])
            l_lane = i;
    }
    trace("Picked lane %d.\n", l_lane);
    delete value;
    delete range;
    return l_lane;
}

// The breakdown truck's (ADAC) lane choice: cop_lane's, starting from the player's lane. The
// name is the game's own (its trace).
// FUNCTION: SPEL 0x4053f0
int adac_lane(int object, int lanes, T_ARRAY<t_lane_info> *p_lane_info)
{
    trace("ENTERING adac_lane().\n");
    if (lanes < 1)
        fatal_error("No LANES!!!");
    float *value = new float[lanes];
    float *range = new float[lanes];
    trace("%d lanes.\n", lanes);
    int i;
    for (i = 0; i < lanes; i++) {
        value[i] = (float)p_lane_info->data[i].m_front_status;
        range[i] = p_lane_info->data[i].m_front_range;
        trace("Lane %d, value = %d.\n", i, value[i]);
    }
    int side, lane;
    waypoint_side(vehicles.data[player_object].chunk, vehicles.data[player_object].waypoint,
                  &side, &lane);
    int l_lane;
    if (side == vehicles.data[object].side)
        l_lane = rceng_get_valid_lane(vehicles.data[object].chunk, vehicles.data[object].side,
                                      lane);
    else
        l_lane = lanes - 1;
    for (i = 0; i < lanes - 1; i++) {
        if (value[l_lane] == 1.0f || value[l_lane] == 2.0f)
            if (value[i] == value[l_lane] && range[i] > range[l_lane])
                l_lane = i;
        if (value[i] < value[l_lane])
            l_lane = i;
    }
    trace("Picked lane %d.\n", l_lane);
    delete value;
    delete range;
    return l_lane;
}

// The speed a computer car aims for in its lane, from the lane's front status: free, its
// behaviour's preferred speed; behind a car, 0.75 of that car's speed when closer than f20,
// the car's speed when closer than f24, else the preferred speed; braking, 0.75 of `speed`
// (at least 2); stopping, 2 (the trace says 0). The name is the game's own (its trace).
// FUNCTION: SPEL 0x4055c0
float adjust_speed(int object, t_lane_info *p_lane_status, float speed)
{
    trace("ADJUST_SPEED -> START.\n");
    int ai = vehicles.data[object].ai;
    int behaviour = ai_instances.data[ai].behaviour;
    trace("Object: %d, AI-INDEX: %d, Behavior: %d.\n", object, ai, behaviour);
    switch (p_lane_status->m_front_status) {
    case 0:
        trace("Lane is free.\n");
        return ai_behaviours.data[behaviour].preferred_speed;
    case 1:
        trace("Lane is faster.\n");
        if (ai_behaviours.data[behaviour].f20 > p_lane_status->m_front_range) {
            trace("Too close, braking a little.\n");
            trace("Object %d, current speed: %f.\n", object, speed);
            trace("p_lane_status.m_dead_end       = %d\np_lane_status.m_dead_range     = %d\n\n"
                  "p_lane_status.m_front_obstacle = %d\np_lane_status.m_front_range\t = %f\n"
                  "p_lane_status.m_front_status   = %d\n\np_lane_status.m_rear_obstacle  = %d\n"
                  "p_lane_status.m_rear_range\t = %f\np_lane_status.m_rear_status    = %d\n\n",
                  p_lane_status->m_dead_end, p_lane_status->m_dead_range,
                  p_lane_status->m_front_obstacle, p_lane_status->m_front_range,
                  p_lane_status->m_front_status, p_lane_status->m_rear_obstacle,
                  p_lane_status->m_rear_range, p_lane_status->m_rear_status);
            return vehicles.data[p_lane_status->m_front_obstacle].speed * 0.75f;
        }
        if (ai_behaviours.data[behaviour].f24 > (double)p_lane_status->m_front_range) {
            trace("Close, matching speed.\n");
            return vehicles.data[p_lane_status->m_front_obstacle].speed;
        }
        return ai_behaviours.data[behaviour].preferred_speed;
    case 2:
        trace("Lane is slower.\n");
        if (ai_behaviours.data[behaviour].f20 > p_lane_status->m_front_range) {
            trace("Too close...returning %f\n",
                  vehicles.data[p_lane_status->m_front_obstacle].speed * 0.75f);
            return vehicles.data[p_lane_status->m_front_obstacle].speed * 0.75f;
        }
        if (ai_behaviours.data[behaviour].f24 > (double)p_lane_status->m_front_range) {
            trace("Getting close...returning %f\n",
                  vehicles.data[p_lane_status->m_front_obstacle].speed);
            return vehicles.data[p_lane_status->m_front_obstacle].speed;
        }
        trace("Far away...returning %f.\n", ai_behaviours.data[behaviour].preferred_speed);
        return ai_behaviours.data[behaviour].preferred_speed;
    case 3:
        speed *= 0.75f;
        if (speed < 2.0f)
            speed = 2.0f;
        trace("Lane is brake, slowing down to %f.\n", speed);
        return speed;
    case 4:
        trace("Lane is stop, halting returning 0.\n");
        return 2.0f;
    }
    trace("ERROR! Returning %f.\n", ai_behaviours.data[behaviour].preferred_speed);
    return ai_behaviours.data[behaviour].preferred_speed;
}
