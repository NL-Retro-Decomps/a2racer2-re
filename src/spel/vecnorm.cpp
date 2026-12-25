// vecnorm.cpp: directions and angles (the 3D library's math). The file's name is not known; this one
// and the functions' names are ours.
#include <math.h>

struct Vec {
    float x, y, z;
};
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;
// GLOBAL: SPEL 0x49b01c
extern int sort_sign;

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

struct SortItem {
    float x, y, z;
    float key;               // +0x0c
};

// FUNCTION: SPEL 0x454a60
int compare_keys(const SortItem *a, const SortItem *b)
{
    if (a->key < b->key)
        return sort_sign;
    return -(sort_sign * (a->key != b->key));
}
