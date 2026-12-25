// ai_wmap.cpp: the world mapper's slot table and its accessors (discoveries, "the world
// mapper protocol": init_world_mapper 0x40be70, release_mapper 0x40bf20, mapper_waypoint
// 0x40bf70). The file is named by the string evidence of 0x40b970 (spel_modules.tsv).
#include <math.h>
#include "spel.h"

// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk);
// FUNCTION: SPEL 0x466420
void draw_font_text(int font, int x, int y, const char *text, ...);

// The waypoint closest to another one, on one side of the road or (-1) on both. It should search the
// chunks up to range away, but the game looks at the same chunk each time. The name is ours.
// FUNCTION: SPEL 0x40b970
int closest_waypoint_near(int from, int side, int chunk, int range)
{
    D3DVECTOR p;
    float distance;
    int best = -1;
    float closest = 3.4e38f;
    if (side != 1 && side != 0 && side != -1)
        fatal_error("%s(%d): Illegal side %d.\n", "C:\\work\\A2racII\\Game\\ai_wmap.cpp", 126, side);
    D3DVECTOR pos = waypoints[from].pos;
    trace("Chunk = %d, Position = (%f,%f,%f).\n", chunk, pos.x, pos.y, pos.z);
    if (side == 1 || side == -1) {
        trace("%d waypoints on the RIGHT.\n", chunks[chunk].n_waypoints[1]);
        for (int j = -range; j < range; j++) {
            wrap_chunk(chunk + j);
            for (int i = 0; i < chunks[chunk].n_waypoints[1]; i++) {
                trace("Checking index %d.\n", i);
                int waypoint = chunks[chunk].waypoints[1][i];
                trace("Waypoint %d found.\n", waypoint);
                p = waypoints[waypoint].pos;
                trace("WP Position = (%f,%f,%f).\n", p.x, p.y, p.z);
                D3DVECTOR d = p - pos;
                trace("Difference = (%f,%f,%f).\n", d.x, d.y, d.z);
                distance = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                trace("Distance = %f.\n", distance);
                trace("Closest = %f.\n", closest);
                if (distance < closest) {
                    best = waypoint;
                    closest = distance;
                    trace("Setting closest wp index to %d, and distance to %f.\n", waypoint, distance);
                }
            }
        }
    }
    if (side == 0 || side == -1) {
        trace("%d waypoints on the LEFT.\n", chunks[chunk].n_waypoints[0]);
        for (int j = -range; j < range; j++) {
            wrap_chunk(chunk + j);
            for (int i = 0; i < chunks[chunk].n_waypoints[0]; i++) {
                trace("Checking index %d.\n", i);
                int waypoint = chunks[chunk].waypoints[0][i];
                trace("Waypoint %d found.\n", waypoint);
                p = waypoints[waypoint].pos;
                trace("WP Position = (%f,%f,%f).\n", p.x, p.y, p.z);
                D3DVECTOR d = p - pos;
                trace("Difference = (%f,%f,%f).\n", d.x, d.y, d.z);
                distance = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                trace("Distance = %f.\n", distance);
                trace("Closest = %f.\n", closest);
                if (distance < closest) {
                    best = waypoint;
                    closest = distance;
                    trace("Setting closest wp index to %d, and distance to %f.\n", waypoint, distance);
                }
            }
        }
    }
    trace("Return WP index %d.\n", best);
    return best;
}

// Clears all eight mapper slots: object, chunk and waypoint to -1, f10 and f14 to 0. Does not
// touch f0c. No caller found in the binary. The name is ours.
// FUNCTION: SPEL 0x40be40
int clear_mappers()
{
    for (int i = 0; i < 8; i++) {
        mapper_slots[i].object = -1;
        mapper_slots[i].chunk = -1;
        mapper_slots[i].waypoint = -1;
        mapper_slots[i].f10 = 0;
        mapper_slots[i].f14 = 0;
    }
    return 1;
}


// The slot an object is registered in, -1 when it has none. The name is ours.
inline int find_mapper(int object)
{
    int i;
    for (i = 0; i < 8; i++)
        if (mapper_slots[i].object == object)
            break;
    if (i == 8)
        i = -1;
    return i;
}

// The first free slot, -1 when all are taken. The name is ours.
inline int find_free_mapper()
{
    int i;
    for (i = 0; i < 8; i++)
        if (mapper_slots[i].object < 0)
            break;
    if (i == 8)
        return -1;
    return i;
}

// Registers an object in the world mapper's slot table and returns its slot: -2 when it already
// has one, -1 when none is free. The other three arguments are not used. The name is ours.
// FUNCTION: SPEL 0x40be70
int init_world_mapper(int object, int p1, int waypoint, int p2, int p3)
{
    if (find_mapper(object) >= 0)
        return -2;
    int slot = find_free_mapper();
    if (slot >= 0) {
        mapper_slots[slot].object = object;
        mapper_slots[slot].chunk = vehicles[object].chunk;
        mapper_slots[slot].f10 = 1;
        mapper_slots[slot].f14 = 1;
        mapper_slots[slot].waypoint = find_closest_waypoint(mapper_slots[slot].object, 1);
    }
    return slot;
}

