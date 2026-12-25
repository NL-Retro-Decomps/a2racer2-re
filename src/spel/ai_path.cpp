// ai_path.cpp: the new AI model's path search, state handlers and waypoint lane test.
// The file is named by its asserts' __FILE__.
#include "spel.h"

// One waypoint of ScanPath's path and which of its three links have been tried. The names are
// ours.
#pragma pack(push, 1)
struct PathNode {
    char tried[3];           // +0x00
    int waypoint;            // +0x03
};
#pragma pack(pop)

// Tries one link of a waypoint: where it leads, -1 when it was tried before, leads nowhere or
// has an obstacle on it. The name is ours.
inline int try_link(int mapper, int waypoint, int direction, char &tried)
{
    int next;
    if (tried) {
        next = -1;
    } else {
        next = mapper_link(mapper, waypoint, direction);
        tried = 1;
    }
    if (next >= 0)
        if (waypoint_obstacles(next, obstacle_list))
            next = -1;
    return next;
}

// Turns a vector by an angle. The name is ours.
inline void rotate(float y, float x, double a, float &rx, float &ry)
{
    rx = x * cos(a) - y * sin(a);
    ry = x * sin(a) + y * cos(a);
}

// The depth-first path search (discoveries, "ScanPath"). When every way is blocked it takes the
// first links there are; on a road with one waypoint on its second carriageway it then turns the
// near point by cos/sin of 1024.0, LIKELY meant as a quarter turn (4096 is a full one). Not
// matched yet: 2 of 435 instructions, the place of `found = 1` in the inner loop.
// FUNCTION: SPEL 0x409670
int ScanPath(int rec, int mapper, int depth, int waypoint, float *near_pt, float *far_pt)
{
    PathNode path[25];
    int n = 0;
    char found = 0;
    if (depth > 25)
        return -2;
    if (waypoint < 0)
        fatal_error("Illegal waypoint %d. Function ScanPath: %d", waypoint, 274);
    for (int i = 0; i < depth; i++) {
        path[i].tried[0] = 0;
        path[i].tried[1] = 0;
        path[i].tried[2] = 0;
        path[i].waypoint = -1;
    }
    int road_chunk = chunk_map[vehicles.data[ai_records[rec].object].chunk];
    int first, second, third;
    int chunk;
    int side0, side1;
    int next;
    while (n < depth) {
        path[n].waypoint = waypoint;
        if (rec < 15)
            chunk = vehicles.data[ai_records[rec].object].chunk;
        switch (ai_records[rec].state) {
        case 4: {
            int theirs = chunk_waypoint_index(vehicles.data[ai_records[rec].target].chunk,
                                              vehicles.data[ai_records[rec].target].waypoint);
            int ours = chunk_waypoint_index(chunk, vehicles.data[ai_records[rec].object].waypoint);
            if (theirs > ours) {
                first = 0;
                second = 1;
                third = 2;
            } else if (theirs < ours) {
                first = 2;
                second = 1;
                third = 0;
            } else {
                first = 1;
                second = 2;
                third = 0;
            }
            break;
        }
        case 0:
        case 3:
            first = 1;
            second = 2;
            third = 0;
            break;
        default:
            first = 1;
            second = 2;
            third = 0;
            break;
        }
        next = try_link(mapper, waypoint, first, path[n].tried[0]);
        if (next < 0) {
            int link;
            do {
                link = try_link(mapper, waypoint, second, path[n].tried[1]);
                if (link >= 0) {
                    n++;
                    found = 1;
                    path[n].tried[0] = 0;
                    path[n].tried[2] = 0;
                    path[n].tried[1] = 0;
                    waypoint = link;
                    path[n].waypoint = link;
                } else {
                    link = try_link(mapper, waypoint, third, path[n].tried[2]);
                    if (link >= 0) {
                        n++;
                        found = 1;
                        path[n].tried[0] = 0;
                        path[n].tried[2] = 0;
                        path[n].tried[1] = 0;
                        waypoint = link;
                        path[n].waypoint = link;
                    } else {
                        if (n == 0)
                            goto blocked;
                        n--;
                        waypoint = path[n].waypoint;
                    }
                }
            } while (!found);
            found = 0;
        } else {
            n++;
            waypoint = next;
            path[n].tried[0] = 0;
            path[n].tried[2] = 0;
            path[n].tried[1] = 0;
        }
    }
    if (path[2].waypoint < 0 || path[4].waypoint < 0 || path[1].waypoint < 0)
        fatal_error("Illegal waypoint in het laatste stukkie van ScanPath");
    get_waypoint_pos(path[2].waypoint, near_pt);
    get_waypoint_pos(path[4].waypoint, far_pt);
    return path[1].waypoint;

blocked:
    int start = path[0].waypoint;
    next = mapper_link(mapper, start, first);
    if (next < 0)
        next = mapper_link(mapper, start, second);
    if (next < 0)
        next = mapper_link(mapper, start, third);
    if (next >= 0) {
        float pos[3];
        get_waypoint_pos(next, pos);
        start = next;
        next = mapper_link(mapper, start, first);
        if (next < 0)
            next = mapper_link(mapper, start, second);
        if (next < 0)
            next = mapper_link(mapper, start, third);
        if (next > 0) {
            get_waypoint_pos(next, near_pt);
            chunk_waypoint_counts(road_chunk, &side0, &side1);
            if (side1 == 1) {
                float x, y;
                rotate((near_pt[1] - pos[1]) * 0.46511626f, (near_pt[0] - pos[0]) * 0.46511626f, 1024.0, x, y);
                near_pt[0] += x;
                near_pt[2] += y;
                far_pt[0] = near_pt[0];
                far_pt[2] = near_pt[2];
            }
            return next;
        }
        get_waypoint_pos(start, near_pt);
        return -1;
    }
    if (start > 0) {
        get_waypoint_pos(start, near_pt);
        return -1;
    }
    fatal_error("Invalid waypoint: %d File: %s Line: %d", start, __FILE__, 472);
    return -1;
}

