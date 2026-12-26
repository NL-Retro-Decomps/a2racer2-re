// bbox.cpp: the collision candidates and small helpers of the bounding boxes. The file is named by
// its __FILE__; the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <ddraw.h>   // may_touch and 0x44aef0 do not match without it
#include <malloc.h>  // side_normal does not match without it
#include <math.h>
#include "rail.h"
#include "bbox.h"

#pragma auto_inline(off)

// The collision record; its first number says whether there is a contact.
// GLOBAL: SPEL 0x4e6760
extern Contact contact_record;
// FUNCTION: SPEL 0x44ae10
void rotate_point(D3DVECTOR *to, const D3DVECTOR *from, int angle);
// FUNCTION: SPEL 0x44ae80
void copy_corners(D3DVECTOR *to, const D3DVECTOR *from);
// FUNCTION: SPEL 0x44aff0
void rotate_corners(D3DVECTOR *corners, int angle);
// FUNCTION: SPEL 0x44b2b0
int clip_parameter(float p, float q, float *from, float *to);
// FUNCTION: SPEL 0x44b390
int side_in_box(D3DVECTOR p, D3DVECTOR low, D3DVECTOR high);
// GLOBAL: SPEL 0x49b010
extern int angle_steps;
struct PhysicsEntry {
    int used;
    int object;
};
// GLOBAL: SPEL 0x4e4988
extern PhysicsEntry physics_list[500];

// GLOBAL: SPEL 0x4e6678
extern Hit hit_record;
// GLOBAL: SPEL 0x4ea2f0
extern int candidate_count;

// SYNTHETIC: SPEL 0x448440
// ??0D3DVECTOR@@QAE@XZ
// SYNTHETIC: SPEL 0x4499f0
// $E14
// SYNTHETIC: SPEL 0x449a00
// $E13
// GLOBAL: SPEL 0x4e6790
Candidate candidates[200];

// FUNCTION: SPEL 0x4499c0
void fn_4499c0()
{
}

// FUNCTION: SPEL 0x4499d0
void clear_contact()
{
    contact_record.hit = 0;
}

// FUNCTION: SPEL 0x4499e0
int get_contact()
{
    return contact_record.hit;
}

// FUNCTION: SPEL 0x44a0e0
void clear_candidates()
{
    candidate_count = 0;
}

// FUNCTION: SPEL 0x44b070
void move_corners(D3DVECTOR *corners, const D3DVECTOR *by)
{
    for (int i = 0; i < 4; i++) {
        corners[i] += *by;
    }
}

// FUNCTION: SPEL 0x44b0b0
void fn_44b0b0()
{
}

// FUNCTION: SPEL 0x44b360
int smallest_of_4(const float *v)
{
    int found = -1;
    float least = 1e10f;
    for (int i = 0; i < 4; i++)
        if (least > v[i]) {
            least = v[i];
            found = i;
        }
    return found;
}

inline int object_mesh(int object)
{
    return frame3d_ptr[anims3d_ptr[d3d_objects[vehicles[object].d3d].anim].frames[d3d_objects[vehicles[object].d3d].f08]].mesh;
}
// FUNCTION: SPEL 0x449a30
void add_vehicle_candidate(int object)
{
    int mesh = object_mesh(object);
    if (vehicles[object].on) {
        if (candidate_count >= 200)
            fatal_error("%s[%d] : Max nb of bboxs reached!\n", "bbox.cpp", 34);
        candidates[candidate_count].corners[0] = d3d_meshes[mesh].box[0];
        candidates[candidate_count].corners[1] = d3d_meshes[mesh].box[1];
        candidates[candidate_count].corners[2] = d3d_meshes[mesh].box[5];
        candidates[candidate_count].corners[3] = d3d_meshes[mesh].box[4];
        candidates[candidate_count].pos = d3d_objects[vehicles[object].d3d].pos;
        if (d3d_objects[vehicles[object].d3d].yaw > 0.0f)
            candidates[candidate_count].heading = (int)ceil(d3d_objects[vehicles[object].d3d].yaw);
        else
            candidates[candidate_count].heading = (int)floor(d3d_objects[vehicles[object].d3d].yaw);
        candidates[candidate_count].radius = d3d_meshes[mesh].get_radius();
        candidates[candidate_count].object = object;
        candidates[candidate_count].moving = 1;
        candidate_count++;
    }
}

