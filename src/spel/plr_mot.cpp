// plr_mot.cpp: the car's engine, the forces of the wheels and the step of the player's car in the shipped
// driving model (discoveries, "stuur_model 0"). The file's name is not known; this one and the functions'
// names are ours. That it is one file shows in the table of float constants (discoveries, session 50).
#include "spel.h"

// The game calls the small functions of this file; as in the input library, no /Ob2.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4d9dfc
extern int skidding;
// GLOBAL: SPEL 0x4d9b20
extern int f_4d9b20;
// GLOBAL: SPEL 0x4a63d8
extern float engine_volume;
// FUNCTION: SPEL 0x4014e0
float ai_rubber_band(int ai);

inline float car_value(CarRecord &c, int i) { return c.field[i]; }
inline float tuning(int i)
{
    float value = car_value(car_table[player_car], i);
    return value;
}

// The weight on the front and the rear wheels on a slope.
// FUNCTION: SPEL 0x40d5d0
void divide_weight(int object, float slope, D3DVECTOR *front, D3DVECTOR *rear)
{
    double s = sin(slope);
    float height = tuning(6);
    float front_length = tuning(4);
    float gravity = tuning(1);
    float mass = tuning(11);
    float rear_length = tuning(5);
    double c = cos(slope);
    float weight = (mass * gravity);
    float length = (rear_length + front_length);
    double front_y = (-((rear_length * c - s * height) * weight / length));
    double rear_y = (-(weight * (front_length * c + s * height) / length));
    float along = (weight * s * -0.5);
    front->y = front_y;
    rear->y = rear_y;
    front->z = along;
    rear->z = along;
}

// FUNCTION: SPEL 0x40d6e0
void roll_resistance(int object, D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *front, D3DVECTOR *rear)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    float constant = tuning(20);
    float factor = tuning(13);
    if (v.z >= 0.1f) {
        float f = factor * v.z;
        f = f * f + constant;
        front->z = a->y * f;
        rear->z = b->y * f;
    } else if (v.z <= -0.1f) {
        float f = factor * v.z;
        f = f * f + constant;
        front->z = -(a->y * f);
        rear->z = -(b->y * f);
    }
}

// GLOBAL: SPEL 0x4a63dc
extern int skid;

// The angles at which the wheels slip.
// FUNCTION: SPEL 0x40e3d0
void slip_angles(int object, float steering, float yaw_rate, float *front, float *rear, float *front_v, float *rear_v)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    float turn = (car_table[player_car].field[4] + car_table[player_car].field[5]) * yaw_rate;
    *front_v = v.x - turn * 0.5;
    *rear_v = v.x - turn * -0.5;
    if (fabs(v.z) != 0.0) {
        *front = steering - atan(*front_v / v.z);
        *rear = -atan(*rear_v / v.z);
    } else {
        *front = 0.0f;
        *rear = 0.0f;
    }
    if (v.z < 0.0f) {
        *front = -*front;
        *rear = -*rear;
    }
    if (vehicles[object].speed > 0.2) {
        float drift = -atan2(vehicles[object].lateral, vehicles[object].speed);
        if (fabs(drift) >= 0.3f)
            drift = 0.3f;
        double part = fabs(drift) * (1.0f / 0.3f);
        skid = (int)(part * 10.0);
    } else
        skid = 0;
}

// FUNCTION: SPEL 0x40e7f0
void add_wheel_forces(D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *c, D3DVECTOR *d, D3DVECTOR *e,
    D3DVECTOR *f, D3DVECTOR *g, D3DVECTOR *h, D3DVECTOR *front, D3DVECTOR *rear)
{
    front->x = e->x + g->x + a->x + c->x;
    front->y = (g->y + e->y) + c->y + a->y;
    front->z = (c->z + a->z) + g->z + e->z;
    rear->x = (h->x + d->x) + f->x + b->x;
    rear->y = ((f->y + d->y) + h->y) + b->y;
    rear->z = (b->z + h->z) + f->z + d->z;
}

inline float &pitch_rate(int object) { return vehicles[object].pitch_w; }

