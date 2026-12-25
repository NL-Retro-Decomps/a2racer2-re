// rd_drmap.cpp: the list of waypoints.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file is named by its __FILE__.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "rceng.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4ea9e0
extern C3dObjectArray d3d_objects;

// GLOBAL: SPEL 0x4e6628
WaypointArray waypoints("g_driver_map", "c_waypoint");

// SYNTHETIC: SPEL 0x443930
// $E16
// SYNTHETIC: SPEL 0x443940
// $E13
// SYNTHETIC: SPEL 0x443a20
// $E15
// SYNTHETIC: SPEL 0x443a30
// $E14

// SYNTHETIC: SPEL 0x444400
// ?init@?$T_ARRAY@UWaypoint@@@@QAEXH@Z

// FUNCTION: SPEL 0x443ab0
void init_waypoints(int n)
{
    waypoints.init(n);
}

// FUNCTION: SPEL 0x443ac0
void exit_waypoints()
{
    waypoints.exit();
}

// FUNCTION: SPEL 0x443b40
int new_waypoint(int f0, int trigger, D3DVECTOR pos, int f14, int f20, int f18, int f1c)
{
    int i = waypoints.get_new();
    waypoints[i].set(f0, trigger, pos, f14, f20, f1c, f18);
    return i;
}

// FUNCTION: SPEL 0x443c30
void free_waypoint(int i)
{
    waypoints.used[i] = 0;
}

// FUNCTION: SPEL 0x443c40
void load_waypoints(const char *name)
{
    int count;
    int chunk, trigger;
    D3DVECTOR pos;
    int next, up, down, prev;
    FILE *file = open_resource(name);
    if (!file)
        fatal_error("%s(%d) - File open failed for file %s.\n", "rd_drmap.cpp", 72, name);
    fread(&count, 4, 1, file);
    init_waypoints(count);
    for (int i = 0; i < count; i++) {
        fread(&chunk, 4, 1, file);
        fread(&trigger, 4, 1, file);
        fread(&pos.x, 4, 1, file);
        fread(&pos.y, 4, 1, file);
        fread(&pos.z, 4, 1, file);
        fread(&next, 4, 1, file);
        fread(&up, 4, 1, file);
        fread(&down, 4, 1, file);
        fread(&prev, 4, 1, file);
        new_waypoint(chunk, trigger, pos, next, prev, down, up);
    }
    close_resource(file);
}

// The waypoint of its chunk an object is closest to, on one side of the road or (-1) on both.
// FUNCTION: SPEL 0x443da0
int closest_waypoint(int object, int side)
{
    D3DVECTOR p;
    float distance;
    int best = -1;
    float closest = 3.4e38f;
    trace("\nObject = %d, Side = %d.\n", object, side);
    if (side != 1 && side != 0 && side != -1)
        fatal_error("%s(%d): Illegal side %d.\n", "rd_drmap.cpp", 128, side);
    int chunk = vehicles[object].chunk;
    D3DVECTOR pos = d3d_objects[vehicles[object].d3d].pos;
    trace("Chunk = %d, Position = (%f,%f,%f).\n", chunk, pos.x, pos.y, pos.z);
    if (side == 1 || side == -1) {
        trace("%d waypoints on the RIGHT.\n", chunks[chunk].n_waypoints[1]);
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
    if (side == 0 || side == -1) {
        trace("%d waypoints on the LEFT.\n", chunks[chunk].n_waypoints[0]);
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
    trace("Return WP index %d.\n", best);
    return best;
}

// FUNCTION: SPEL 0x444210
Waypoint::Waypoint()
{
    chunk = -1;
    trigger = -1;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    for (int i = 0; i < 10; i++)
        obstacles[i] = -1;
    obstacle_count = 0;
    next = -1;
    lane_up = -1;
    lane_down = -1;
    prev = -1;
}

// FUNCTION: SPEL 0x444250
Waypoint::~Waypoint()
{
}

// FUNCTION: SPEL 0x444260
int Waypoint::obstacle(int i)
{
    if (i < 0 || i > 10)
        fatal_error("%s(%d) - obstacle (%d) waypoint overflow (max %d)\n", "rd_drmap.cpp", 236, i, 10);
    return obstacles[i];
}

// FUNCTION: SPEL 0x4442a0
void Waypoint::add_obstacle(int object)
{
    if (obstacle_count != 10) {
        trace("adding object: %d to list.\n", object);
        obstacles[obstacle_count] = object;
        obstacle_count++;
    }
}

// FUNCTION: SPEL 0x4442d0
void Waypoint::remove_obstacle(int object)
{
    int found = -1;
    trace("clear object: %d from list.\n", object);
    if (obstacle_count) {
        int i;
        trace("search for object\n");
        for (i = 0; i < 10; i++) {
            trace("%d,", obstacles[i]);
            if (obstacles[i] == object) {
                found = i;
                break;
            }
        }
        trace("\n");
        if (found != -1) {
            trace("found object in list: index %d.\n", found);
            for (i = found; i < 9; i++)
                obstacles[i] = obstacles[i + 1];
            trace("clearing last in list %d.\n", i);
            obstacles[i] = -1;
            obstacle_count--;
        }
    }
}

// FUNCTION: SPEL 0x4443a0
void Waypoint::set(int a00, int trig, D3DVECTOR p, int a14, int a20, int a1c, int a18)
{
    pos = p;
    chunk = a00;
    trigger = trig;
    lane_up = a18;
    lane_down = a1c;
    prev = a20;
    next = a14;
}

// Nothing calls it.
// FUNCTION: SPEL 0x4443f0
void fn_4443f0()
{
}
