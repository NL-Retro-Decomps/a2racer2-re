// math3d.cpp: vectors and matrices. The file is named by its __FILE__; the functions' names are
// ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <windows.h>
#include <math.h>
#include <string.h>
#include "math3d.h"

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x49b010
extern int angle_steps;
// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
// GLOBAL: SPEL 0x4eab7c
extern int angle_tables_ready;
// GLOBAL: SPEL 0x4ea468
extern Mat identity;
// GLOBAL: SPEL 0x4ea4b8
extern Mat zero;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
#pragma auto_inline(off)

// FUNCTION: SPEL 0x4501b0
int is_power_of_2(int n)
{
    int count = 0;
    int mask = 1;
    for (int i = 0; i < 32; i++) {
        if (n & mask) {
            count++;
            if (count > 1)
                return 0;
        }
        mask <<= 1;
    }
    return count == 1;
}

// FUNCTION: SPEL 0x4501e0
int lowest_bit(int n)
{
    int count = 0;
    int mask = 1;
    for (int i = 0; i < 32; i++) {
        if (n & mask)
            break;
        count++;
        mask <<= 1;
    }
    return count;
}

// FUNCTION: SPEL 0x450200
Mat identity_matrix()
{
    Mat m;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
            m.m[i][j] = 0;
        m.m[i][i] = 1.0f;
    }
    return m;
}

// FUNCTION: SPEL 0x451f20
void matrix_to_quaternion(Vec *to, const Mat *m);

// FUNCTION: SPEL 0x450250
Mat zero_matrix()
{
    Mat m;
    memset(&m, 0, sizeof(m));
    return m;
}

// The sines and cosines of a turn in n steps.
// FUNCTION: SPEL 0x450280
void init_angle_tables(int n)
{
    if (!is_power_of_2(n))
        fatal_error("nb_table_entries (%d) moet een macht zijn van 2! (256,512,1024,etc)\n", n);
    angle_steps = n;
    angle_units = (float)n;
    angle_mask = n - 1;
    sin_table = (float *)GlobalAlloc(0x40, n * sizeof(float));
    if (!sin_table)
        fatal_error(" %s(%d) : error allocating cos/sin table\n", "MATH3D.CPP", 111);
    cos_table = (float *)GlobalAlloc(0x40, angle_steps * sizeof(float));
    if (!cos_table)
        fatal_error(" %s(%d) : error allocating cos/sin table\n", "MATH3D.CPP", 115);
    for (int i = 0; i < angle_steps; i++) {
        sin_table[i] = (float)sin((float)i / (float)angle_steps * two_pi);
        cos_table[i] = (float)cos((float)i / (float)angle_steps * two_pi);
    }
    angle_tables_ready = 1;
    identity = identity_matrix();
    zero = zero_matrix();
}

// FUNCTION: SPEL 0x4503c0
int direction_to(float x1, float y1, float x2, float y2)
{
    double a;
    if (x1 == x2) {
        if (y1 > y2)
            a = -pi * 0.5;
        else
            a = pi * 0.5;
    } else
        a = atan2(y2 - y1, x2 - x1);
    return (int)(a * 1024.0 / two_pi);
}

// Puts three pairs in the order of their second numbers, the smallest first.
// FUNCTION: SPEL 0x450430
void sort_3_pairs(float *a, float *ka, float *b, float *kb, float *c, float *kc)
{
    if (*ka < *kb) {
        if (*kb < *kc)
            return;
        if (*ka < *kc)
            swap_pairs(b, kb, c, kc);
        else {
            swap_pairs(b, kb, c, kc);
            swap_pairs(a, ka, b, kb);
        }
    } else if (*kb < *kc) {
        if (*ka < *kc)
            swap_pairs(a, ka, b, kb);
        else {
            swap_pairs(a, ka, b, kb);
            swap_pairs(b, kb, c, kc);
        }
    } else
        swap_pairs(a, ka, c, kc);
}