// FUNCTION: SPEL 0x40e9f0
float player_acceleration(int object, int gear, float *part)
{
    float bonus = motor_upgrade ? 4.0f : 0.0f;
    float v = vehicles[object].speed / (car_tweaks[player_car].field[12 + gearbox_upgrade * 6 + gear] + bonus);
    *part = v;
    float a = (1.0f - v) * car_tweaks[player_car].field[gearbox_upgrade * 6 + gear];
    engine_volume = 800.0f + (float)fabs(v) * 8200.0f;
    if (skidding) {
        if (vehicles[object].speed > 0.0f)
            pitch_rate(object) += game_timer.get_dt() * 500.0f;
        return a + 0.05f;
    }
    return a;
}

// FUNCTION: SPEL 0x40eae0
float ai_acceleration(int ai, float *part)
{
    float bonus = ai >= 3 && ai_records[ai].state == 3 ? 0.1f : 0.0f;
    int gear = ai_records[ai].control.gear;
    int object = ai_records[ai].object;
    float band = ai_rubber_band(ai);
    if (f_4d9b20 && band < 1.0f)
        band = 1.0f;
    float speed = vehicles[object].speed;
    float v = speed / (car_tweaks[player_car].field[12 + gearbox_upgrade * 6 + gear] * band);
    *part = v;
    float a = (1.0f - v) * car_tweaks[player_car].field[gearbox_upgrade * 6 + gear] * band;
    if (a < 0.0f)
        a = 0.0f;
    return a + bonus;
}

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

// Keeps a car above the road; the road's height.
// FUNCTION: SPEL 0x40ede0
float keep_above_road(int object)
{
    float height = (road_under(object));
    if (height - 1.0f > d3d_objects[vehicles[object].d3d].pos.y) {
        d3d_objects[vehicles[object].d3d].pos.y = height - 1.0f;
        vehicles[object].f70 = -vehicles[object].f70;
    }
    return height;
}

// The speed at which the engine's force equals the resistance: the larger root of a quadratic.
// Not matching yet.
// FUNCTION: SPEL 0x40ce10
float calc_top_speed(int object)
{
    float drag = tuning(12);
    float front = tuning(7);
    float air = tuning(8);
    float ratio;
    for (float i = 1.0f; i < 8.0f; i -= -1.0f)
        if (car_table[player_car].field[26 + (int)i] != -1.0f)
            ratio = car_table[player_car].field[26 + (int)i];
    float final_ratio = tuning(33);
    float radius = tuning(21);
    float max_revs = tuning(24);
    float torque = tuning(23);
    float efficiency = tuning(36);
    float k = ratio * final_ratio * 2.653927813163482 / radius;
    float square = torque / (max_revs * max_revs) * k * k * efficiency * final_ratio * ratio / radius;
    float b = torque / max_revs * k * 2.0f * efficiency * final_ratio * ratio / radius;
    float a = -(square - front * air * drag * -0.5);
    float d = b * b - a * -1200.0f;
    if (d < 0.0f)
        return 0.0f;
    d = sqrt(d);
    float x1 = (d - b) / (a + a);
    float x2 = (-b - d) / (a + a);
    return x1 > x2 ? x1 : x2;
}

// GLOBAL: SPEL 0x4a63d4
extern int player_gear;
// GLOBAL: SPEL 0x4a63cc
extern int against;
// GLOBAL: SPEL 0x484ac0
extern float lowest_speed;

// The engine's revolutions per minute, for the gear and the speed.
inline float engine_revs(float speed, float throttle, int turned, float final_ratio, float radius, float idle, float first_speed, float first_revs)
{
    float revs;
    if (player_gear == 0) {
        if (turned != 1 && throttle != 0.0f)
            revs = fabs(idle * throttle);
        else
            revs = 800.0f;
    } else {
        float ratio = tuning(26 + player_gear);
        if (player_gear == 1 && fabs(speed) <= first_speed)
            revs = first_revs;
        else {
            revs = fabs(speed * final_ratio * ratio * 9.554140127388534 / radius);
            if (revs < 800.0f)
                revs = 800.0f;
        }
    }
    return revs;
}

