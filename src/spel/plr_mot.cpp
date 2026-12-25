// plr_mot.cpp: the car's engine and the forces of the wheels. The file's name is not known; this one
// and the functions' names are ours.
#include "spel.h"

// GLOBAL: SPEL 0x4d9dfc
extern int skidding;
// GLOBAL: SPEL 0x4d9b20
extern int f_4d9b20;
// GLOBAL: SPEL 0x4a63d8
extern float engine_volume;
// FUNCTION: SPEL 0x4014e0
float ai_rubber_band(int ai);

inline float tuning(int i) { return car_table[player_car].field[i]; }

// The weight on the front and the rear wheels on a slope.
// FUNCTION: SPEL 0x40d5d0
void divide_weight(int object, float slope, D3DVECTOR *front, D3DVECTOR *rear)
{
    float height = tuning(6);
    float weight = tuning(11) * tuning(1);
    float rear_length = tuning(5);
    float front_length = tuning(4);
    double s = sin(slope);
    double c = cos(slope);
    float length = rear_length + front_length;
    front->y = -((rear_length * c - height * s) * weight / length);
    rear->y = -((front_length * c + height * s) * weight / length);
    float along = weight * s * -0.5;
    front->z = along;
    rear->z = along;
}

// FUNCTION: SPEL 0x40d6e0
void roll_resistance(int object, D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *front, D3DVECTOR *rear)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral;
    float constant = car_table[player_car].field[20];
    float factor = car_table[player_car].field[13];
    if (v.z >= 0.1f) {
        float f = factor * v.z + constant;
        front->z = a->y * f;
        rear->z = b->y * f;
    } else if (v.z <= -0.1f) {
        float f = factor * v.z + constant;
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

// Keeps a car above the road; the road's height.
// FUNCTION: SPEL 0x40ede0
float keep_above_road(int object)
{
    int chunk = chunk_map[vehicles[object].chunk];
    float height = chunks[chunk].height(object_x(vehicles[object].d3d), object_z(vehicles[object].d3d));
    if (height - 1.0f > d3d_objects[vehicles[object].d3d].pos.y) {
        d3d_objects[vehicles[object].d3d].pos.y = height - 1.0f;
        vehicles[object].f70 = -vehicles[object].f70;
    }
    return height;
}