// FUNCTION: SPEL 0x450520
void swap_pairs(float *a, float *b, float *c, float *d)
{
    float ta = *a;
    float tb = *b;
    *a = *c;
    *b = *d;
    *c = ta;
    *d = tb;
}

// FUNCTION: SPEL 0x450550
Vec *vec_normalize(Vec *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;
    if (x == 0.0f && y == 0.0f && z == 0.0f)
        return v;
    float s = 1.0 / sqrt(x * x + y * y + z * z);
    v->x = x * s;
    v->y = y * s;
    v->z = z * s;
    return v;
}

inline float square(const Vec &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

// FUNCTION: SPEL 0x4505e0
void vec_set(Vec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

// FUNCTION: SPEL 0x450600
void vec_copy(Vec *to, const Vec *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

// FUNCTION: SPEL 0x450620
int vec_is(const Vec *v, float x, float y, float z)
{
    if (v->x != x)
        return 0;
    if (v->y != y)
        return 0;
    if (v->z != z)
        return 0;
    return 1;
}

// FUNCTION: SPEL 0x450660
void vec_normalize2(Vec *v)
{
    float d = square(*v);
    if (d != 0.0) {
        float s = 1.0 / sqrt(d);
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

// FUNCTION: SPEL 0x4506e0
int vec_equal(const Vec *a, const Vec *b)
{
    if (a->x != b->x)
        return 0;
    if (a->y != b->y)
        return 0;
    if (a->z != b->z)
        return 0;
    return 1;
}

// FUNCTION: SPEL 0x450720
void vec_scale_by(Vec *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// FUNCTION: SPEL 0x450750
void vec_scale(Vec *to, float s, const Vec *from)
{
    to->x = s * from->x;
    to->y = s * from->y;
    to->z = s * from->z;
}

// FUNCTION: SPEL 0x450780
void vec_negate(Vec *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

// FUNCTION: SPEL 0x4507a0
void vec_negated(Vec *to, const Vec *from)
{
    to->x = -from->x;
    to->y = -from->y;
    to->z = -from->z;
}

// FUNCTION: SPEL 0x4507c0
void mat_copy(Mat *to, const Mat *from)
{
    *to = *from;
}

// FUNCTION: SPEL 0x4507e0
void mat_rotate_x(float *to, int angle, const float *m)
{
    float c = cos_table[angle & angle_mask];
    float s = sin_table[angle & angle_mask];
    to[0] = m[0];
    to[1] = m[1];
    to[2] = m[2];
    to[3] = m[3];
    to[4] = c * m[4] + s * m[8];
    to[5] = c * m[5] + s * m[9];
    to[6] = c * m[6] + s * m[10];
    to[7] = c * m[7] + s * m[11];
    to[8] = c * m[8] - s * m[4];
    to[9] = c * m[9] - s * m[5];
    to[10] = c * m[10] - s * m[6];
    to[11] = c * m[11] - s * m[7];
    to[12] = m[12];
    to[13] = m[13];
    to[14] = m[14];
    to[15] = m[15];
}

// FUNCTION: SPEL 0x450910
void mat_transpose3(float *m)
{
    float t;
    t = m[1];
    m[1] = m[4];
    m[4] = t;
    t = m[2];
    m[2] = m[8];
    m[8] = t;
    t = m[6];
    m[6] = m[9];
    m[9] = t;
}

// FUNCTION: SPEL 0x450940
void mat_rotate_y(float *to, int angle, const float *m)
{
    float s = sin_table[angle & angle_mask];
    float c = cos_table[angle & angle_mask];
    to[0] = c * m[0] + s * m[8];
    to[1] = c * m[1] + s * m[9];
    to[2] = c * m[2] + s * m[10];
    to[3] = c * m[3] + s * m[11];
    to[4] = m[4];
    to[5] = m[5];
    to[6] = m[6];
    to[7] = m[7];
    to[8] = c * m[8] - s * m[0];
    to[9] = c * m[9] - s * m[1];
    to[10] = c * m[10] - s * m[2];
    to[11] = c * m[11] - s * m[3];
    to[12] = m[12];
    to[13] = m[13];
    to[14] = m[14];
    to[15] = m[15];
}

// VC 5.0 orders the operands of + and * partly by the number a name gets (math3d.h). mat_multiply needs one
// name more before it than the functions above, and those below three more again. Which names the game's
// source had there is not known; these stand in for them.
struct Elem32;

// FUNCTION: SPEL 0x450a70
void mat_multiply(float *to, const float *a, const float *b)
{
    to[0] = b[0] * a[0] + b[4] * a[1] + b[8] * a[2] + b[12] * a[3];
    to[1] = b[1] * a[0] + b[5] * a[1] + b[9] * a[2] + b[13] * a[3];
    to[2] = b[2] * a[0] + b[6] * a[1] + b[10] * a[2] + b[14] * a[3];
    to[3] = b[3] * a[0] + b[7] * a[1] + b[11] * a[2] + b[15] * a[3];
    to[4] = b[0] * a[4] + b[4] * a[5] + b[8] * a[6] + b[12] * a[7];
    to[5] = b[1] * a[4] + b[5] * a[5] + b[9] * a[6] + b[13] * a[7];
    to[6] = b[2] * a[4] + b[6] * a[5] + b[10] * a[6] + b[14] * a[7];
    to[7] = b[3] * a[4] + b[7] * a[5] + b[11] * a[6] + b[15] * a[7];
    to[8] = b[0] * a[8] + b[4] * a[9] + b[8] * a[10] + b[12] * a[11];
    to[9] = b[1] * a[8] + b[5] * a[9] + b[9] * a[10] + b[13] * a[11];
    to[10] = b[2] * a[8] + b[6] * a[9] + b[10] * a[10] + b[14] * a[11];
    to[11] = b[3] * a[8] + b[7] * a[9] + b[11] * a[10] + b[15] * a[11];
    to[12] = b[0] * a[12] + b[4] * a[13] + b[8] * a[14] + b[12] * a[15];
    to[13] = b[1] * a[12] + b[5] * a[13] + b[9] * a[14] + b[13] * a[15];
    to[14] = b[2] * a[12] + b[6] * a[13] + b[10] * a[14] + b[14] * a[15];
    to[15] = b[3] * a[12] + b[7] * a[13] + b[11] * a[14] + b[15] * a[15];
}

class c_mesh;
class c_3dobject;
class c_lod;

// The rows' first three numbers only.
// FUNCTION: SPEL 0x450d40
void mat_multiply3(float *to, const float *a, const float *b)
{
    to[0] = b[0] * a[0] + b[4] * a[1] + b[8] * a[2];
    to[1] = b[1] * a[0] + b[5] * a[1] + b[9] * a[2];
    to[2] = b[2] * a[0] + b[6] * a[1] + b[10] * a[2];
    to[4] = b[0] * a[4] + b[4] * a[5] + b[8] * a[6];
    to[5] = b[1] * a[4] + b[5] * a[5] + b[9] * a[6];
    to[6] = b[2] * a[4] + b[6] * a[5] + b[10] * a[6];
    to[8] = b[0] * a[8] + b[4] * a[9] + b[8] * a[10];
    to[9] = b[1] * a[8] + b[5] * a[9] + b[9] * a[10];
    to[10] = b[2] * a[8] + b[6] * a[9] + b[10] * a[10];
}

// FUNCTION: SPEL 0x450e70
void transform_point(Vec *to, const Vec *v, const Mat *m)
{
    to->x = m->m[0][0] * v->x + m->m[1][0] * v->y + m->m[2][0] * v->z + m->m[3][0];
    to->y = m->m[0][1] * v->x + m->m[1][1] * v->y + m->m[2][1] * v->z + m->m[3][1];
    to->z = m->m[0][2] * v->x + m->m[1][2] * v->y + m->m[2][2] * v->z + m->m[3][2];
}

// FUNCTION: SPEL 0x450ef0
void transform_vector(Vec *to, const Vec *v, const Mat *m)
{
    to->x = m->m[0][0] * v->x + m->m[1][0] * v->y + m->m[2][0] * v->z;
    to->y = m->m[0][1] * v->x + m->m[1][1] * v->y + m->m[2][1] * v->z;
    to->z = m->m[0][2] * v->x + m->m[1][2] * v->y + m->m[2][2] * v->z;
}

// FUNCTION: SPEL 0x450f60
void mat_position(Vec *to, int unused, const float *m)
{
    to->x = m[12];
    to->y = m[13];
    to->z = m[14];
}

// Not used by the code we have; its names are needed for vec_dot and vec_add (the compiler orders
// operands by how many names came before). That the game had a helper here is not known.
inline float square_of(float a) { return a * a; }

// FUNCTION: SPEL 0x450f80
void vec_cross(Vec *to, const Vec *a, const Vec *b)
{
    to->x = a->y * b->z - a->z * b->y;
    to->y = a->z * b->x - a->x * b->z;
    to->z = a->x * b->y - a->y * b->x;
}

// FUNCTION: SPEL 0x450fd0
void vec_dot(float *to, const Vec *a, const Vec *b)
{
    *to = b->x * a->x;
    *to += b->y * a->y;
    *to += b->z * a->z;
}

// FUNCTION: SPEL 0x451000
void vec_length(float *to, const Vec *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;
    *to = (float)sqrt(y * y + z * z + x * x);
}

// FUNCTION: SPEL 0x451040
void vec_add(Vec *to, const Vec *a, const Vec *b)
{
    to->x = b->x + a->x;
    to->y = b->y + a->y;
    to->z = b->z + a->z;
}

// FUNCTION: SPEL 0x4517b0
void vec_subtract(Vec *to, const Vec *a, const Vec *b)
{
    to->x = a->x - b->x;
    to->y = a->y - b->y;
    to->z = a->z - b->z;
}

// It writes m[3] and m[7] where m[12] and m[13] belong, and m[11] twice.
// FUNCTION: SPEL 0x451f20
float *mat_transpose(float *to, const float *m)
{
    to[0] = m[0];
    to[1] = m[4];
    to[2] = m[8];
    to[3] = m[3];
    to[4] = m[1];
    to[5] = m[5];
    to[6] = m[9];
    to[7] = m[7];
    to[8] = m[2];
    to[9] = m[6];
    to[10] = m[10];
    to[11] = m[11];
    to[12] = m[3];
    to[13] = m[7];
    to[14] = m[11];
    to[15] = m[15];
    return to;
}

inline void copy3(float *to, const float *v)
{
    to[0] = v[0];
    to[1] = v[1];
    to[2] = v[2];
}

// A matrix whose third row is the direction and whose second is as near to up as can be.
// FUNCTION: SPEL 0x451f90
void mat_look_along(float *m, const float *direction, const float *up)
{
    float u[3];
    float d[3];
    float r[3];
    copy3(u, up);
    copy3(d, direction);
    float dot = u[0] * d[0] + u[1] * d[1] + u[2] * d[2];
    u[0] -= d[0] * dot;
    u[1] -= d[1] * dot;
    u[2] -= d[2] * dot;
    vec_normalize((Vec *)u);
    vec_cross((Vec *)r, (Vec *)u, (Vec *)d);
    copy3(&m[0], r);
    copy3(&m[4], u);
    copy3(&m[8], d);
}

// FUNCTION: SPEL 0x4520a0
float *mat_from_rows(float *to, const float *z, const float *y, const float *x)
{
    float m[16];
    memset(m, 0, sizeof(m));
    m[15] = 1.0f;
    copy3(&m[0], x);
    copy3(&m[4], y);
    copy3(&m[8], z);
    mat_transpose(to, m);
    return to;
}