// The automatic gearbox: another gear when the engine turns too slowly or too fast.
// Not matching yet.
// FUNCTION: SPEL 0x40e190
void change_gear(int object, float throttle, int coasting, int turned)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    float final_ratio = tuning(33);
    float radius = tuning(21);
    float per_metre = fabs(tuning(27) * final_ratio * 9.554140127388534 / radius);
    float up = tuning(34);
    float down = tuning(35);
    float max_revs = tuning(24);
    float first_revs = ((down - 0.05f) * max_revs);
    float idle = tuning(22);
    float first_speed = first_revs / per_metre;
    float revs = engine_revs(v.z, throttle, turned, final_ratio, radius, idle, first_speed, first_revs);
    if (revs < max_revs * down) {
        if (player_gear != 0) {
            if (player_gear == 1 && coasting == 1)
                player_gear = 0;
            else if (player_gear != 1)
                player_gear--;
        }
    } else if (revs > max_revs * up && player_gear != 6 && car_table[player_car].field[27 + player_gear] != -1.0)
        player_gear++;
    engine_volume = engine_revs(v.z, throttle, turned, final_ratio, radius, idle, first_speed, first_revs);
}

// GLOBAL: SPEL 0x484ab0
extern float tyre_grip;
// GLOBAL: SPEL 0x484ab4
extern float skid_part;
// GLOBAL: SPEL 0x484ab8
extern int skid_steps;
// GLOBAL: SPEL 0x484abc
extern float skid_speed;
// GLOBAL: SPEL 0x4a63c8
extern int abs_on;
// GLOBAL: SPEL 0x4d8e80
extern int input_device;

inline float most_grip(float grip)
{
    return grip * tyre_grip;
}
inline float direction(float v)
{
    return v < 0.0f ? -1.0f : 1.0f;
}
inline float brake_part(float brake, float throttle)
{
    return brake * throttle;
}

// The brakes. A wheel that locks slides.
// Not matching yet.
// FUNCTION: SPEL 0x40d7d0
void brake_forces(int object, float throttle, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, D3DVECTOR *front, D3DVECTOR *rear)
{
    float brake = tuning(52);
    front->z = -front_weight->y * brake_part(brake, throttle);
    rear->z = -rear_weight->y * brake_part(brake, throttle);
    if (fabs(front->z) > fabs(-((brake * tyre_grip) * front_weight->y)) && !abs_on) {
        D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
        int steps = (int)(skid_part * 10.0f);
        float part = (fabs(front->z) - fabs(-((brake * tyre_grip) * front_weight->y))) * skid_steps / fabs(-((brake * tyre_grip) * front_weight->y));
        if (fabs(v.z) > skid_speed) {
            if (part > 1.0f)
                part = 1.0f;
            skid = (int)(fabs(v.z > skid_speed ? skid_speed : v.z) / skid_speed * steps * part);
        }
        front->z = -(brake * tyre_grip * front_weight->y * direction(front->z));
    }
    if (fabs(rear->z) > fabs(-(brake * tyre_grip * rear_weight->y)) && !abs_on) {
        float part = (fabs(rear->z) - fabs(-rear_weight->y * (brake * tyre_grip))) * 4.0 / fabs(-rear_weight->y * (brake * tyre_grip));
        D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
        if (fabs(v.z) > skid_speed) {
            if (part > 1.0f)
                part = 1.0f;
            skid = (int)(fabs(v.z > skid_speed ? skid_speed : v.z) / skid_speed * 4.0 * part);
        }
        rear->z = -(brake * tyre_grip * rear_weight->y * direction(rear->z));
    }
}

