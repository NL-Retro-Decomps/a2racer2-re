// bboxmove.cpp: how far a vehicle can move before it hits something (bbox.cpp in the game). The names
// are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <math.h>
#include "bbox.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4e6678
extern Hit hit_record;
// GLOBAL: SPEL 0x4ea2f0
extern int candidate_count;
// GLOBAL: SPEL 0x4e6790
extern Candidate candidates[200];
// FUNCTION: SPEL 0x4499c0
void fn_4499c0(const Candidate *a, const Candidate *b, const Hit *hit);
// FUNCTION: SPEL 0x4499d0
void clear_contact();
// FUNCTION: SPEL 0x4499e0
int get_contact();
// FUNCTION: SPEL 0x44a0e0
void clear_candidates();
// FUNCTION: SPEL 0x44a010
void collect_candidates(int object);
// FUNCTION: SPEL 0x449de0
void get_box(int object, Candidate *c);
// FUNCTION: SPEL 0x44ae10
void rotate_point(D3DVECTOR *to, const D3DVECTOR *from, int angle);
// FUNCTION: SPEL 0x44a520
float sweep(const Candidate *a, const Candidate *b, const D3DVECTOR *move);
// FUNCTION: SPEL 0x44acf0
int corner_inside(const Candidate *a, const Candidate *b);
// FUNCTION: SPEL 0x449840
void set_contact(const Candidate *a, const Candidate *b, const Hit *hit);
// GLOBAL: SPEL 0x4ea2f4
extern int g_4ea2f4;
// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;

// The part of its way in dt seconds that a vehicle can go before it hits something; and whether it is in
// something at the end of it.
// FUNCTION: SPEL 0x44a0f0
float move_until_hit(int object, int *in, float dt)
{
    float best = 1.0f;
    int inside = 0;
    int i;
    Candidate box;
    clear_contact();
    hit_record.hit = 0;
    if (vehicles[object].lateral == 0.0f && vehicles[object].speed == 0.0f && vehicles[object].yaw_rate == 0.0f) {
        *in = 1;
        return 0.0f;
    }
    if (!vehicles[object].on) {
        *in = 0;
        return 1.0f;
    }
    clear_candidates();
    collect_candidates(object);
    get_box(object, &box);
    for (i = 0; i < candidate_count; i++) {
        D3DVECTOR v;
        float t;
        rotate_point(&v, (D3DVECTOR *)&vehicles[object].lateral, box.heading - candidates[i].heading);
        D3DVECTOR way = v * dt * 10.0f;
        g_4ea2f4 = 0;
        hit_record.hit = 0;
        t = sweep(&candidates[i], &box, &way);
        if (t < best) {
            best = t;
            set_contact(&candidates[i], &box, &hit_record);
        }
        hit_record.hit = 0;
        D3DVECTOR back = -(*(D3DVECTOR *)&vehicles[object].lateral * dt * 10.0f);
        t = sweep(&box, &candidates[i], &back);
        if (t < best) {
            best = t;
            set_contact(&box, &candidates[i], &hit_record);
        }
    }
    D3DVECTOR move;
    rotate_point(&move, (D3DVECTOR *)&vehicles[object].lateral, box.heading);
    box.pos += move * (best * dt * 10.0f);
    if (vehicles[object].yaw_rate > 0.0f) {
        float rate = vehicles[object].yaw_rate;
        box.heading += (int)ceil(dt * angle_units * rate / two_pi);
    } else {
        float rate = vehicles[object].yaw_rate;
        box.heading += (int)floor(dt * angle_units * rate / two_pi);
    }
    if (vehicles[object].yaw_rate != 0.0f) {
        for (i = 0; i < candidate_count; i++) {
            hit_record.hit = 0;
            if (corner_inside(&candidates[i], &box)) {
                if (!get_contact())
                    fn_4499c0(&candidates[i], &box, &hit_record);
                inside = 1;
            }
            hit_record.hit = 0;
            if (corner_inside(&box, &candidates[i])) {
                if (!get_contact())
                    fn_4499c0(&box, &candidates[i], &hit_record);
                inside = 1;
            }
        }
    } else
        inside = 0;
    *in = inside;
    return best;
}
