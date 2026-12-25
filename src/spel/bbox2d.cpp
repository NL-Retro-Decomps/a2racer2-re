// bbox2d.cpp: helpers of the bounding boxes, seen from above (bbox.cpp in the game). The functions'
// names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "bbox.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { angle &= angle_mask; return sin_table[angle]; }
inline float cosine(int angle) { angle &= angle_mask; return cos_table[angle]; }
// FUNCTION: SPEL 0x44b360
int smallest_of_4(const float *v);
// FUNCTION: SPEL 0x44b0c0
void clip_edge(D3DVECTOR *a, D3DVECTOR *b, void *c, void *d, void *e);

// A vector whose constructor does nothing; the name is ours.
D3DVECTOR rail_origin;
// SYNTHETIC: SPEL 0x448e10
// $E2
// SYNTHETIC: SPEL 0x448e20
// $E1

// FUNCTION: SPEL 0x44ae10
void rotate_point(D3DVECTOR *to, const D3DVECTOR *from, int angle)
{
    to->x = cosine(angle) * from->x - sine(angle) * from->z;
    to->y = 0.0f;
    to->z = sine(angle) * from->x + cosine(angle) * from->z;
}

// FUNCTION: SPEL 0x44ae80
void copy_corners(D3DVECTOR *to, const D3DVECTOR *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

// FUNCTION: SPEL 0x44aff0
void rotate_corners(D3DVECTOR *corners, int angle)
{
    D3DVECTOR t[4];
    for (int i = 0; i < 4; i++) {
        t[i].x = cosine(angle) * corners[i].x - sine(angle) * corners[i].z;
        t[i].z = cosine(angle) * corners[i].z + sine(angle) * corners[i].x;
        corners[i] = t[i];
    }
}

// FUNCTION: SPEL 0x44b260
void clip_edges(D3DVECTOR *corners, void *c, void *d, void *e)
{
    for (int i = 0; i < 4; i++) {
        int next = i + 1;
        if (next >= 4)
            next = 0;
        clip_edge(&corners[i], &corners[next], c, d, e);
    }
}

// FUNCTION: SPEL 0x44b2b0
int clip_parameter(float p, float q, float *from, float *to)
{
    int visible = 1;
    if (p > 0.0f) {
        float r = q / p;
        if (r > *to)
            visible = 0;
        else if (r > *from)
            *from = r;
    } else if (p < 0.0f) {
        float r = q / p;
        if (r < *from)
            visible = 0;
        else if (r < *to)
            *to = r;
    } else if (q > 0.0f)
        visible = 0;
    return visible;
}

// FUNCTION: SPEL 0x44b390
int side_in_box(D3DVECTOR p, D3DVECTOR low, D3DVECTOR high)
{
    float d[4];
    d[3] = p.x - low.x;
    d[1] = high.x - p.x;
    d[0] = p.z - low.z;
    d[2] = high.z - p.z;
    if (d[3] > 0.0f && d[1] > 0.0f && d[0] > 0.0f && d[2] > 0.0f)
        return smallest_of_4(d);
    return -1;
}

// FUNCTION: SPEL 0x44b430
int point_in_box(D3DVECTOR p, D3DVECTOR low, D3DVECTOR high)
{
    if (p.x > low.x && p.x < high.x && p.z > low.z && p.z < high.z)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x448e30
D3DVECTOR rotate_around_y(D3DVECTOR v, int angle)
{
    float s = sin_table[angle & angle_mask];
    float c = cos_table[angle & angle_mask];
    D3DVECTOR r;
    r.x = v.x * c - v.z * s;
    r.y = v.y;
    r.z = v.x * s + v.z * c;
    return r;
}

// GLOBAL: SPEL 0x4e6760
extern Contact contact_record;
// FUNCTION: SPEL 0x449570
void handle_wall_contact(Contact *c);
// FUNCTION: SPEL 0x448eb0
void handle_car_contact(Contact *c);

// FUNCTION: SPEL 0x4497f0
void handle_contact()
{
    if (contact_record.hit == 1) {
        if (contact_record.type == 0)
            handle_wall_contact(&contact_record);
        else if (contact_record.type == 1)
            handle_car_contact(&contact_record);
        else
            fatal_error("%s[%d] : Unknown collision type [%d]\n", "obj_phys.cpp", 239, contact_record.type);
    }
}

// FUNCTION: SPEL 0x44b860
void side_normal(D3DVECTOR *to, int side, const Candidate *c, int angle);

// Fills in the contact of two boxes from where they touch.
// FUNCTION: SPEL 0x449840
void set_contact(const Candidate *a, const Candidate *b, const Hit *hit)
{
    if (hit->hit != 1)
        return;
    contact_record.hit = 1;
    if (!a->moving) {
        if (!b->moving)
            fatal_error("%s[%d] : Two rails cannot collide\n", "obj_phys.cpp", 255);
        contact_record.type = 0;
        contact_record.a = b->object;
        contact_record.b = 0;
        contact_record.point = hit->point;
        side_normal(&contact_record.normal, hit->side, a, a->heading - b->heading);
    } else if (!b->moving) {
        contact_record.type = 0;
        contact_record.a = a->object;
        contact_record.b = 0;
        contact_record.point = hit->point;
        side_normal(&contact_record.normal, hit->side, a, 0);
        contact_record.normal = -contact_record.normal;
    } else {
        contact_record.type = 1;
        contact_record.a = b->object;
        contact_record.b = a->object;
        contact_record.point = hit->point;
        side_normal(&contact_record.normal, hit->side, a, a->heading - b->heading);
    }
}