// The engine's force on the wheels. More than the tyres can hold makes them spin.
// Not matching yet.
// FUNCTION: SPEL 0x40da90
void engine_forces(int object, float throttle, float torque, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, D3DVECTOR *front, D3DVECTOR *rear)
{
    float ratio = tuning(26 + player_gear);
    float efficiency = tuning(36);
    float final_ratio = tuning(33);
    float radius = tuning(21);
    float force = efficiency * final_ratio * ratio * torque / radius;
    float hold = tuning(50);
    float share = tuning(37);
    float grip = tuning(51);
    front->z = share * hold * force;
    rear->z = ((1.0 - share) * hold) * force;
    double most;
    most = fabs(most_grip(grip) * front_weight->y);
    if (fabs(front->z) > most) {
        float part = ((fabs(front->z) - most) / most);
        switch (input_device) {
        case 1:
            front->z = -(((grip * tyre_grip) * front_weight->y) * direction(front->z));
            break;
        case 2:
            front->z = -(((grip * tyre_grip) * front_weight->y) * direction(front->z));
            break;
        case 3:
            front->z = -(((grip * tyre_grip) * front_weight->y) * direction(front->z));
            break;
        }
        if (part > 1.0f)
            part = 1.0f;
        skid = (int)(part * 6.0f);
    }
    most = fabs(most_grip(grip) * rear_weight->y);
    if (fabs(rear->z) > most) {
        float part = ((fabs(rear->z) - most) / most);
        switch (input_device) {
        case 1:
            rear->z = -(((grip * tyre_grip) * rear_weight->y) * direction(rear->z));
            break;
        case 2:
            rear->z = -(((grip * tyre_grip) * rear_weight->y) * direction(rear->z));
            break;
        case 3:
            rear->z = -(((grip * tyre_grip) * rear_weight->y) * direction(rear->z));
            break;
        }
        if (part > 1.0f)
            part = 1.0f;
        skid = (int)(part * 6.0f);
    }
}

// What the engine or the brakes do to the front and the rear wheels.
// FUNCTION: SPEL 0x40dd00
void drive_forces(int object, float throttle, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, D3DVECTOR *front, D3DVECTOR *rear)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    D3DVECTOR brake_front(0.0f, 0.0f, 0.0f);
    D3DVECTOR brake_rear(0.0f, 0.0f, 0.0f);
    D3DVECTOR engine_front(0.0f, 0.0f, 0.0f);
    D3DVECTOR engine_rear(0.0f, 0.0f, 0.0f);
    float speed = v.z;
    if (fabs(v.z) < 0.1f)
        speed = 0.0f;
    int coasting;
    if (throttle == 0.0f) {
        against = 0;
        coasting = 1;
    } else {
        against = speed / throttle < 0.0f ? 1 : 0;
        coasting = 0;
    }
    change_gear(object, throttle, coasting, against);
    float revs = engine_volume;
    float most = tuning(23);
    float max_revs = tuning(24);
    float idle = tuning(22);
    float forward = vehicles[object].speed;
    float torque;
    if ((coasting || revs > fabs(idle * throttle) || ((forward > player_top_speed || forward < lowest_speed) && !skidding)) && player_gear)
        torque = most * -0.5f;
    else
        torque = (2.0 - revs / max_revs) * (most / max_revs * revs);
    if (speed > 0.0f) {
        if (against == 1) {
            brake_forces(object, throttle, front_weight, rear_weight, &brake_front, &brake_rear);
            *front = brake_front;
            *rear = brake_rear;
        } else {
            engine_forces(object, throttle, torque, front_weight, rear_weight, &engine_front, &engine_rear);
            *front = engine_front;
            *rear = engine_rear;
        }
    } else if (speed == 0.0f) {
        if (throttle < 0.0f) {
            engine_forces(object, throttle, torque, front_weight, rear_weight, &engine_front, &engine_rear);
            *front = -engine_front;
            *rear = -engine_rear;
        } else if (throttle > 0.0f) {
            engine_forces(object, throttle, torque, front_weight, rear_weight, &engine_front, &engine_rear);
            *front = engine_front;
            *rear = engine_rear;
        }
    } else {
        if (against == 1) {
            brake_forces(object, throttle, front_weight, rear_weight, &brake_front, &brake_rear);
            *front = brake_front;
            *rear = brake_rear;
        } else if (speed > lowest_speed) {
            engine_forces(object, throttle, torque, front_weight, rear_weight, &engine_front, &engine_rear);
            *front = -engine_front;
            *rear = -engine_rear;
        }
    }
}

// GLOBAL: SPEL 0x4a5dc4
extern float last_side_force;
// GLOBAL: SPEL 0x484ac4
extern float side_grip;
// GLOBAL: SPEL 0x484ac8
extern float forward_grip;