// Is there a car slower than this one on the waypoint and ahead of it (bearing outside
// 1024..3072)? The obstacle's own car is skipped. Used by the driving state to hold the
// speed back instead of running to the far point. The name is ours.
// FUNCTION: SPEL 0x409c10
int slower_car_ahead(int waypoint, int object)
{
    int n = waypoint_obstacles(waypoint, obstacle_list);
    if (n <= 0)
        return 0;
    for (int i = 0; i < n; i++) {
        int obj = obstacle_list[i];
        if (obj == object)
            continue;
        float pt[3];
        pt[0] = pos_x(obj);
        pt[2] = pos_z(obj);
        int b = bearing(object, pt);
        if (b < 0x400 || b > 0xc00) {
            if (vehicles.data[object].speed > vehicles.data[obstacle_list[i]].speed)
                return 1;
        }
    }
    return 0;
}

// States 0 and 1 (and state 3 through the wrapper below): drive the road - ScanPath from
// the car's own waypoint, the speed toward the far point unless a slower car sits ahead on
// the waypoint, the steering toward the near point (discoveries, the state table). The
// name is ours.
// FUNCTION: SPEL 0x409d10
void ai_state_drive(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, -1, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper with twp %d: Error value %d",
                    ai_records[rec_idx].waypoint, mapper);
    int wp = mapper_waypoint(mapper);
    float far_pt[3], near_pt[3];
    ai_records[rec_idx].control.coast = 0;
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        if (!slower_car_ahead(wp, ai_records[rec_idx].object))
            ai_speed_control(rec_idx, far_pt);
    } else {
        ai_records[rec_idx].waypoint = old_waypoint;
    }
    ai_drive(rec_idx, near_pt);
    release_mapper(mapper);
}

// State 3 runs the same handler as states 0 and 1, the drive-the-road state. The name is
// ours.
// FUNCTION: SPEL 0x409df0
void ai_state_3(int rec_idx)
{
    ai_state_drive(rec_idx);
}

