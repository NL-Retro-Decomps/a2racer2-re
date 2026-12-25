// plr_two.cpp: a step of the player's car in the other driving model (discoveries, "stuur_model"): the
// forces of its wheels. The file's name and the functions' names are ours.
#include <math.h>
#include "spel.h"

// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4d9df8
extern int gear_button;
// FUNCTION: SPEL 0x40d5d0
void divide_weight(int object, float slope, D3DVECTOR *front, D3DVECTOR *rear);
// FUNCTION: SPEL 0x40d6e0
void roll_resistance(int object, D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *front, D3DVECTOR *rear);
// FUNCTION: SPEL 0x40e3d0
void slip_angles(int object, float steering, float yaw_rate, float *front, float *rear, float *front_v, float *rear_v);
// FUNCTION: SPEL 0x40e530
void tyre_forces(int object, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, float steer, float front_slip, float rear_slip, D3DVECTOR *front, D3DVECTOR *rear);
// FUNCTION: SPEL 0x40dd00
void drive_forces(int object, float throttle, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, D3DVECTOR *front, D3DVECTOR *rear);
// FUNCTION: SPEL 0x40e870
void slide_forces(int object, float angle, D3DVECTOR *weight, D3DVECTOR *forward, D3DVECTOR *side, float side_speed);
// FUNCTION: SPEL 0x40e7f0
void add_wheel_forces(D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *c, D3DVECTOR *d, D3DVECTOR *e,
    D3DVECTOR *f, D3DVECTOR *g, D3DVECTOR *h, D3DVECTOR *front, D3DVECTOR *rear);

class c_obj_body {
public:
    // FUNCTION: SPEL 0x4407e0
    void add_force(D3DVECTOR force, D3DVECTOR at);
};

inline float car_value(CarRecord &c, int i) { return c.field[i]; }
inline float tuning(int i) { return car_value(car_table[player_car], i); }
inline float turning(int object) { return vehicles[object].yaw_rate; }
inline float direction(float v) { return v < 0.0f ? -1.0f : 1.0f; }

// Not matching yet.
// FUNCTION: SPEL 0x40cfd0
void drive_player_2(int object, float steer, float gas)
{
    D3DVECTOR front_weight(0.0f, 0.0f, 0.0f);
    D3DVECTOR rear_weight(0.0f, 0.0f, 0.0f);
    float front_length = tuning(4);
    float rear_length = tuning(5);
    D3DVECTOR front_roll(0.0f, 0.0f, 0.0f);
    D3DVECTOR rear_roll(0.0f, 0.0f, 0.0f);
    D3DVECTOR front_side(0.0f, 0.0f, 0.0f);
    D3DVECTOR rear_side(0.0f, 0.0f, 0.0f);
    D3DVECTOR front(0.0f, 0.0f, 0.0f);
    D3DVECTOR rear(0.0f, 0.0f, 0.0f);
    D3DVECTOR front_drive(0.0f, 0.0f, 0.0f);
    D3DVECTOR rear_drive(0.0f, 0.0f, 0.0f);
    float rear_slip = 0.0f;
    float front_slip = 0.0f;
    float length = rear_length + front_length;
    float front_v = 0.0f;
    float rear_v = 0.0f;
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    D3DVECTOR front_at(0.0f, 0.0f, (float)(length * 0.5));
    D3DVECTOR rear_at(0.0f, 0.0f, (float)(length * -0.5));
    D3DVECTOR drag(0.0f, 0.0f, 0.0f);
    D3DVECTOR middle(0.0f, 0.0f, 0.0f);
    float yaw_rate = vehicles[object].yaw_rate;
    game_timer.get_dt();
    skid = 0;
    divide_weight(object, 0.0f, &front_weight, &rear_weight);
    if (fabs(v.z) <= 0.05f && fabs(yaw_rate) <= 0.01f) {
        if (!gear_button) {
            vehicles[object].lateral -= vehicles[object].lateral;
            vehicles[object].yaw_rate -= turning(object);
            skid = 0;
        }
    } else {
        slip_angles(object, steer, yaw_rate, &front_slip, &rear_slip, &front_v, &rear_v);
        tyre_forces(object, &front_weight, &rear_weight, steer, front_slip, rear_slip, &front_side, &rear_side);
    }
    v = *(D3DVECTOR *)&vehicles[object].lateral;
    float shape = tuning(12);
    float surface = tuning(7);
    float air = tuning(8);
    if (v.z > 0.0f)
        drag.z = (shape * air) * (surface * v.z) * v.z * -0.5;
    else
        drag.z = (shape * air) * (surface * v.z) * v.z * 0.5;
    roll_resistance(object, &front_weight, &rear_weight, &front_roll, &rear_roll);
    drive_forces(object, gas, &front_weight, &rear_weight, &front_drive, &rear_drive);
    if (gear_button == 1)
        slide_forces(object, rear_slip, &rear_weight, &rear_drive, &rear_side, rear_v);
    add_wheel_forces(&front_weight, &rear_weight, &front_roll, &rear_roll, &front_side, &rear_side, &front_drive, &rear_drive, &front, &rear);
    D3DVECTOR front_force = front;
    D3DVECTOR rear_force = rear;
    float lean = tuning(9);
    D3DVECTOR now = *(D3DVECTOR *)&vehicles[object].lateral;
    float pull = vehicles[object].yaw_rate * now.z;
    if (fabs(pull) > 30.0f)
        pull = direction(pull) * 30.0f;
    d3d_objects[vehicles[object].d3d].roll = pull * (1.0f / 30.0f) * lean * 11.377778f;
    ((c_obj_body *)&vehicles[object])->add_force(front_force, front_at);
    ((c_obj_body *)&vehicles[object])->add_force(rear_force, rear_at);
    ((c_obj_body *)&vehicles[object])->add_force(drag, middle);
}
