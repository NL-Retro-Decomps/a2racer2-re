// math3d.cpp: vectors and matrices. The file is named by its __FILE__; the functions' names are
// ours.
#include <math.h>
#include <string.h>

struct Vec {
    float x, y, z;
};
struct Mat {
    float m[16];
};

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

// FUNCTION: SPEL 0x450250
Mat zero_matrix()
{
    Mat m;
    memset(&m, 0, sizeof(m));
    return m;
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

// FUNCTION: SPEL 0x450f60
void mat_position(Vec *to, int unused, const float *m)
{
    to->x = m[12];
    to->y = m[13];
    to->z = m[14];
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