// State 2 (discoveries: cut in front of the player): ScanPath from the target's mapper, so
// the racer steers into the path just ahead of the player; the time in the state counts in
// +0x10, and a failed path brakes and keeps the old waypoint. The name is ours.
// FUNCTION: SPEL 0x409e00
void ai_state_cut_in(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].target, 1, ai_records[rec_idx].waypoint, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper: Error value %d", mapper);
    int wp = mapper_waypoint(mapper);
    float pts[6];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, &pts[0], &pts[3]);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        ai_speed_control(rec_idx, &pts[3]);
        ai_drive(rec_idx, &pts[0]);
    } else {
        ai_records[rec_idx].control.brake = 0;
        ai_records[rec_idx].control.throttle = 0;
        ai_records[rec_idx].waypoint = old_waypoint;
        ai_drive(rec_idx, &pts[0]);
    }
    ai_records[rec_idx].timer += game_timer.get_dt();
    release_mapper(mapper);
}

// State 9 (discoveries: finished racers and retired cops end here): engine off (coast); the
// steering moves up at 75 a second, clamped at 100; throttle and brake cleared; then the
// four per-frame updates the driving states call. The game's fmul with -75.0f followed by
// fsubr of the steering gives the minus-minus below. The name is ours.
// FUNCTION: SPEL 0x409ed0
void ai_state_9(int rec_idx)
{
    ai_records[rec_idx].control.coast = 1;
    float steer = ai_records[rec_idx].control.steer - (-75.0f) * game_timer.get_dt();
    ai_records[rec_idx].control.steer = steer;
    if (steer > 100.0f)
        ai_records[rec_idx].control.steer = 100.0f;
    ai_records[rec_idx].control.throttle = 0;
    ai_records[rec_idx].control.brake = 0;
    fn_410280(rec_idx);
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
}

// State 4 (discoveries: the cop is ahead of its target): ScanPath from the car's own
// waypoint. A slower target makes it brake at 50 with the throttle off; otherwise the speed
// control runs to the far point, and the brake goes to 100 when the target is right behind
// (bearing 1800..2200). A failed path releases both and keeps the old waypoint. The name is
// ours.
// FUNCTION: SPEL 0x409f60
void ai_state_cop_ahead(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, ai_records[rec_idx].waypoint, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper: Error value %d", mapper);
    float near_pt[3], far_pt[3];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, vehicles.data[ai_records[rec_idx].object].waypoint, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        if (vehicles.data[ai_records[rec_idx].target].speed < vehicles.data[ai_records[rec_idx].object].speed) {
            ai_records[rec_idx].control.brake = 50.0f;
            ai_records[rec_idx].control.throttle = 0;
        } else {
            ai_speed_control(rec_idx, far_pt);
            float pt[3];
            pt[0] = pos_x(ai_records[rec_idx].target);
            pt[1] = pos_y(ai_records[rec_idx].target);
            pt[2] = pos_z(ai_records[rec_idx].target);
            int b = bearing(ai_records[rec_idx].object, pt);
            if (b > 1800 && b < 2200)
                ai_records[rec_idx].control.brake = 100.0f;
        }
        ai_drive(rec_idx, near_pt);
    } else {
        ai_records[rec_idx].control.brake = 0;
        ai_records[rec_idx].control.throttle = 0;
        ai_records[rec_idx].waypoint = old_waypoint;
        ai_drive(rec_idx, near_pt);
    }
    release_mapper(mapper);
}

// The lane of the object's waypoint it drives with, -1 when it drives against it
// (discoveries, the cop rules). The first link of the waypoint that is not -1 - next, then
// lane - 1, then lane + 1, else prev - gives the point the bearing is taken to; on the prev
// link the bearing is turned half a circle. The name is ours.
// FUNCTION: SPEL 0x40a100
int waypoint_lane(int object, int waypoint)
{
    int side = 0;
    if (waypoint < 0)
        return 1;
    int link = waypoints.data[waypoint].next;
    if (link < 0)
        link = waypoints.data[waypoint].lane_down;
    if (link < 0)
        link = waypoints.data[waypoint].lane_up;
    if (link < 0) {
        link = waypoints.data[waypoint].prev;
        if (link < 0)
            return 1;
        side = 1;
    }
    float pos[3];
    get_waypoint_pos(link, pos);
    int b = bearing(object, pos);
    if (side) {
        b -= 0x800;
        if (b < 0)
            b += 0x1000;
    }
    if (b >= 0x400 && b <= 0xc00)
        return -1;
    return 1;
}