// FUNCTION: SPEL 0x449c10
void add_rail_candidate(int chunk, int i)
{
    int rail = chunks[chunk].numbers[i];
    float length = g_rails[rail].length;
    if (candidate_count >= 200)
        fatal_error("%s[%d] : Max nb of bboxs reached!\n", "bbox.cpp", 66);
    candidates[candidate_count].corners[0] = D3DVECTOR(-10.0f, 0.0f, -1.0f);
    candidates[candidate_count].corners[1] = D3DVECTOR(0.0f, 0.0f, -1.0f);
    candidates[candidate_count].corners[2] = D3DVECTOR(0.0f, 0.0f, length + 1.0f);
    candidates[candidate_count].corners[3] = D3DVECTOR(-10.0f, 0.0f, length + 1.0f);
    candidates[candidate_count].pos = g_rails[rail].pos;
    if (g_rails[rail].heading > 0.0f) {
        float heading = g_rails[rail].heading;
        candidates[candidate_count].heading = (int)ceil(heading);
    } else {
        float heading = g_rails[rail].heading;
        candidates[candidate_count].heading = (int)floor(heading);
    }
    candidates[candidate_count].radius = 0.0f;
    candidates[candidate_count].object = -1;
    candidates[candidate_count].moving = 0;
    candidate_count++;
}

// FUNCTION: SPEL 0x449de0
void get_box(int object, Candidate *c)
{
    int mesh = object_mesh(object);
    c->corners[0] = d3d_meshes[mesh].box[0];
    c->corners[1] = d3d_meshes[mesh].box[1];
    c->corners[2] = d3d_meshes[mesh].box[5];
    c->corners[3] = d3d_meshes[mesh].box[4];
    c->pos = d3d_objects[vehicles[object].d3d].pos;
    if (d3d_objects[vehicles[object].d3d].yaw > 0.0f)
        c->heading = (int)ceil(d3d_objects[vehicles[object].d3d].yaw);
    else
        c->heading = (int)floor(d3d_objects[vehicles[object].d3d].yaw);
    c->radius = d3d_meshes[mesh].get_radius();
    c->object = object;
    c->moving = 1;
}

// The square a vehicle can be in after dt seconds.
// FUNCTION: SPEL 0x449f50
void reach(int object, D3DVECTOR *box, float dt)
{
    D3DVECTOR pos = d3d_objects[vehicles[object].d3d].pos;
    float way = (vehicles[object].lateral * dt * 10.0f);
    float r = d3d_meshes[object_mesh(object)].get_radius() * 1.2f;
    box[0].x = (pos.x - r);
    box[0].y = 0.0f;
    box[0].z = pos.z - r;
    box[1].x = pos.x + (r + way);
    box[1].y = 0.0f;
    box[1].z = pos.z + (r + way);
}

// FUNCTION: SPEL 0x44a010
void collect_candidates(int object)
{
    int chunk = vehicles[object].chunk;
    int i;
    if (!vehicles[object].f38)
        for (i = -1; i < 2; i++) {
            int c = wrap_chunk(chunk + i);
            int n = chunks[c].fe0;
            for (int j = 0; j < n; j++)
                add_rail_candidate(c, j);
        }
    for (i = 0; i < 500; i++)
        if (physics_list[i].used && physics_list[i].object != object
            && chunk_distance(vehicles[object].chunk, vehicles[physics_list[i].object].chunk) < 10)
            add_vehicle_candidate(physics_list[i].object);
}

// FUNCTION: SPEL 0x44aef0
void rotated_corners(D3DVECTOR *to, const Candidate *c)
{
    float s = sine(c->heading);
    float co = cosine(c->heading);
    to[0].x = c->corners[0].x * co - c->corners[0].z * s;
    to[0].z = c->corners[0].x * s + c->corners[0].z * co;
    to[1].x = c->corners[1].x * co - c->corners[1].z * s;
    to[1].z = c->corners[1].x * s + c->corners[1].z * co;
    to[2].x = c->corners[2].x * co - c->corners[2].z * s;
    to[2].z = c->corners[2].x * s + c->corners[2].z * co;
    to[3].x = c->corners[3].x * co - c->corners[3].z * s;
    to[3].z = c->corners[3].x * s + c->corners[3].z * co;
}

// Can box b touch box a on its way?
// FUNCTION: SPEL 0x44ab40
int may_touch(const D3DVECTOR *a, const D3DVECTOR *b, const D3DVECTOR *move)
{
    D3DVECTOR low, high;
    low.x = 9999.9f;
    low.z = 9999.9f;
    high.x = -9999.9f;
    high.z = -9999.9f;
    for (int i = 0; i < 4; i++) {
        D3DVECTOR p = b[i];
        D3DVECTOR q = *move + p;
        if (p.x < low.x)
            low.x = p.x;
        if (p.x > high.x)
            high.x = p.x;
        if (p.z < low.z)
            low.z = p.z;
        if (p.z > high.z)
            high.z = p.z;
        if (q.x < low.x)
            low.x = q.x;
        if (q.x > high.x)
            high.x = q.x;
        if (q.z < low.z)
            low.z = q.z;
        if (q.z > high.z)
            high.z = q.z;
    }
    high.z += 1.0f;
    low.x -= 1.0f;
    high[0] += 1.0f;
    low.z -= 1.0f;
    if (high.x < a[0].x)
        return 0;
    if (low.x > a[1].x)
        return 0;
    if (high.z < a[0].z)
        return 0;
    if (low.z > a[2].z)
        return 0;
    return 1;
}

