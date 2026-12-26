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
inline float sine(int angle)
{
    angle &= angle_mask;
    float f = sin_table[angle];
    return f;
}
inline float cosine(int angle)
{
    angle &= angle_mask;
    float f = cos_table[angle];
    return f;
}
// FUNCTION: SPEL 0x44b360
int smallest_of_4(const float *v);
// The screen, by the two methods used here.
struct ScreenSurface {
    virtual void __stdcall m00() = 0;
    virtual void __stdcall m04() = 0;
    virtual void __stdcall m08() = 0;
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual long __stdcall GetDC(void **dc) = 0;     // +0x44
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall ReleaseDC(void *dc) = 0;  // +0x68
};
// GLOBAL: SPEL 0x4eabdc
extern ScreenSurface *front_buffer;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
#define RGB(r, g, b) \
    ((unsigned long)(unsigned char)(r) | ((unsigned long)(unsigned char)(g) << 8) | ((unsigned long)(unsigned char)(b) << 16))
extern "C" {
__declspec(dllimport) void *__stdcall CreatePen(int style, int width, unsigned long colour);
__declspec(dllimport) void *__stdcall SelectObject(void *dc, void *object);
__declspec(dllimport) int __stdcall MoveToEx(void *dc, int x, int y, void *old);
__declspec(dllimport) int __stdcall LineTo(void *dc, int x, int y);
__declspec(dllimport) int __stdcall DeleteObject(void *object);
}

// A vector whose constructor does nothing; the name is ours.
D3DVECTOR rail_origin;
// SYNTHETIC: SPEL 0x448e10
// $E10
// SYNTHETIC: SPEL 0x448e20
// $E9

