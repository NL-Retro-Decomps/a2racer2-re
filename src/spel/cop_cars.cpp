// cop_cars.cpp: puts a police car on the road. The file's name is not known; this one and the function's
// name are ours.
#include "spel.h"

// FUNCTION: SPEL 0x43f8a0
void init_physics(int object, D3DVECTOR velocity, float yaw_rate, float mass, float e, float width, float length);
// FUNCTION: SPEL 0x443da0
int closest_waypoint(int object, int side);
// FUNCTION: SPEL 0x4424b0
void rceng_add_object_in_waypoint_obstacle_list(int object, int is_player);
// FUNCTION: SPEL 0x4110e0
void set_shadow(int object);
// FUNCTION: SPEL 0x411120
void add_to_car_list(int object, int kind);
// FUNCTION: SPEL 0x4426c0
void add_to_physics_list(int object);
// FUNCTION: SPEL 0x402790
int HANDLE_COP_AI(int object);
// The mass, the width and the length of a police car. volatile gives the game's loads (the FPU's, one for
// each); that the game had it so is not known.
// GLOBAL: SPEL 0x4851b0
extern volatile float cop_body[3];

// FUNCTION: SPEL 0x40c920
void init_cop_car(int object)
{
    int side, index;
    D3DVECTOR still(0.0f, 0.0f, 0.0f);
    vehicles[object].prev_chunk = vehicles[object].chunk;
    if (!reversed)
        vehicles[object].side = 1;
    else
        vehicles[object].side = 0;
    vehicles[object].waypoint = closest_waypoint(object, vehicles[object].side);
    vehicles[object].tick = (void (*)(int))HANDLE_COP_AI;
    waypoint_side(vehicles[object].chunk, vehicles[object].waypoint, &side, &index);
    init_physics(object, still, 0.0f, cop_body[0], 0.3f, cop_body[1], cop_body[2]);
    rceng_add_object_in_waypoint_obstacle_list(object, 0);
    set_shadow(object);
    add_to_car_list(object, 4);
    add_to_physics_list(object);
    add_ai(object, 14, vehicles[object].waypoint, index);
    vehicles[object].always = 1;
}