// The part of the way from p to q before it reaches a box, 1 when it does not.
// FUNCTION: SPEL 0x44b480
float clip_way(D3DVECTOR p, D3DVECTOR q, D3DVECTOR low, D3DVECTOR high, int *side)
{
    float dx = q.x - p.x;
    float dz = q.z - p.z;
    if (dx != 0.0f || dz != 0.0f) {
        int inside = side_in_box(p, low, high);
        if (inside != -1) {
            if (side_in_box(q, low, high) != -1) {
                *side = inside;
                return 0.0f;
            }
            return 1.0f;
        }
        float from = 0.0f, to = 1.0f, last = 0.0f;
        if (clip_parameter(dx, low.x - p.x, &from, &to)) {
            if (from != last) {
                last = from;
                *side = 3;
            }
            if (clip_parameter(-dx, p.x - high.x, &from, &to)) {
                if (from != last) {
                    last = from;
                    *side = 1;
                }
                if (clip_parameter(dz, low.z - p.z, &from, &to)) {
                    if (from != last) {
                        last = from;
                        *side = 0;
                    }
                    if (clip_parameter(-dz, p.z - high.z, &from, &to)) {
                        if (from != last)
                            *side = 2;
                        if (from > 0.0f)
                            return from;
                    }
                }
            }
        }
    }
    return 1.0f;
}

// FUNCTION: SPEL 0x44b6f0
float clip_corners(const D3DVECTOR *b, const D3DVECTOR *a, D3DVECTOR move, int *corner, int *side)
{
    float best = 1e8f;
    int found = -1;
    int s;
    D3DVECTOR low, high;
    low.x = a[0].x;
    low.z = a[0].z;
    high.x = a[1].x;
    high.z = a[2].z;
    for (int i = 0; i < 4; i++) {
        int edge;
        float t = clip_way(b[i], b[i] + move, low, high, &edge);
        if (t < best) {
            best = t;
            found = i;
            s = edge;
        }
    }
    if (best < 1.0f) {
        trace("clip min = %f col_point = %d col_edge = %d\n", best, found, s);
        *corner = found;
        *side = s;
        return best;
    }
    trace("NO CLIP\n");
    *corner = -1;
    *side = 0;
    return best;
}

// The part of its way that box b can go before a corner of it touches box a.
// FUNCTION: SPEL 0x44a520
float sweep(const Candidate *a, const Candidate *b, const D3DVECTOR *move)
{
    D3DVECTOR ca[4], cb[4];
    int corner, side;
    copy_corners(ca, a->corners);
    rotated_corners(cb, b);
    D3DVECTOR d;
    d = b->pos - a->pos;
    move_corners(cb, &d);
    rotate_corners(cb, -a->heading);
    if (!may_touch(ca, cb, move))
        return 1.0f;
    float t = clip_corners(cb, ca, *move, &corner, &side);
    if (corner != -1) {
        hit_record.hit = 1;
        hit_record.point = b->corners[corner];
        hit_record.side = side;
    }
    if (t > 1.0f || t < 0.0f)
        fatal_error("%s[%d] : Clip cannot be [%f]\n", "bbox.cpp", 359, t);
    return t;
}

// Is a corner of box b inside box a?
// FUNCTION: SPEL 0x44acf0
int corner_inside(const Candidate *a, const Candidate *b)
{
    D3DVECTOR ca[4], cb[4];
    copy_corners(ca, a->corners);
    rotated_corners(cb, b);
    D3DVECTOR d;
    d = b->pos - a->pos;
    move_corners(cb, &d);
    rotate_corners(cb, -a->heading);
    for (int i = 0; i < 4; i++)
        if (cb[i].x > ca[0].x && cb[i].x < ca[1].x && cb[i].z > ca[0].z && cb[i].z < ca[2].z) {
            hit_record.hit = 1;
            hit_record.side = 0;
            hit_record.point = cb[i];
            return 1;
        }
    return 0;
}

