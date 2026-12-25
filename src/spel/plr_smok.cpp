// plr_smok.cpp: smoke from the tyres of the player's car. The file's name is not known; this one and the
// function's name are ours.
#include "spel.h"

// FUNCTION: SPEL 0x4259a0
void update_skid_sound();
// FUNCTION: SPEL 0x41fff0
void add_clouds(D3DVECTOR pos, D3DVECTOR direction);
// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4d9e14
extern int skid_smoke_time;
// GLOBAL: SPEL 0x4d9e2c
extern int player_car;
// GLOBAL: SPEL 0x4d9e48
extern D3DVECTOR player_place;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }

inline D3DVECTOR turned(const D3DVECTOR &d, int angle)
{
    D3DVECTOR r;
    r.x = cosine(angle) * d.x - sine(angle) * d.z;
    r.y = d.y;
    r.z = sine(angle) * d.x + cosine(angle) * d.z;
    return r;
}

// Two clouds, behind the rear wheels, every 100 ms while the car slides.
// FUNCTION: SPEL 0x425a90
void smoke_from_tyres()
{
    update_skid_sound();
    if (skid >= 4) {
        int now = GetTickCount();
        if (now - skid_smoke_time >= 100) {
            skid_smoke_time = now;
            Vehicle *v = &vehicles[player_object];
            float back = -(car_table[player_car].field[5] * 10.0f);
            int angle = (int)d3d_objects[v->d3d].yaw;
            D3DVECTOR *speed = (D3DVECTOR *)&v->lateral;
            D3DVECTOR direction(speed->x * 0.6f, 0.0f, speed->z * 0.6f);
            direction = turned(direction, angle);
            {
                float x = player_place.x + (cosine(angle) * -9.0f - sine(angle) * back);
                float y = player_place.y - -3.0f;
                float z = player_place.z + (sine(angle) * -9.0f + cosine(angle) * back);
                add_clouds(D3DVECTOR(x, y, z), direction);
            }
            {
                float x = player_place.x + (cosine(angle) * 9.0f - sine(angle) * back);
                float y = player_place.y - -3.0f;
                float z = player_place.z + (sine(angle) * 9.0f + cosine(angle) * back);
                add_clouds(D3DVECTOR(x, y, z), direction);
            }
        }
    }
}
