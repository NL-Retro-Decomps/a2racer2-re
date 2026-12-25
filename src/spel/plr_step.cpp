// plr_step.cpp: the step of the player's car in the shipped driving model (discoveries, "stuur_model
// 0"). The file's name is not known; this one and the functions' names are ours.
#include <math.h>
#include "spel.h"
#include "rceng.h"

// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;
// GLOBAL: SPEL 0x4e5d2c
extern int *chunk_map;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4d9dfc
extern int skidding;
// GLOBAL: SPEL 0x4a63d8
extern float engine_volume;
// GLOBAL: SPEL 0x4a63e0
extern int current_gear;
// GLOBAL: SPEL 0x4d9df8
extern int gear_button;
// GLOBAL: SPEL 0x4d9cdc
extern float throttle;
// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
// GLOBAL: SPEL 0x4a63cc
extern int against;
// Whether the brakes have stopped the car.
// GLOBAL: SPEL 0x4a63e4
char car_stopped;
// GLOBAL: SPEL 0x4d9ecc
extern int abs_upgrade;
// FUNCTION: SPEL 0x40e9f0
float player_acceleration(int object, int gear, float *part);
// GLOBAL: SPEL 0x4a6498
int car_held;
// FUNCTION: SPEL 0x40ebd0
void roll_spring(int object);
// FUNCTION: SPEL 0x40ece0
void pitch_spring(int object);
// FUNCTION: SPEL 0x40f3c0
void drive_sideways(int object, float steering, float gas);
// FUNCTION: SPEL 0x412e90
void tweak_car();
// FUNCTION: SPEL 0x466910
int is_key_down(int key);

inline float object_x(int d3d) { return d3d_objects[d3d].pos.x; }
inline float object_z(int d3d) { return d3d_objects[d3d].pos.z; }

// The body's height: a damped spring on the road under the place where the car will be 10 steps
// further on. The game multiplies the sum of the sine and the cosine for that place's z.
// Not matching yet.
// FUNCTION: SPEL 0x40ee80
void height_spring(int object)
{
    float damping = suspension_tweaks[player_car].height_damping;
    float factor = suspension_tweaks[player_car].height_factor;
    D3DVECTOR pos = d3d_objects[vehicles[object].d3d].pos;
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    int angle = (int)d3d_objects[vehicles[object].d3d].yaw & angle_mask;
    D3DVECTOR w;
    w.x = cos_table[angle] * v.x - sin_table[angle] * v.z;
    w.z = (sin_table[angle] + cos_table[angle]) * v.z;
    pos.x -= game_timer.get_dt() * w.x * -10.0f;
    pos.z -= game_timer.get_dt() * w.z * -10.0f;
    int chunk = chunk_map[road_engine.find_chunk(vehicles[object].chunk, pos)];
    float height = chunks[chunk].height(pos.x, pos.z);
    float force = -(damping * vehicles[object].f70) - (pos.y - height) * factor;
    vehicles[object].f70 += game_timer.get_dt() * force;
    d3d_objects[vehicles[object].d3d].pos.y += vehicles[object].f70 * game_timer.get_dt();
    if (pos.y < height - 0.5f) {
        d3d_objects[vehicles[object].d3d].pos.y = height - 0.5f;
        vehicles[object].f70 = -vehicles[object].f70;
    }
    if (height - -2.0f < pos.y) {
        if (object == player_object)
            skid = 0;
        vehicles[object].f70 -= game_timer.get_dt() * 10.0f;
    }
}

// The gas, the gears and the brakes. The brakes push the car's nose down.
// FUNCTION: SPEL 0x40f0d0
void drive_along(int object, float gas, float brake)
{
    int top_gear = 4 + (gearbox_upgrade ? 1 : 0);
    float dt = game_timer.get_dt();
    if (gas == 0.0f) {
        if (vehicles[object].speed < 0.0f) {
            vehicles[object].speed += car_tweaks[player_car].field[28] * dt;
            if (vehicles[object].speed > 0.0f)
                vehicles[object].speed = 0.0f;
        } else {
            vehicles[object].speed -= car_tweaks[player_car].field[28] * dt;
            if (vehicles[object].speed < 0.0f)
                vehicles[object].speed = 0.0f;
        }
    }
    if (gas > 0.0f)
        car_stopped = 0;
    float speed = vehicles[object].speed;
    float part;
    float power = player_acceleration(object, current_gear, &part);
    if (vehicles[object].speed > 1.0f) {
        if (part > car_tweaks[player_car].field[24] && current_gear < top_gear) {
            current_gear++;
            power = player_acceleration(object, current_gear, &part);
        }
        if (part < car_tweaks[player_car].field[25] && current_gear > 0) {
            current_gear--;
            power = player_acceleration(object, current_gear, &part);
        }
    }
    float stop = car_tweaks[player_car].field[27];
    if (stop > 0.0f)
        stop = -stop;
    if (abs_upgrade)
        stop -= 0.5f;
    if (gear_button) {
        power = 0.0f;
        stop = 0.0f;
    }
    vehicles[object].speed = (gas * power + brake * stop) * dt + speed;
    if (brake > 0.0f) {
        against = 1;
        if (fabs(vehicles[object].speed) < 0.4f && !car_stopped) {
            vehicles[object].speed = 0.0f;
            car_stopped = 1;
        }
        float dive = vehicles[object].speed * brake;
        if (dive > 1000.0f)
            dive = 1000.0f;
        vehicles[object].pitch_w -= game_timer.get_dt() * dive * 0.5f;
    } else
        against = 0;
    if (vehicles[object].speed <= 0.0f) {
        against = 0;
        engine_volume = 800.0f;
    }
    if (vehicles[object].speed < -13.333f)
        vehicles[object].speed = -13.333f;
}

// Not matching yet.
// FUNCTION: SPEL 0x40fc30
void drive_player(int object, float steering, float gas, float brake)
{
    if (skidding)
        gas = 100.0f;
    if (d3d_objects[vehicles[object].d3d].yaw < 0.0f)
        d3d_objects[vehicles[object].d3d].yaw -= -4096.0f;
    if (d3d_objects[vehicles[object].d3d].yaw >= 4096.0f)
        d3d_objects[vehicles[object].d3d].yaw -= 4096.0f;
    if (gear_button == 1 && car_held == 1 && game_mode != 8 && game_mode != 6 && game_mode != 3) {
        gear_button = 0;
        car_held = 0;
    }
    if (game_mode == 8 || game_mode == 6 || game_mode == 3) {
        gear_button = 1;
        throttle = 0.0f;
        gas = 0.0f;
        car_held = 1;
    }
    int chunk = chunk_map[vehicles[object].chunk];
    if (chunk == -1)
        chunk = chunk;
    if (chunks[chunk].height(object_x(vehicles[object].d3d), object_z(vehicles[object].d3d)) >= d3d_objects[vehicles[object].d3d].pos.y - 5.0f) {
        drive_along(object, gas, brake);
        drive_sideways(object, steering, gas);
        if (current_gear <= 1 && gas > 80.0f)
            skid = (int)(gas * 0.1f);
    } else {
        float slide = vehicles[object].lateral * 5.0f;
        vehicles[object].lateral -= game_timer.get_dt() * slide;
        float turn = vehicles[object].yaw_rate * 10.0f;
        vehicles[object].yaw_rate -= (game_timer.get_dt() * turn);
        engine_volume = 4000.0f - gas * -60.0f;
    }
    roll_spring(object);
    pitch_spring(object);
    height_spring(object);
    if (is_key_down(9) && follow_allowed == 1)
        tweak_car();
}