// Does a corner of a turned box cross a line at a distance?
// FUNCTION: SPEL 0x44aa70
int crosses(float distance, int turn, int corner, int turned, float radius, int side)
{
    if (distance <= radius) {
        int angle = (side - turn - corner - turned) & angle_mask;
        float s = sine(angle);
        float c = cosine(angle);
        if (c == 0.0f)
            return 0;
        float h = s / c * distance;
        if (h == 0.0f)
            return 0;
        angle -= (int)(((radius * radius) - distance * distance) / (h * h) * angle);
        return angle < 0;
    }
    return 0;
}

// The normal of a side of a box, turned by an angle.
// FUNCTION: SPEL 0x44b860
void side_normal(D3DVECTOR *to, int side, const Candidate *c, int angle)
{
    int next = side + 1;
    if (next >= 4)
        next = 0;
    D3DVECTOR d;
    d = c->corners[next] - c->corners[side];
    float length = (float)sqrt(d.x * d.x + d.z * d.z);
    if (length == 0.0f)
        fatal_error("%s[%d] : Division by zero\n", "bbox.cpp", 971);
    d.x /= length;
    d.z /= length;
    D3DVECTOR turned;
    turned.x = cosine(angle) * d.x - sine(angle) * d.z;
    to->x = (sine(angle) * d.x + cosine(angle) * d.z);
    to->y = 0.0f;
    to->z = -turned.x;
}

// The speed of a point of something that turns.
inline D3DVECTOR turning_speed(const D3DVECTOR &r, float w)
{
    D3DVECTOR v;
    v.x = -r.z * w;
    v.y = 0.0f;
    v.z = r.x * w;
    return v;
}

// The direction against which a point of a vehicle moves.
// FUNCTION: SPEL 0x44b980
void against_velocity(D3DVECTOR *to, int object, const D3DVECTOR *point)
{
    D3DVECTOR r = *point * 0.1f;
    float w = vehicles[object].yaw_rate;
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral + turning_speed(r, w);
    *to = -v;
    float length = (float)sqrt(to->x * to->x + to->z * to->z);
    if (length != 0.0f) {
        to->x /= length;
        to->y = 0.0f;
        to->z /= length;
    } else {
        to->x = 0.0f;
        to->y = 0.0f;
        to->z = 0.0f;
    }
}

// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;
// GLOBAL: SPEL 0x49b014
extern float angle_units;

// Does box b, turned by an angle, run a corner into a side of box a? The turned corners are not used.
// FUNCTION: SPEL 0x44a6a0
int turns_into(const Candidate *a, const Candidate *b, float turned)
{
    D3DVECTOR own[4], turned_box[4], corners[4];
    D3DVECTOR move, rotated;
    int angles[4];
    int hit = 0;
    copy_corners(own, b->corners);
    for (int i = 0; i < 4; i++)
        angles[i] = (int)((atan2(own[i].z, own[i].x) - pi * 0.5f) * angle_units / two_pi) & angle_mask;
    copy_corners(corners, a->corners);
    rotated_corners(turned_box, b);
    move = b->pos - a->pos;
    move_corners(turned_box, &move);
    rotate_corners(turned_box, -a->heading);
    int turn = b->heading - a->heading;
    rotate_point(&rotated, &move, -a->heading);
    double z = rotated.z;
    float front = z - corners[0].z;
    float right = rotated.x - corners[1].x;
    double z2 = rotated.z;
    float back = z2 - corners[2].z;
    float left = rotated.x - corners[0].x;
    float reach = b->radius * 1.2f;
    float reach2;
    reach2 = reach * reach;
    if ((front > 0.0f && back < 0.0f) || front * front < reach2 || back * back < reach2) {
        if (crosses(left, angles[3], turn, (int)turned, b->radius * 1.2f, angle_steps / 4) == 1)
            hit = 1;
        if (crosses(left, angles[0], turn, (int)turned, b->radius * 1.2f, angle_steps / 4) == 1)
            hit = 1;
        if (crosses(right, angles[3], turn, (int)turned, b->radius * 1.2f, angle_steps / 4) == 1)
            hit = 1;
        if (crosses(right, angles[0], turn, (int)turned, b->radius * 1.2f, angle_steps / 4) == 1)
            hit = 1;
    }
    if ((left > 0.0f && right < 0.0f) || left * left < reach2 || right * right < reach2) {
        if (crosses(front, angles[3], turn, (int)turned, b->radius * 1.2f, angle_steps / 2) == 1)
            hit = 1;
        if (crosses(front, angles[0], turn, (int)turned, b->radius * 1.2f, angle_steps / 2) == 1)
            hit = 1;
        if (crosses(back, angles[3], turn, (int)turned, b->radius * 1.2f, angle_steps / 2) == 1)
            hit = 1;
        if (crosses(back, angles[0], turn, (int)turned, b->radius * 1.2f, angle_steps / 2) == 1)
            hit = 1;
    }
    return hit;
}