// The forces of the wheels when they slide.
// FUNCTION: SPEL 0x40e870
void slide_forces(int object, float angle, D3DVECTOR *weight, D3DVECTOR *forward, D3DVECTOR *side, float side_speed)
{
    float factor = tuning(19);
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    float grip = factor * weight->y;
    float to_side = side_grip;
    float most_side = fabs(to_side * grip);
    float most_forward = fabs(grip * forward_grip);
    float sign = v.z < 0.0f ? -1.0f : 1.0f;
    forward->z = (-sign * fabs(cos(angle) * most_forward));
    sign = side_speed < 0.0f ? -1.0f : 1.0f;
    float force = -sign * fabs(sin(angle) * most_side);
    side->x = force;
    if (last_side_force != 0.0f && force / last_side_force < 0.0f && fabs(force - last_side_force) > 1000.0)
        vehicles[object].lateral -= vehicles[object].lateral;
    last_side_force = side->x;
    if (fabs(v.z) > skid_speed)
        skid = 10;
    else
        skid = (int)(fabs(v.z) / skid_speed * 10.0);
}

// GLOBAL: SPEL 0x4d9df8
extern int gear_button;
// GLOBAL: SPEL 0x4a63d0
extern int easy;
// GLOBAL: SPEL 0x4a5dc8
float steer_help;
// The sideways forces on the front and rear wheels of the last frame.
// GLOBAL: SPEL 0x4a63c4
float last_front_force;
// GLOBAL: SPEL 0x4a5d4c
float last_rear_force;
#pragma intrinsic(sin, atan)

// The sideways forces of the wheels from their slip: grip * D * sin(C * atan(B * slip)), Pacejka's
// formula without its last term. Below 7 m/s the car follows the steering instead.
// Not matching yet.
// FUNCTION: SPEL 0x40e530
void tyre_forces(int object, D3DVECTOR *front_weight, D3DVECTOR *rear_weight, float steer, float front_slip, float rear_slip, float *front, float *rear)
{
    float front_b = tuning(14);
    float front_c = tuning(15);
    float front_d = tuning(16);
    float rear_b = tuning(17);
    float rear_c = tuning(18);
    float rear_d = tuning(19);
    float grip = tuning(53);
    *front = -front_weight->y * front_d * grip * sin(front_c * atan(front_b * front_slip));
    *rear = -rear_weight->y * grip * rear_d * sin(rear_c * atan(rear_b * rear_slip));
    if (easy && !gear_button) {
        steer_help = 7.0f;
        vehicles[object].lateral = 0.0f;
    }
    float most = fabs(vehicles[object].speed * 0.14285715f) * 3.0;
    if (fabs(vehicles[object].speed) < 7.0) {
        *front = 0.0f;
        *rear = 0.0f;
        if (steer == 0.0f)
            vehicles[object].yaw_rate *= 0.5;
        else {
            if (fabs(vehicles[object].yaw_rate) < most) {
                float sign = (vehicles[object].speed > 0.0f ? steer : against ? -steer : steer) < 0.0f ? -1.0f : 1.0f;
                vehicles[object].yaw_rate -= vehicles[object].speed * 0.14285715f * sign * 0.3f;
            } else
                vehicles[object].yaw_rate -= (vehicles[object].yaw_rate < 0.0f ? -1.0f : 1.0f) * 0.1f;
            skid = 0;
        }
        vehicles[object].lateral -= vehicles[object].lateral;
    } else if ((*front / last_front_force < 0.0f && fabs(*front - last_front_force) > 2000.0)
               || (*rear / last_rear_force < 0.0f && fabs(*rear - last_rear_force) > 2000.0)) {
        vehicles[object].lateral -= vehicles[object].lateral;
        skid = 0;
    }
    *front = (*front + last_front_force) * 0.5f;
    *rear = (*rear + last_rear_force) * 0.5f;
    last_front_force = *front;
    last_rear_force = *rear;
}

#include <math.h>
#include "rceng.h"

// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4a63e0
extern int current_gear;
// GLOBAL: SPEL 0x4d9cdc
extern float throttle;
// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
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
// How long the car slides, at most 1.
// GLOBAL: SPEL 0x4a6480
extern float slide_time;
// How long the coupling is held with the gas down.
// GLOBAL: SPEL 0x4a6484
extern float rev_time;
// GLOBAL: SPEL 0x4a6488
extern float slide_speed;
// GLOBAL: SPEL 0x4a648c
extern float f_4a648c;
// The heading at the start of a slide.
// GLOBAL: SPEL 0x4a6490
extern float slide_heading;
// GLOBAL: SPEL 0x4a6494
extern char sliding;