// State 10 (discoveries: unstick): while the car has spent less than 2 s on its chunk the
// reversing timer counts and the state ends after a second at state 0 (racer) or 3 (cop);
// at 2 s on one chunk it sets the speed to -15 (reverse), eases the steering to 0 and
// restarts the chunk's clock. The name is ours.
// FUNCTION: SPEL 0x40a190
void ai_state_unstick(int rec_idx)
{
    if (ai_records[rec_idx].chunk_time >= 2.0f) {
        ai_records[rec_idx].control.steer = 0;
        vehicles.data[ai_records[rec_idx].object].speed = -15.0f;
        ai_records[rec_idx].chunk_time = 0;
        ai_records[rec_idx].reverse_timer = 0;
        fn_40ee80(ai_records[rec_idx].object);
        fn_40ece0(ai_records[rec_idx].object);
        fn_40ebd0(ai_records[rec_idx].object);
    } else {
        ai_records[rec_idx].reverse_timer += game_timer.get_dt();
        fn_40ebd0(ai_records[rec_idx].object);
        fn_40ece0(ai_records[rec_idx].object);
        fn_40ee80(ai_records[rec_idx].object);
        if (ai_records[rec_idx].reverse_timer > 1.0f) {
            if (rec_idx < 3)
                ai_records[rec_idx].state = 0;
            else
                ai_records[rec_idx].state = 3;
            ai_records[rec_idx].reverse_timer = 0;
        }
    }
}

// State 11 (discoveries: far ahead of the player): drives the road but its speed is pinned
// to 16.666 (60 km/h); the steering goes to the near point through CalculateStearing and
// the gear through fn_40ff90. The name is ours.
// FUNCTION: SPEL 0x40a290
void ai_state_pinned(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, -1, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper with twp %d: Error value %d",
                    ai_records[rec_idx].waypoint, mapper);
    int wp = mapper_waypoint(mapper);
    float near_pt[3], far_pt[3];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        CalculateStearing(rec_idx, near_pt);
    } else {
        ai_records[rec_idx].waypoint = old_waypoint;
    }
    fn_40ff90(rec_idx);
    fn_410280(rec_idx);
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    vehicles.data[ai_records[rec_idx].object].speed = 16.666f;
    release_mapper(mapper);
}

// State 5 ("caught", discoveries: the arrest): the siren goes off and the timer is cleared.
// When the target is the player the arrest sequence (game mode 8) starts, but only while
// racing (mode 0). Otherwise the target must be one of the three racers (records 0-2): its
// record goes to state 7, and every other record (the cops, 3-14) that targets the same car
// goes to state 6. A target that is no racer is the "illegal racer" fatal error. The name is
// ours.
// FUNCTION: SPEL 0x40a390
void ai_state_caught(int rec_idx)
{
    int found = -1;
    int i;
    ai_records[rec_idx].timer = 0;
    siren(ai_records[rec_idx].object, 0);
    if (ai_records[rec_idx].target == player_object) {
        if (game_mode == 0)
            set_game_mode(8);
    } else {
        for (i = 0; i < 3; i++)
            if (ai_records[i].object == ai_records[rec_idx].target)
                found = i;
        if (found == -1)
            fatal_error("An illegal racer was arrested in %s %d", __FILE__, 1089);
        ai_records[found].state = 7;
    }
    for (i = 3; i < 15; i++)
        if (ai_records[i].target == ai_records[rec_idx].target)
            ai_records[i].state = 6;
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
}

// State 6: stand still. The car's forward speed, its lateral velocity and its yaw rate are
// zeroed and the three per-frame updates run. (Discoveries: states 6 and 7 are the
// standstill states; state 5 sends the chasing cops here when the racer is caught.)
// The name is ours.
// FUNCTION: SPEL 0x40a480
void ai_state_6(int rec_idx)
{
    vehicles.data[ai_records[rec_idx].object].speed = 0;
    vehicles.data[ai_records[rec_idx].object].lateral = 0;
    vehicles.data[ai_records[rec_idx].object].yaw_rate = 0;
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
}