// Clears a mapper slot and returns 1; 0 when the index is out of range. The name is ours.
// FUNCTION: SPEL 0x40bf20
int release_mapper(int mapper)
{
    if (mapper >= 8 || mapper < 0)
        return 0;
    mapper_slots[mapper].object = -1;
    mapper_slots[mapper].waypoint = -1;
    mapper_slots[mapper].f10 = 0;
    mapper_slots[mapper].chunk = -1;
    mapper_slots[mapper].f0c = -1;
    mapper_slots[mapper].f14 = 0;
    return 1;
}

// The waypoint the mapper slot follows, the one ScanPath starts from. The game's range check
// (>= 8 && < 0) can never hold. The name is ours.
// FUNCTION: SPEL 0x40bf70
int mapper_waypoint(int mapper)
{
    if (mapper >= 8 && mapper < 0)
        return -1;
    return mapper_slots[mapper].waypoint;
}

inline int next_of(int waypoint) { return waypoints[waypoint].next; }
inline int prev_of(int waypoint) { return waypoints[waypoint].prev; }
inline int lane_up_of(int waypoint) { return waypoints[waypoint].lane_up; }
inline int lane_down_of(int waypoint) { return waypoints[waypoint].lane_down; }

// The waypoint next to one in a direction, as the car sees it: 0 left, 1 ahead, 2 right, 3 behind. It
// depends on the car's side of the road and on which way it drives; -1 when there is none. The name is ours.
// FUNCTION: SPEL 0x40bf90
int mapper_link(int mapper, int waypoint, int direction)
{
    int i;
    if (mapper_slots[mapper].f14 == 1 && mapper_slots[mapper].f10 == 1) {
        switch (direction) {
        case 0:
            return lane_up_of(waypoint);
        case 1:
            return next_of(waypoint);
        case 2:
            return lane_down_of(waypoint);
        case 3:
            return prev_of(waypoint);
        default:
            return -1;
        }
    } else if (mapper_slots[mapper].f14 == -1 && mapper_slots[mapper].f10 == -1) {
        int chunk = wrap_chunk(mapper_slots[mapper].chunk + 1);
        switch (direction) {
        case 0:
            for (i = 0; i < chunks[chunk].n_waypoints[0]; i++) {
                int link = waypoints[chunks[chunk].waypoints[0][i]].lane_up;
                if (link == waypoint)
                    return link;
            }
            return -1;
        case 1:
            return prev_of(waypoint);
        case 2:
            if (waypoints[waypoint].chunk & 8) {
                draw_font_text(0, 10, 50, "%d: SIDESWITCH FROM LEFT SIDE BACKWARD TO RIGHT SIDE FORWARD", 0);
                return next_of(closest_waypoint_near(waypoint, 1, mapper_slots[mapper].chunk, 10));
            }
            for (i = 0; i < chunks[chunk].n_waypoints[0]; i++) {
                int link = waypoints[chunks[chunk].waypoints[0][i]].lane_down;
                if (link == waypoint)
                    return link;
            }
            return -1;
        case 3:
            return next_of(waypoint);
        default:
            return -1;
        }
    } else if (mapper_slots[mapper].f14 == 1 && mapper_slots[mapper].f10 == -1) {
        int chunk = wrap_chunk(mapper_slots[mapper].chunk - 1);
        switch (direction) {
        case 0:
            for (i = 0; i < chunks[chunk].n_waypoints[1]; i++) {
                int link = waypoints[chunks[chunk].waypoints[1][i]].lane_up;
                if (link == waypoint)
                    return link;
            }
            return -1;
        case 1:
            return prev_of(waypoint);
        case 2:
            if (waypoints[waypoint].chunk & 8) {
                draw_font_text(0, 10, 50, "%d: SIDESWITCH FROM RIGHT SIDE BACKWARD TO LEFT SIDE FORWARD", 0);
                return next_of(closest_waypoint_near(waypoint, 0, mapper_slots[mapper].chunk, 10));
            }
            for (i = 0; i < chunks[chunk].n_waypoints[1]; i++) {
                int link = waypoints[chunks[chunk].waypoints[1][i]].lane_down;
                if (link == waypoint)
                    return link;
            }
            return -1;
        case 3:
            return next_of(waypoint);
        default:
            return -1;
        }
    } else if (mapper_slots[mapper].f14 == -1 && mapper_slots[mapper].f10 == 1) {
        switch (direction) {
        case 0:
            if (waypoints[waypoint].chunk & 8) {
                draw_font_text(0, 10, 50, "%d: SIDESWITCH FROM RIGHT SIDE FORWARD TO LEFT SIDE BACKWARD", 0);
                return prev_of(closest_waypoint_near(waypoint, 1, mapper_slots[mapper].chunk, 10));
            }
            return lane_up_of(waypoint);
        case 1:
            return next_of(waypoint);
        case 2:
            return lane_down_of(waypoint);
        case 3:
            return prev_of(waypoint);
        default:
            return -1;
        }
    }
    return -1;
}