// The body's height: a damped spring on the road under the place where the car will be 10 steps
// further on. The game multiplies the sum of the sine and the cosine for that place's z.
// FUNCTION: SPEL 0x40ee80
void height_spring(int object)
{
    float damping = suspension_tweaks[player_car].height_damping;
    float factor = suspension_tweaks[player_car].height_factor;
    D3DVECTOR pos = d3d_objects[vehicles[object].d3d].pos;
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    D3DVECTOR w;
    float c = cos_table[(int)d3d_objects[vehicles[object].d3d].yaw & angle_mask];
    float s = sin_table[(int)d3d_objects[vehicles[object].d3d].yaw & angle_mask];
    w.x = (c * v.x - s * v.z);
    float s1 = sin_table[(int)d3d_objects[vehicles[object].d3d].yaw & angle_mask];
    float c1 = cos_table[(int)d3d_objects[vehicles[object].d3d].yaw & angle_mask];
    w.z = (s1 + c1) * v.z;
    pos.x -= game_timer.get_dt() * w.x * -10.0f;
    pos.z -= game_timer.get_dt() * w.z * -10.0f;
    int chunk = chunk_map[road_engine.find_chunk(vehicles[object].chunk, pos)];
    float height = chunks[chunk].height(pos.x, pos.z);
    float above = pos.y - height;
    float force = -(damping * vehicles[object].f70) - above * factor;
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

// GLOBAL: SPEL 0x4d9ec4
extern int tyre_upgrade;
// GLOBAL: SPEL 0x484ad0
extern float step_angle;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;

#define TWO_PI 6.2831853f

inline float length(float x, float z) { return (float)sqrt(x * x + z * z); }

// Not matching yet.
// FUNCTION: SPEL 0x40f3c0
void drive_sideways(int object, float steering, float gas)
{
    float dt = game_timer.get_dt();
    float loss;
    if (!gear_button && rev_time == 0.0f) {
        loss = vehicles[object].yaw_rate;
        loss *= 10.0f;
        vehicles[object].yaw_rate -= loss * dt;
    }
    if (gear_button && vehicles[object].speed == 0.0f && gas > 80.0f) {
        float shake;
        float wave = sin(rev_time * TWO_PI);
        if (rev_time <= 4.0f) {
            float size = rev_time * 0.1f;
            shake = size * wave;
        } else
            shake = wave * 0.4f;
        rev_time += game_timer.get_dt();
        vehicles[object].yaw_rate += shake;
    } else {
        if (rev_time != 0.0f && gas > 0.0f) {
            float start = rev_time * 0.25f;
            vehicles[object].speed = start * car_tweaks[player_car].field[13 + gearbox_upgrade * 6] * gas * 0.01f;
            if (vehicles[object].speed > car_tweaks[player_car].field[13 + gearbox_upgrade * 6])
                vehicles[object].speed = car_tweaks[player_car].field[13 + gearbox_upgrade * 6];
        }
        rev_time = 0.0f;
    }
    if (!gear_button) {
        f_4a648c = 0.0f;
        slide_heading = 0.0f;
        slide_time = 0.0f;
        if (tyre_upgrade)
            loss = vehicles[object].lateral * 10.0f;
        else
            loss = vehicles[object].lateral * 5.0f;
        vehicles[object].lateral -= loss * dt;
    }
    float grip;
    if (fabs(vehicles[object].speed) < 2.0f && fabs(vehicles[object].lateral) < 2.0f)
        grip = sin(fabs(pi * vehicles[object].speed * 0.25f)) * car_tweaks[player_car].field[30];
    else
        grip = car_tweaks[player_car].field[30];
    float half = steering * 0.5;
    float along = vehicles[object].speed * 50.0f;
    float angle = half * TWO_PI;
    angle *= 1.0f / 360.0f;
    if (angle > TWO_PI)
        angle -= TWO_PI;
    else if (angle < 0.0f)
        angle += TWO_PI;
    float slip = grip * dt * steering * step_angle + step_angle * (dt * (along * sin(angle)));
    float turn = slip;
    if (slip > TWO_PI)
        slip -= TWO_PI;
    else if (slip < 0.0f)
        slip += TWO_PI;
    int steps = (int)d3d_objects[vehicles[object].d3d].yaw % 4096;
    if (steps < 0)
        steps += 4096;
    float heading = steps * (1.0f / 4096.0f);
    heading *= TWO_PI;
    if (!gear_button && slide_time == 0.0f) {
        if (sliding && fabs(vehicles[object].lateral) < 3.0f)
            sliding = 0;
        float factor = 10.0 - fabs(vehicles[object].speed) * 0.15f;
        if (factor < 2.5f)
            factor = 2.5f;
        if (slip > 0.0f && slip < TWO_PI) {
            skid = (int)fabs((float)sin(slip) * 20.0f);
            if (skid > 10)
                skid = 10;
            if (vehicles[object].speed < 10.0f && skid) {
                skid = 5;
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += factor * turn;
                else
                    vehicles[object].yaw_rate -= factor * turn;
                vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
                d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
            } else {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += factor * turn;
                else
                    vehicles[object].yaw_rate -= factor * turn;
                if (fabs(steering) > 20.0f)
                {
                    float drag = (0.25f - vehicles[object].speed * 0.003f) * vehicles[object].speed;
                    vehicles[object].speed -= drag * dt;
                }
                d3d_objects[vehicles[object].d3d].roll -= game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
            }
        } else {
            skid = 0;
            if (vehicles[object].speed < 0.0f)
            {
                float push = vehicles[object].speed * -0.05f;
                vehicles[object].yaw_rate += push * factor * turn;
            }
            else
                vehicles[object].yaw_rate -= factor * turn;
            d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
        }
        if (vehicles[object].speed < 1.0f)
            skid = 0;
        float turned = vehicles[object].yaw_rate * dt;
        float side = vehicles[object].lateral * cos(turned) - vehicles[object].speed * sin(turned);
        if (tyre_upgrade)
            vehicles[object].lateral = side;
        else
            vehicles[object].lateral = side * 0.8f;
    } else {
        sliding = 1;
        if (slide_heading == 0.0f)
            slide_heading = heading;
        float time = slide_time;
        time += dt;
        slide_time = time;
        if (slide_time > 1.0f)
            slide_time = 1.0f;
        slide_speed = length(vehicles[object].lateral, vehicles[object].speed);
        if (slide_speed > 1.0f) {
            float amount = slide_time * steering * 0.27f;
            float rate = sin(slide_speed * pi * 0.004f) * amount;
            rate *= 0.5f;
            if (vehicles[object].speed < 0.0f && car_stopped)
                vehicles[object].yaw_rate = rate;
            else
                vehicles[object].yaw_rate = -rate;
            if (steering == 0.0f) {
                vehicles[object].lateral -= (vehicles[object].lateral * 2.0f) * dt;
                vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
            } else {
                float loss = vehicles[object].lateral;
                vehicles[object].lateral -= loss * dt;
                loss = vehicles[object].speed;
                vehicles[object].speed -= loss * dt;
            }
            skid = (int)(slide_speed * 2.0f);
            if (skid > 10)
                skid = 10;
        } else {
            if (rev_time == 0.0f)
                skid = 0;
            vehicles[object].lateral = 0.0f;
            vehicles[object].speed = 0.0f;
            vehicles[object].yaw_rate = 0.0f;
        }
    }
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

// The same for a racer; it takes the grip of the player's car.
// FUNCTION: SPEL 0x410280
void fn_410280(int racer)
{
    float factor;
    float dt = game_timer.get_dt();
    ai_records[racer].control.steer *= -1.0f;
    int object = ai_records[racer].object;
    float loss;
    if (!ai_records[racer].control.coast) {
        loss = vehicles[object].yaw_rate;
        loss *= 10.0f;
        vehicles[object].yaw_rate -= loss * dt;
    }
    if (!ai_records[racer].control.coast) {
        ai_records[racer].control.drift_sum = 0.0f;
        ai_records[racer].control.drift_start = 0.0f;
        ai_records[racer].control.drift_timer = 0.0f;
        if (tyre_upgrade)
            loss = vehicles[object].lateral * 10.0f;
        else
            loss = vehicles[object].lateral * 5.0f;
        vehicles[object].lateral -= loss * dt;
    }
    float grip;
    if (fabs(vehicles[object].speed) < 2.0f && fabs(vehicles[object].lateral) < 2.0f)
        grip = sin(fabs(pi * vehicles[object].speed * 0.25f)) * car_tweaks[player_car].field[30];
    else
        grip = car_tweaks[player_car].field[30];
    float half = ai_records[racer].control.steer * 0.5;
    float along = vehicles[object].speed * 50.0f;
    float angle = half * TWO_PI;
    angle *= 1.0f / 360.0f;
    if (angle > TWO_PI)
        angle -= TWO_PI;
    else if (angle < 0.0f)
        angle += TWO_PI;
    float slip = grip * dt * step_angle * ai_records[racer].control.steer + step_angle * (dt * (along * sin(angle)));
    float turn = slip;
    if (slip > TWO_PI)
        slip -= TWO_PI;
    else if (slip < 0.0f)
        slip += TWO_PI;
    int steps = (int)d3d_objects[vehicles[object].d3d].yaw % 4096;
    if (steps < 0)
        steps += 4096;
    float heading = steps * (1.0f / 4096.0f);
    heading *= TWO_PI;
    if (!ai_records[racer].control.coast && ai_records[racer].control.drift_timer == 0.0f) {
        factor = 10.0 - fabs(vehicles[object].speed) * 0.15f;
        if (factor < 2.5f)
            factor = 2.5f;
        if (slip > 0.0f && slip < TWO_PI) {
            if (vehicles[object].speed < 10.0f && skid) {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += turn * factor;
                else
                    vehicles[object].yaw_rate -= turn * factor;
                d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            } else {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += turn * factor;
                else
                    vehicles[object].yaw_rate -= turn * factor;
                d3d_objects[vehicles[object].d3d].roll -= game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            }
        } else {
            if (vehicles[object].speed < 0.0f)
                vehicles[object].yaw_rate -= ai_records[racer].control.steer * -0.004f;
            else
                vehicles[object].yaw_rate -= turn * factor;
            d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            vehicles[object].speed -= loss * dt * 0.5f;
        }
        float turned = vehicles[object].yaw_rate * dt;
        float side = vehicles[object].lateral * cos(turned) - vehicles[object].speed * sin(turned);
        if (tyre_upgrade)
            vehicles[object].lateral = side;
        else
            vehicles[object].lateral = side * 0.8f;
    } else {
        if (ai_records[racer].control.drift_start == 0.0f)
            ai_records[racer].control.drift_start = heading;
        ai_records[racer].control.drift_timer += dt;
        if (ai_records[racer].control.drift_timer > 1.0f)
            ai_records[racer].control.drift_timer = 1.0f;
        float speed = length(vehicles[object].lateral, vehicles[object].speed);
        if (speed > 1.0f) {
            turn = sin(speed * pi * 0.004f) * (ai_records[racer].control.drift_timer * ai_records[racer].control.steer * (18.0f * 0.01f));
            if (racer < 3)
                turn *= 0.5f;
            else
                turn *= 1.25f;
            if (vehicles[object].speed < 0.0f && car_stopped)
                vehicles[object].yaw_rate = turn;
            else
                vehicles[object].yaw_rate = -turn;
            ai_records[racer].control.drift_sum += game_timer.get_dt() * turn;
            if (racer < 3) {
                if (ai_records[racer].control.steer == 0.0f) {
                    vehicles[object].lateral -= (vehicles[object].lateral * 2.0f) * dt;
                    vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
                } else {
                    float loss = vehicles[object].lateral;
                    vehicles[object].lateral -= loss * dt;
                    loss = vehicles[object].speed;
                    vehicles[object].speed -= loss * dt;
                }
            } else {
                vehicles[object].lateral -= (vehicles[object].lateral * 3.0f) * dt;
                vehicles[object].speed -= (vehicles[object].speed * 3.0f) * dt;
            }
        } else {
            vehicles[object].lateral = 0.0f;
            vehicles[object].speed = 0.0f;
            vehicles[object].yaw_rate = 0.0f;
        }
    }
    ai_records[racer].control.steer *= -1.0f;
}
