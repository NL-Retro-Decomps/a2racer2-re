// The road engine ("rceng", by the prefix of its messages): chunks, triggers and the lists of
// handlers. The file's name is not known; it stands before rd_chunk.cpp (0x442b00) in the game.
// Function names that a message gives are the game's own, the others are ours.
#include "rceng.h"

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

RoadEngine road_engine;

// SYNTHETIC: SPEL 0x441da0
// $E4
// SYNTHETIC: SPEL 0x441db0
// $E1
// SYNTHETIC: SPEL 0x441dc0
// $E3
// SYNTHETIC: SPEL 0x441dd0
// $E2

// FUNCTION: SPEL 0x441de0
void rceng_init(int p1, int p2, int p3, int p4, int p5)
{
    for (int i = 0; i < 256; i++) {
        static_handlers[i].object = 0;
        static_handlers[i].collision = 0;
    }
    memset(trigger_handlers, 0, sizeof(trigger_handlers));
    vehicle_hook = 0;
    fn_43f6e0(p1);
    clear_physics_list();
    trace(" settings textures: %d, %d, %d\n", p2, p4, p3);
    road_engine.f4a = p2;
    road_engine.f4e = p3;
    road_engine.f52 = p4;
    road_engine.f56 = p5;
    rceng_ready = 1;
}

// FUNCTION: SPEL 0x441e70
void rceng_set_4e65d8(int v)
{
    g_4e65d8 = v;
}

// FUNCTION: SPEL 0x441e80
void rceng_set_4e65d0(int v)
{
    g_4e65d0 = v;
}

// FUNCTION: SPEL 0x441e90
void rceng_set_f9a(int v)
{
    road_engine.f9a = v;
}

// FUNCTION: SPEL 0x441ea0
void rceng_load_etappe(const char *name)
{
    if (!rceng_ready)
        fatal_error("(rceng_load_etappe) engine not initialised");
    trace(" loading etappe: %s\n", name);
    road_engine.load(name);
}

// FUNCTION: SPEL 0x441ee0
void fn_441ee0()
{
    fn_43f6f0();
}

// FUNCTION: SPEL 0x441ef0
void set_vehicle_hook(trigger_handler hook)
{
    vehicle_hook = hook;
}

// FUNCTION: SPEL 0x441f00
void call_vehicle_hook(int object)
{
    if (vehicle_hook)
        vehicle_hook(object);
}

// The checks let 256 through, one past the end: an original bug.
// FUNCTION: SPEL 0x441f20
void rceng_set_static_handler(int index, void *object, void *collision)
{
    if (index < 0 || index > 256)
        fatal_error(" trying to set an illegal static handler: %d", index);
    static_handlers[index].object = object;
    static_handlers[index].collision = collision;
}

// FUNCTION: SPEL 0x441f60
void *rceng_get_static_object_handler(int index)
{
    if (index < 0 || index > 256)
        fatal_error(" trying to get an illegal static object handler: %d", index);
    return static_handlers[index].object;
}

// FUNCTION: SPEL 0x441f90
void *rceng_get_static_collision_handler(int index)
{
    if (index < 0 || index > 256)
        fatal_error(" trying to get an illegal static collision handler: %d", index);
    return static_handlers[index].collision;
}

// FUNCTION: SPEL 0x441fc0
void rceng_set_trigger_handler(int index, trigger_handler handler)
{
    if (index < 0 || index > 256)
        fatal_error(" trying to set an illegal trigger handler: %d", index);
    trigger_handlers[index] = handler;
}

// FUNCTION: SPEL 0x441ff0
trigger_handler rceng_get_trigger_handler(int index)
{
    if (index < 0 || index > 256)
        fatal_error(" trying to get an illegal trigger handler: %d", index);
    return trigger_handlers[index];
}

// FUNCTION: SPEL 0x442020
void rceng_update_object_chunk(int object)
{
    vehicles.data[object].prev_chunk = vehicles.data[object].chunk;
    Vehicle *v = &vehicles.data[object];
    v->chunk = road_engine.find_chunk(v->prev_chunk, d3d_objects.data[v->d3d].pos);
}

// FUNCTION: SPEL 0x442090
D3DVECTOR rceng_get_chunk_position(int chunk)
{
    if (chunk < 0 || chunk > chunks.count)
        fatal_error("(rceng_get_chunk_position) illegal chunk: %d", chunk);
    return *(D3DVECTOR *)chunks.data[road_engine.m_chunks.data[chunk]].pos;
}

// FUNCTION: SPEL 0x4420f0
D3DVECTOR rceng_get_waypoint_position(int chunk, int lane, int side)
{
    if (chunk < 0 || chunk > chunks.count)
        fatal_error("(rceng_get_waypoint_position) illegal chunk: %d", chunk);
    return waypoints.data[rceng_get_waypoint_index(chunk, lane, side)].pos;
}

// The lane is moved down to the last one the chunk has.
// FUNCTION: SPEL 0x442150
int rceng_get_waypoint_index(int chunk, int lane, int side)
{
    int index;
    if (chunk < 0 || chunk > chunks.count)
        fatal_error("(rceng_get_waypoint_index) illegal chunk: %d", chunk);
    if (side < 0 || side > 1)
        fatal_error("(rceng_get_waypoint_position) illegal side: %d", side);
    if (lane < 0)
        fatal_error("(rceng_get_waypoint_position) illegal lane: %d", lane);
    switch (side) {
        case 0:
            if (lane >= chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[0])
                lane = chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[0] - 1;
            index = chunks.data[road_engine.m_chunks.data[chunk]].waypoints[0][lane];
            break;
        case 1:
            if (lane >= chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[1])
                lane = chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[1] - 1;
            index = chunks.data[road_engine.m_chunks.data[chunk]].waypoints[1][lane];
            break;
    }
    return index;
}

