// car_whl.cpp: the wheels of the cars that show them apart. The file is named by its __FILE__; the
// names are ours.
#include "spel.h"

// FUNCTION: SPEL 0x441630
void add_sub_object(int object, int anim, int frame, D3DVECTOR pos, D3DVECTOR angles);

struct WheelPlaces {
    D3DVECTOR at[4];
};
// GLOBAL: SPEL 0x486198
extern WheelPlaces wheel_places[7];

inline int check_car_type(int car)
{
    if (car < 0 || car > 6)
        fatal_error("%s[%d] : Illegal car type (%d) \n", "C:\\work\\A2racII\\Game\\car_whl.CPP", 50, car);
    return car;
}

// FUNCTION: SPEL 0x4136c0
void add_wheels(int car, int object)
{
    check_car_type(car);
    D3DVECTOR front_left, front_right, back_left, back_right;
    front_left.x = wheel_places[car].at[0].x;
    front_left.y = wheel_places[car].at[0].y;
    front_left.z = wheel_places[car].at[0].z;
    front_right.x = wheel_places[car].at[1].x;
    front_right.y = wheel_places[car].at[1].y;
    front_right.z = wheel_places[car].at[1].z;
    back_left.x = wheel_places[car].at[2].x;
    back_left.y = wheel_places[car].at[2].y;
    back_left.z = wheel_places[car].at[2].z;
    back_right.x = wheel_places[car].at[3].x;
    back_right.y = wheel_places[car].at[3].y;
    back_right.z = wheel_places[car].at[3].z;
    add_sub_object(object, get_anim_name_index("WIEL_ANIM"), 0, front_left, D3DVECTOR(0.0f, 0.0f, 0.0f));
    add_sub_object(object, get_anim_name_index("WIEL_ANIM"), 0, front_right, D3DVECTOR(0.0f, 0.0f, 0.0f));
    add_sub_object(object, get_anim_name_index("WIEL_ANIM"), 0, back_left, D3DVECTOR(0.0f, 0.0f, 0.0f));
    add_sub_object(object, get_anim_name_index("WIEL_ANIM"), 0, back_right, D3DVECTOR(0.0f, 0.0f, 0.0f));
}

// GLOBAL: SPEL 0x49b014
extern float angle_units;        // 4096, a whole turn
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x4d9cd8
extern float steering;
// GLOBAL: SPEL 0x4e5d2c
extern int *chunk_map;

inline float object_x(int d3d) { return d3d_objects[d3d].pos.x; }
inline float object_z(int d3d) { return d3d_objects[d3d].pos.z; }

// The road's height under an object. The game reads the chunk's number before the position, which this
// compiler only does for a number that is used twice: LIKELY a check, of which nothing else is left.
inline float road_under(int object)
{
    int chunk = chunk_map[vehicles[object].chunk];
    if (chunk == -1)
        chunk = chunk;
    return chunks[chunk].height(object_x(vehicles[object].d3d), object_z(vehicles[object].d3d));
}

// Turns the wheels with the speed and the steering, and holds them on the road.
// Not matching yet.
// FUNCTION: SPEL 0x413900
void move_wheels(int object)
{
    float turn = vehicles[object].speed * (((10.0f * angle_units) / (pi * 7.0f)) * game_timer.get_dt());
    float most = 0.497213f * angle_units;
    if (turn > most)
        turn = most;
    d3d_objects[vehicles[object].sub_object(0)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(1)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(2)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(3)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(0)].yaw = angle_units * (30.0f / 360.0f) * (steering * -0.01f);
    d3d_objects[vehicles[object].sub_object(1)].yaw = angle_units * (30.0f / 360.0f) * (steering * -0.01f);
    float height = road_under(object) - d3d_objects[vehicles[object].d3d].pos.y;
    if (height > 1.0500001f)
        height = 1.0500001f;
    if (height < -1.0500001f)
        height = -1.0500001f;
    d3d_objects[vehicles[object].sub_object(0)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(1)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(2)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(3)].pos.y = height - -3.5f;
}

// The same for a racer's car, which steers by its own yaw rate.
// Not matching yet.
// FUNCTION: SPEL 0x413be0
void move_racer_wheels(int object)
{
    float turn = vehicles[object].speed * (((10.0f * angle_units) / (pi * 7.0f)) * game_timer.get_dt());
    float most = 0.497213f * angle_units;
    if (turn > most)
        turn = most;
    d3d_objects[vehicles[object].sub_object(0)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(1)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(2)].pitch -= turn;
    d3d_objects[vehicles[object].sub_object(3)].pitch -= turn;
    float yaw = vehicles[object].yaw_rate * 400.0f;
    if (yaw > 500.0f)
        yaw = 500.0f;
    if (yaw < -500.0f)
        yaw = -500.0f;
    d3d_objects[vehicles[object].sub_object(0)].yaw = yaw;
    d3d_objects[vehicles[object].sub_object(1)].yaw = yaw;
    float height = road_under(object) - d3d_objects[vehicles[object].d3d].pos.y;
    if (height > 1.0500001f)
        height = 1.0500001f;
    if (height < -1.0500001f)
        height = -1.0500001f;
    d3d_objects[vehicles[object].sub_object(0)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(1)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(2)].pos.y = height - -3.5f;
    d3d_objects[vehicles[object].sub_object(3)].pos.y = height - -3.5f;
}