// FUNCTION: SPEL 0x44ae10
void rotate_point(D3DVECTOR *to, const D3DVECTOR *from, int angle)
{
    to->x = cosine(angle) * from->x - sine(angle) * from->z;
    to->y = 0.0f;
    float x = sine(angle) * from->x;
    float sum = x + cosine(angle) * from->z;
    to->z = sum;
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

// Draws a side of a box on the screen, seen from above, when all of it is on it.
// FUNCTION: SPEL 0x44b0c0
void clip_edge(D3DVECTOR *a, D3DVECTOR *b, int red, int green, int blue)
{
    D3DVECTOR p, q;
    p.x = a->x - -320.0f;
    p.z = 240.0f - a->z;
    q.x = b->x - -320.0f;
    q.z = 240.0f - b->z;
    if (p.x < display_width && q.x < display_width && p.z < display_height && q.z < display_height
        && p.x >= 0.0f && q.x >= 0.0f && p.z >= 0.0f && q.z >= 0.0f) {
        void *pen = CreatePen(0, 0, RGB(red, green, blue));
        void *dc;
        if (front_buffer->GetDC(&dc) == 0) {
            SelectObject(dc, pen);
            MoveToEx(dc, (int)p.x, (int)p.z, 0);
            LineTo(dc, (int)q.x, (int)q.z);
            front_buffer->ReleaseDC(dc);
        }
        DeleteObject(pen);
    }
}

// FUNCTION: SPEL 0x44b260
void clip_edges(D3DVECTOR *corners, int red, int green, int blue)
{
    for (int i = 0; i < 4; i++) {
        int next = i + 1;
        if (next >= 4)
            next = 0;
        clip_edge(&corners[i], &corners[next], red, green, blue);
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
    float x = v.x * c - v.z * s;
    v.z = s * v.x + c * v.z;
    v.x = x;
    return v;
}

// GLOBAL: SPEL 0x4e6760
extern Contact contact_record;
// GLOBAL: SPEL 0x4e6788
extern float impact;

inline D3DVECTOR &operator-=(D3DVECTOR &v1, const D3DVECTOR &v2)
{
    v1.x -= v2.x;
    v1.y -= v2.y;
    v1.z -= v2.z;
    return v1;
}
// A vehicle's velocity in its own frame, and its heading.
#define velocity_of(object) (*(D3DVECTOR *)&vehicles[object].lateral)
#define body_of(object) d3d_objects[vehicles[object].d3d]

inline D3DVECTOR &operator*=(D3DVECTOR &v, float s)
{
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

// Throws two vehicles apart: an impulse along the normal, at the point where they hit.
// Not matching yet.
// FUNCTION: SPEL 0x448eb0
void handle_car_contact(Contact *c)
{
    int a = c->a;
    int b = c->b;
    int heading_a = (int)body_of(a).yaw;
    int heading_b = (int)body_of(b).yaw;
    c->point *= 0.1f;
    D3DVECTOR n, ra, va, vb, rb, ua;
    n = rotate_around_y(c->normal, heading_a);
    ra = rotate_around_y(c->point, heading_a);
    va = rotate_around_y(velocity_of(a), heading_a);
    vb = rotate_around_y(velocity_of(b), heading_b);
    rb = ra + (body_of(a).pos - body_of(b).pos) * 0.1f;
    D3DVECTOR across_a, across_b;
    across_a.x = -ra.z;
    across_a.y = 0.0f;
    across_a.z = ra.x;
    across_b.x = -rb.z;
    across_b.y = 0.0f;
    across_b.z = rb.x;
    ua = va + across_a * vehicles[a].yaw_rate;
    vb = vb + across_b * vehicles[b].yaw_rate;
    float arm_a = across_a.x * n.x + across_a.y * n.y + across_a.z * n.z;
    float arm_b = across_b.x * n.x + across_b.y * n.y + across_b.z * n.z;
    rb = vb - ua;
    float into = DotProduct(rb, n);
    float bounce = (vehicles[a].restitution + vehicles[b].restitution) * 0.5f;
    float mass = vehicles[a].inverse_mass + vehicles[b].inverse_mass;
    float j = -(into * (bounce - -1.0));
    if (mass != 0.0f)
        j /= mass;
    impact = j;
    float spin_a = vehicles[a].inverse_inertia * j * arm_a * 0.34f;
    float spin_b = vehicles[b].inverse_inertia * j * arm_b * 0.34f;
    D3DVECTOR push_a, push_b;
    push_a = n * (vehicles[a].inverse_mass * j);
    push_b = n * (vehicles[b].inverse_mass * j);
    if (spin_a > 6.0f)
        spin_a = 6.0f;
    if (spin_a < -6.0f)
        spin_a = -6.0f;
    if (spin_b > 6.0f)
        spin_b = 6.0f;
    if (spin_b < -6.0f)
        spin_b = -6.0f;
    push_a = rotate_around_y(push_a, -heading_a);
    push_b = rotate_around_y(push_b, -heading_b);
    velocity_of(a) += push_a;
    velocity_of(b) -= push_b;
    vehicles[a].yaw_rate += spin_a;
    vehicles[b].yaw_rate -= spin_b;
    vehicles[a].pitch_w -= vehicles[a].inverse_mass * c->normal.z * j * -16.0f;
    vehicles[a].roll_w -= vehicles[a].inverse_mass * j * c->normal.x * 16.0f;
    D3DVECTOR nb = rotate_around_y(n, -heading_b);
    vehicles[b].pitch_w -= vehicles[b].inverse_mass * nb.z * j * 16.0f;
    vehicles[b].roll_w -= vehicles[b].inverse_mass * nb.x * j * -16.0f;
    vehicles[a].f70 = vehicles[b].inverse_mass * j * 1.5f;
    vehicles[b].f70 = vehicles[b].inverse_mass * j * 1.5f;
}

// Throws a vehicle back from a barrier: an impulse along the normal, at the point where it hit.
// Not matching yet.
// FUNCTION: SPEL 0x449570
void handle_wall_contact(Contact *c)
{
    int object = c->a;
    D3DVECTOR n = c->normal;
    D3DVECTOR r = c->point * 0.1f;
    D3DVECTOR across(-r.z, 0.0f, r.x);
    D3DVECTOR v = *(D3DVECTOR *)&vehicles[object].lateral + across * vehicles[object].yaw_rate;
    float into = v.x * n.x + v.z * n.z + 0.0f;
    float arm = r.x * n.z + across.x * n.x + 0.0f;
    float j = -(into * (1.0 + vehicles[object].restitution));
    if (vehicles[object].inverse_mass != 0.0f || vehicles[object].inverse_inertia != 0.0f) {
        if (vehicles[object].inverse_mass != 0.0f)
            j /= vehicles[object].inverse_mass;
        impact = j;
        float spin = vehicles[object].inverse_inertia * j * arm * 0.34f;
        float push = vehicles[object].inverse_mass * j;
        n.x *= push;
        n.y *= push;
        n.z *= push;
        if (spin > 6.0f)
            spin = 6.0f;
        if (spin < -6.0f)
            spin = -6.0f;
        *(D3DVECTOR *)&vehicles[object].lateral += n;
        vehicles[object].yaw_rate += spin;
        vehicles[object].pitch_w -= vehicles[object].inverse_mass * c->normal.z * j * -16.0f;
        vehicles[object].roll_w -= vehicles[object].inverse_mass * j * c->normal.x * 16.0f;
        vehicles[object].f70 = vehicles[object].inverse_mass * j * 1.5f;
    }
}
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
