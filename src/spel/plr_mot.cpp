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

// FUNCTION: SPEL 0x40d6e0
void roll_resistance(int object, D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *front, D3DVECTOR *rear)
{
    D3DVECTOR v = *(D3DVECTOR *)&vehicles.data[object].lateral;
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

// FUNCTION: SPEL 0x40e7f0
void add_wheel_forces(D3DVECTOR *a, D3DVECTOR *b, D3DVECTOR *c, D3DVECTOR *d, D3DVECTOR *e,
    D3DVECTOR *f, D3DVECTOR *g, D3DVECTOR *h, D3DVECTOR *front, D3DVECTOR *rear)
{
    front->x = e->x + g->x + a->x + c->x;
    front->y = g->y + e->y + c->y + a->y;
    front->z = c->z + a->z + g->z + e->z;
    rear->x = h->x + d->x + f->x + b->x;
    rear->y = f->y + d->y + h->y + b->y;
    rear->z = b->z + h->z + f->z + d->z;
}

inline float &pitch_rate(int object) { return vehicles.data[object].pitch_w; }

// FUNCTION: SPEL 0x40e9f0
float player_acceleration(int object, int gear, float *part)
{
    float bonus = motor_upgrade ? 4.0f : 0.0f;
    float v = vehicles.data[object].speed / (car_tweaks[player_car].field[12 + gearbox_upgrade * 6 + gear] + bonus);
    *part = v;
    float a = (1.0f - v) * car_tweaks[player_car].field[gearbox_upgrade * 6 + gear];
    engine_volume = 800.0f + (float)fabs(v) * 8200.0f;
    if (skidding) {
        if (vehicles.data[object].speed > 0.0f)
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
    float speed = vehicles.data[object].speed;
    float v = speed / (car_tweaks[player_car].field[12 + gearbox_upgrade * 6 + gear] * band);
    *part = v;
    float a = (1.0f - v) * car_tweaks[player_car].field[gearbox_upgrade * 6 + gear] * band;
    if (a < 0.0f)
        a = 0.0f;
    return a + bonus;
}