// Copies the three numbers at +0x08..+0x0f of a runtime waypoint to out and returns 1;
// the name is ours.
// FUNCTION: SPEL 0x40c350
int get_waypoint_pos(int waypoint, float *out)
{
    Waypoint *wp = &waypoints[waypoint];
    D3DVECTOR pos = wp->pos;
    out[0] = pos.x;
    out[1] = pos.y;
    out[2] = pos.z;
    return 1;
}

// Copies the waypoint's obstacle list to out (ending it with -1) and returns its count.
// The name is ours.
// FUNCTION: SPEL 0x40c3a0
int waypoint_obstacles(int waypoint, int *out)
{
    int i;
    for (i = 0; i < waypoints[waypoint].obstacle_count; i++)
        out[i] = waypoints[waypoint].obstacle(i);
    out[i] = -1;
    int n = waypoints[waypoint].obstacle_count;
    return n;
}

// The two waypoint counts of a road chunk (+0xe4 side 0, +0xe8 side 1; discoveries, the
// recycler's lane count) into two ints; always returns 1. Its only caller (0x409ae9) passes
// a position's x where the chunk index belongs (discoveries: an original bug, rarely
// reached). The name is ours.
// FUNCTION: SPEL 0x40c400
int chunk_waypoint_counts(int chunk, int *side0, int *side1)
{
    *side1 = chunks[chunk].n_waypoints[1];
    *side0 = chunks[chunk].n_waypoints[0];
    return 1;
}

// A waypoint number's index in its chunk's road: the side 0 list first (+0xe4 count,
// +0x124 numbers), then the side 1 list (+0xe8, +0x154), else -1. Cop state 4 uses it to
// order ScanPath's link directions (discoveries, "0x40c440 gives a waypoint's index in its
// chunk's .pmp list"; port/src/ai_world.h a2_aiw_lane_index). The name is ours.
// FUNCTION: SPEL 0x40c440
int chunk_waypoint_index(int chunk, int waypoint)
{
    int i = 0;
    Chunk *c = &chunks[chunk];
    for (; i < c->n_waypoints[0]; i++)
        if (waypoint == c->waypoints[0][i])
            return i;
    for (i = 0; i < c->n_waypoints[1]; i++)
        if (waypoint == c->waypoints[1][i])
            return i;
    return -1;
}

// Slot 15's flasher, the ADAC light's (discoveries, "Slots 14 and 15 are GetTickCount
// flashers"): while 0x4a5cd0 is set it stamps slot 15's frame every 150 ms and flips it.
// Nothing in the game writes the enable, so it never blits in the shipped game. It reads
// the clock through the import's address, calls it twice, and stores the first tick. The
// name is ours.
// FUNCTION: SPEL 0x40c4a0
void fn_40c4a0()
{
    if (adac_light_enable) {
        unsigned long (__stdcall *tick)() = GetTickCount;
        unsigned long t1 = tick();
        unsigned long t2 = tick();
        if (t2 - adac_light_last >= 150) {
            adac_light_last = t1;
            blit_anim_frame_to_texture(15, adac_light_frame);
            adac_light_frame = !adac_light_frame;
        }
    }
}


// The ADAC (roadside assistance) car is built here at init (called from 0x410b9b): vehicle 8,
// kind 5, on the start chunk's far side, with handle_adac_ai as its AI; it is then hidden and
// taken out of the obstacle list. The name is ours.
// FUNCTION: SPEL 0x40c4f0
void init_adac_car()
{
    trace("Initing adac-car.\n");

    int side, dir;
    if (!reversed)
        dir = side = 1;
    else
        dir = side = 0;

    int chunk = wrap_chunk(0);
    int lane = rceng_get_valid_lane(chunk, side, 4);

    trace("chunk = %d, lane = %d, side = %d, dir = %d, cartype = %d, behavior = %d.\n",
          chunk, lane, side, dir, 8, 15);

    adac_object = add_car(8, chunk, lane, side, dir, handle_adac_ai,
                          mesh_damage_collision_func, 5);

    trace("adac_object_index = %d.\n", adac_object);

    add_ai(adac_object, 15, waypoint_at(chunk, lane, side), lane);

    vehicles[adac_object].visible = 0;
    vehicles[adac_object].on = 0;

    rceng_remove_object_in_waypoint_obstacle_list(adac_object);

    adac_state = 0;

    trace("adac car set...\n");
}

// The recycler's kind-5 arm (0x40b40b) calls this once a frame for the ADAC car, which stands
// at chunk 0 outside the window (discoveries: it ran 1872 times in 40 s, its handler never):
// it takes the car out of its waypoint's obstacle list and clears its visible and on flags.
// The name is the game's own (its trace line "turn_off_adac() has been called.").
// FUNCTION: SPEL 0x40c5f0
void turn_off_adac()
{
    trace("turn_off_adac() has been called.\n");
    rceng_remove_object_in_waypoint_obstacle_list(adac_object);
    vehicles[adac_object].visible = 0;
    vehicles[adac_object].on = 0;
}