// State 8 (discoveries: coast down): the forward speed, the sideways velocity and the yaw
// rate each lose three times themselves a second; more than 30 chunks from the player the
// vehicle is switched off and the record freed. The yaw rate is loaded and scaled in two
// statements: written as one, the compiler puts the multiplication before the address. The
// name is ours.
// FUNCTION: SPEL 0x40a4f0
void ai_state_coast_down(int rec_idx)
{
    if (chunk_distance(vehicles.data[ai_records[rec_idx].object].chunk,
                       vehicles.data[player_object].chunk) > 30) {
        vehicles.data[ai_records[rec_idx].object].on = 0;
        ai_free_cop(rec_idx);
        return;
    }
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    float *v = &vehicles.data[ai_records[rec_idx].object].speed;
    float d = *v * 3.0f;
    *v -= d * game_timer.get_dt();
    v = &vehicles.data[ai_records[rec_idx].object].lateral;
    d = *v * 3.0f;
    *v -= d * game_timer.get_dt();
    v = &vehicles.data[ai_records[rec_idx].object].yaw_rate;
    d = *v;
    d *= 3.0f;
    *v -= d * game_timer.get_dt();
}

// State 7: stand still, like state 6, but the arrested racer's throttle and brake are
// released (zeroed) on top of the zeroed velocities. (Discoveries: states 6 and 7 are the
// standstill states; state 5 sends the arrested racer's record here.) The name is ours.
// FUNCTION: SPEL 0x40a610
void ai_state_7(int rec_idx)
{
    ai_records[rec_idx].control.throttle = 0;
    ai_records[rec_idx].control.brake = 0;
    vehicles.data[ai_records[rec_idx].object].speed = 0;
    vehicles.data[ai_records[rec_idx].object].lateral = 0;
    vehicles.data[ai_records[rec_idx].object].yaw_rate = 0;
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
}

// State 16: like state 14, but the chunk's clock restarts only while the target stands
// still or reverses. The name is ours.
// FUNCTION: SPEL 0x40a6a0
void ai_state_16(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, -1, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper with twp %d: Error value %d",
                    ai_records[rec_idx].waypoint, mapper);
    int wp = mapper_waypoint(mapper);
    float far_pt[3], near_pt[3];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        if (chunk_after(vehicles.data[ai_records[rec_idx].object].chunk,
                        vehicles.data[ai_records[rec_idx].target].chunk)) {
            if (vehicles.data[ai_records[rec_idx].object].speed > vehicles.data[ai_records[rec_idx].target].speed) {
                ai_records[rec_idx].control.brake -= (-400.0f) * game_timer.get_dt();
                if (ai_records[rec_idx].control.brake > 100.0f)
                    ai_records[rec_idx].control.brake = 100.0f;
                ai_records[rec_idx].control.throttle = 0;
            }
        } else {
            ai_speed_control(rec_idx, far_pt);
        }
        CalculateStearing(rec_idx, near_pt);
    } else {
        ai_records[rec_idx].waypoint = old_waypoint;
    }
    fn_40ff90(rec_idx);
    fn_410280(rec_idx);
    if (vehicles.data[ai_records[rec_idx].object].speed < 0) {
        vehicles.data[ai_records[rec_idx].object].speed = 0;
        fn_40fba0(ai_records[rec_idx].object);
        ai_records[rec_idx].control.brake = 0;
    }
    if (vehicles.data[ai_records[rec_idx].target].speed <= 0)
        ai_records[rec_idx].chunk_time = 0;
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    release_mapper(mapper);
}

// State 17 (discoveries: "target behind (1024..3072): drive at 10 for 3 s, then stop"; the
// cop reaches it from state 6 after 4 s, the chase having given up): the collision flag is
// cleared every frame; while the target's bearing stays behind (1024..3072) the
// drive-the-road state runs with the speed pinned to 10 and the state's timer counting, and
// once the timer passes 3 s the speed is pinned to 0. When the target is not behind, nothing
// but the three per-frame updates runs. The name is ours.
// FUNCTION: SPEL 0x40a8a0
void ai_state_17(int rec_idx)
{
    vehicles.data[ai_records[rec_idx].object].f38 = 0;
    float pt[3];
    pt[0] = pos_x(ai_records[rec_idx].target);
    pt[2] = pos_z(ai_records[rec_idx].target);
    int b = bearing(ai_records[rec_idx].object, pt);
    if (b > 0x400 && b < 0xc00) {
        ai_state_drive(rec_idx);
        vehicles.data[ai_records[rec_idx].object].speed = 10.0f;
        ai_records[rec_idx].timer += game_timer.get_dt();
        if (ai_records[rec_idx].timer > 3.0f)
            vehicles.data[ai_records[rec_idx].object].speed = 0;
    }
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
}