// FUNCTION: SPEL 0x4424b0
void rceng_add_object_in_waypoint_obstacle_list(int object)
{
    int waypoint;
    if (vehicles.data[object].chunk == -1 || vehicles.data[object].prev_chunk == -1)
        fatal_error("(rceng_add_object_in_waypoint_obstacle_list) object not placed in a chunk\n");
    if (vehicles.data[object].f04)
        waypoint = closest_waypoint(object, -1);
    else
        waypoint = closest_waypoint(object, vehicles.data[object].side);
    if (waypoint != -1) {
        vehicles.data[object].waypoint = waypoint;
        waypoints.data[waypoint].add_obstacle(object);
    }
}

// FUNCTION: SPEL 0x442520
void rceng_remove_object_in_waypoint_obstacle_list(int object)
{
    if (vehicles.data[object].waypoint < 0 || vehicles.data[object].waypoint > waypoints.count) {
        trace("Object chunk = %d, type = %d \n", vehicles.data[object].chunk, vehicles.data[object].type);
        fatal_error("(rceng_remove_object_in_waypoint_obstacle_list) illegal waypoint (%d) for object(%d)\n", vehicles.data[object].waypoint, object);
    }
    waypoints.data[vehicles.data[object].waypoint].remove_obstacle(object);
}

// Runs the two triggers of the chunk the object just entered, driving either way. The race's
// first and last chunk are neighbours.
// FUNCTION: SPEL 0x442590
void rceng_check_chunk_triggers(int object)
{
    int to = vehicles.data[object].chunk;
    int from = vehicles.data[object].prev_chunk;
    if (to == -1)
        fatal_error("(rceng_check_chunk_triggers) object has illegal chunk index\n");
    if (vehicles.data[object].prev_chunk < vehicles.data[object].chunk) {
        if (vehicles.data[object].prev_chunk == 0 && vehicles.data[object].chunk == chunks.count - 1) {
            to = 0;
            from = vehicles.data[object].chunk;
        } else {
            to = vehicles.data[object].chunk;
            from = vehicles.data[object].prev_chunk;
        }
    }
    if (vehicles.data[object].prev_chunk > vehicles.data[object].chunk) {
        if (vehicles.data[object].prev_chunk == chunks.count - 1 && vehicles.data[object].chunk == 0) {
            to = 0;
            from = vehicles.data[object].prev_chunk;
        } else {
            to = vehicles.data[object].prev_chunk;
            from = vehicles.data[object].chunk;
        }
    }
    if (to != from) {
        int first = chunks.data[road_engine.m_chunks.data[to]].trigger[0];
        if (trigger_handlers[first])
            trigger_handlers[first](object);
        int second = chunks.data[road_engine.m_chunks.data[to]].trigger[1];
        if (trigger_handlers[second])
            trigger_handlers[second](object);
    }
}

// FUNCTION: SPEL 0x442670
int get_free_physics_list_entry()
{
    for (int i = 0; i < 500; i++)
        if (!physics_list[i].used)
            return i;
    fatal_error("(get_free_physics_list_entry) no more free entry's");
    return -1;
}

// FUNCTION: SPEL 0x4426a0
void clear_physics_list()
{
    for (int i = 0; i < 500; i++)
        physics_list[i].used = 0;
}

// FUNCTION: SPEL 0x4426c0
void add_to_physics_list(int object)
{
    int i = get_free_physics_list_entry();
    physics_list[i].used = 1;
    physics_list[i].object = object;
}

// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk)
{
    int n = chunks.count;
    if (chunk >= n)
        chunk -= n;
    if (chunk < 0)
        chunk = n - abs(chunk);
    return chunk;
}

// The shorter way round the circuit.
// FUNCTION: SPEL 0x442700
int chunk_distance(int from, int to)
{
    int distance = abs(from - to);
    if (distance > chunks.count / 2)
        return chunks.count - distance;
    return distance;
}

// FUNCTION: SPEL 0x442730
int rceng_get_valid_lane(int chunk, int side, int lane)
{
    if (side < 0 || side > 1)
        fatal_error("(rceng_get_valid_lane) illegal side: %d", side);
    if (lane < 0)
        lane = 0;
    switch (side) {
        case 0:
            if (lane >= chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[0])
                lane = chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[0] - 1;
            break;
        case 1:
            if (lane >= chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[1])
                lane = chunks.data[road_engine.m_chunks.data[chunk]].n_waypoints[1] - 1;
            break;
    }
    return lane;
}

// FUNCTION: SPEL 0x442940
void init_chunks(int n)
{
    chunks.init(n);
    fn_44bc20(152);
}

// FUNCTION: SPEL 0x442ac0
void free_chunk(int chunk)
{
    chunks.used[chunk] = 0;
}

// FUNCTION: SPEL 0x442ad0
Chunk::Chunk()
{
    f20 = 0;
    n_waypoints[0] = 0;
    n_waypoints[1] = 0;
    fe0 = 0;
}

// FUNCTION: SPEL 0x442af0
Chunk::~Chunk()
{
}