// State 15 (discoveries: the chase gives up here - "engine off, drive the road (coasting)";
// 0x401e20 sends it here after 30 s (60 on HARD) or more than 50 chunks apart): like the
// drive-the-road state but the engine stays off. Coast is set again when a slower car sits
// ahead on the waypoint; the speed control runs only when nothing slower is. The name is
// ours.
// FUNCTION: SPEL 0x40a9d0
void ai_state_15(int rec_idx)
{
    ai_records[rec_idx].control.coast = 1;
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, -1, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper with twp %d: Error value %d",
                    ai_records[rec_idx].waypoint, mapper);
    int wp = mapper_waypoint(mapper);
    float far_pt[3], near_pt[3];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        if (slower_car_ahead(wp, ai_records[rec_idx].object))
            ai_records[rec_idx].control.coast = 1;
        else
            ai_speed_control(rec_idx, far_pt);
    } else {
        ai_records[rec_idx].waypoint = old_waypoint;
    }
    ai_drive(rec_idx, near_pt);
    release_mapper(mapper);
}

// State 14 (discoveries: "path-follow variants with braking when the target is slower";
// the cop reaches it from states 4 and 16 when the target reverses or drives against its
// waypoint): follows the road, but when its chunk is ahead of the target's and it is faster
// than the target it brakes instead of controlling the speed - the brake rises at 400 a
// second, capped at 100, the throttle off. When its chunk is not ahead of the target's the
// speed control runs to the far point. The steering always goes to the near point;
// a negative speed stops the car (speed 0, fn_40fba0's damping, brake off) and the chunk's
// clock restarts. The name is ours.
// FUNCTION: SPEL 0x40aab0
void ai_state_14(int rec_idx)
{
    int mapper = init_world_mapper(ai_records[rec_idx].object, 1, -1, 5, 3);
    if (mapper < 0)
        fatal_error("Could not initialize the world mapper with twp %d: Error value %d",
                    ai_records[rec_idx].waypoint, mapper);
    int wp = mapper_waypoint(mapper);
    float far_pt[3], near_pt[3];
    int old_waypoint = ai_records[rec_idx].waypoint;
    int result = ScanPath(rec_idx, mapper, 5, wp, near_pt, far_pt);
    ai_records[rec_idx].waypoint = result;
    if (result > -1) {
        if (chunk_after(vehicles.data[ai_records[rec_idx].object].chunk,
                        vehicles.data[ai_records[rec_idx].target].chunk)) {
            if (vehicles.data[ai_records[rec_idx].object].speed > vehicles.data[ai_records[rec_idx].target].speed) {
                ai_records[rec_idx].control.brake -= (-400.0f) * game_timer.get_dt();
                if (ai_records[rec_idx].control.brake > 100.0f)
                    ai_records[rec_idx].control.brake = 100.0f;
                ai_records[rec_idx].control.throttle = 0;
            }
        } else {
            ai_speed_control(rec_idx, far_pt);
        }
        CalculateStearing(rec_idx, near_pt);
    } else {
        ai_records[rec_idx].waypoint = old_waypoint;
    }
    fn_40ff90(rec_idx);
    fn_410280(rec_idx);
    if (vehicles.data[ai_records[rec_idx].object].speed < 0) {
        vehicles.data[ai_records[rec_idx].object].speed = 0;
        fn_40fba0(ai_records[rec_idx].object);
        ai_records[rec_idx].control.brake = 0;
    }
    ai_records[rec_idx].chunk_time = 0;
    fn_40ee80(ai_records[rec_idx].object);
    fn_40ebd0(ai_records[rec_idx].object);
    fn_40ece0(ai_records[rec_idx].object);
    release_mapper(mapper);
}
