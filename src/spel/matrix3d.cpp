// matrix3d.cpp: matrices of the 3D library. The file's name is not known; this one and the functions'
// names are ours.
#include <math.h>
#include <string.h>

struct Vec {
    Vec() {}
    float x, y, z;
};
struct Mat {
    float m[4][4];
};
// GLOBAL: SPEL 0x4ea468
extern Mat identity;
// GLOBAL: SPEL 0x4ea4b8
extern Mat zero;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;

#pragma auto_inline(off)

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

// FUNCTION: SPEL 0x450f80
void vec_cross(Vec *to, const Vec *a, const Vec *b)
{
    to->x = a->y * b->z - a->z * b->y;
    to->y = a->z * b->x - a->x * b->z;
    to->z = a->x * b->y - a->y * b->x;
}

// FUNCTION: SPEL 0x45d860
Mat projection_matrix(float near_plane, float far_plane, float fov)
{
    double c = cos(fov * 0.5);
    double s = sin(fov * 0.5);
    double q = s * far_plane / (far_plane - near_plane);
    Mat m = zero;
    m.m[0][0] = (float)c;
    m.m[1][1] = (float)c;
    m.m[2][2] = (float)q;
    m.m[3][2] = (float)(-q * near_plane);
    m.m[2][3] = (float)s;
    m.m[3][3] = 0;
    return m;
}

// FUNCTION: SPEL 0x45df40
Mat rotate_x(float angle)
{
    Mat m = identity;
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    m.m[1][1] = c;
    m.m[2][2] = c;
    m.m[1][2] = -s;
    m.m[2][1] = s;
    return m;
}

// FUNCTION: SPEL 0x45dfa0
Mat rotate_y(float angle)
{
    Mat m = identity;
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    m.m[0][0] = c;
    m.m[2][2] = c;
    m.m[0][2] = s;
    m.m[2][0] = -s;
    return m;
}

// FUNCTION: SPEL 0x45e000
Mat rotate_z(float angle)
{
    Mat m = identity;
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    m.m[0][0] = c;
    m.m[1][1] = c;
    m.m[0][1] = -s;
    m.m[1][0] = s;
    return m;
}

// FUNCTION: SPEL 0x45e060
Mat table_rotate_x(int angle)
{
    float c = cos_table[angle & angle_mask];
    float s = sin_table[angle & angle_mask];
    Mat m = identity;
    m.m[1][1] = c;
    m.m[2][2] = c;
    m.m[1][2] = -s;
    m.m[2][1] = s;
    return m;
}

// FUNCTION: SPEL 0x45e0d0
Mat table_rotate_y(int angle)
{
    float c = cos_table[angle & angle_mask];
    float s = sin_table[angle & angle_mask];
    Mat m = identity;
    m.m[0][0] = c;
    m.m[2][2] = c;
    m.m[0][2] = s;
    m.m[2][0] = -s;
    return m;
}

// FUNCTION: SPEL 0x45e140
Mat table_rotate_z(int angle)
{
    float c = cos_table[angle & angle_mask];
    float s = sin_table[angle & angle_mask];
    Mat m = identity;
    m.m[0][0] = c;
    m.m[1][1] = c;
    m.m[0][1] = -s;
    m.m[1][0] = s;
    return m;
}

// FUNCTION: SPEL 0x45e2d0
Mat translate(float x, float y, float z)
{
    Mat m = identity;
    m.m[3][0] = x;
    m.m[3][1] = y;
    m.m[3][2] = z;
    return m;
}

// FUNCTION: SPEL 0x45e320
Mat translate_by(const Vec &v)
{
    Mat m = identity;
    m.m[3][0] = v.x;
    m.m[3][1] = v.y;
    m.m[3][2] = v.z;
    return m;
}

// FUNCTION: SPEL 0x45e3b0
Mat scale(float x, float y, float z)
{
    Mat m = identity;
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    return m;
}

// FUNCTION: SPEL 0x45e400
Mat scale_by(const Vec &v)
{
    Mat m = identity;
    m.m[0][0] = v.x;
    m.m[1][1] = v.y;
    m.m[2][2] = v.z;
    return m;
}

// FUNCTION: SPEL 0x45e450
Mat multiply(const Mat &a, const Mat &b)
{
    Mat m = zero;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                m.m[i][j] += b.m[i][k] * a.m[k][j];
    return m;
}

// FUNCTION: SPEL 0x45e4e0
Vec multiply_vector(const Vec &v, const Mat &m)
{
    Vec to;
    for (int j = 0; j < 3; j++) {
        (&to.x)[j] = 0;
        for (int k = 0; k < 3; k++)
            (&to.x)[j] += (&v.x)[k] * m.m[k][j];
    }
    return to;
}

// The LU decomposition of "Numerical Recipes in C" (ludcmp and lubksb), counted from 0 and for 4 rows.
// FUNCTION: SPEL 0x45e750
void ludcmp(float a[4][4], int *index, float *d);
// FUNCTION: SPEL 0x45e670
void lubksb(float a[4][4], int *index, float *b);

// FUNCTION: SPEL 0x45e5c0
Mat inverse(const Mat &m)
{
    Mat a = m;
    Mat y;
    int index[4];
    float column[4];
    float d;
    int i, j;
    ludcmp(a.m, index, &d);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++)
            column[i] = 0.0f;
        column[j] = 1.0f;
        lubksb(a.m, index, column);
        for (i = 0; i < 4; i++)
            y.m[i][j] = column[i];
    }
    return y;
}

// FUNCTION: SPEL 0x45e670
void lubksb(float a[4][4], int *index, float *b)
{
    int i, ii = -1, ip, j;
    float sum;
    for (i = 0; i < 4; i++) {
        ip = index[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0)
            for (j = ii; j <= i - 1; j++)
                sum -= a[i][j] * b[j];
        else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++)
            sum -= a[i][j] * b[j];
        b[i] = sum / a[i][i];
    }
}

// FUNCTION: SPEL 0x45e750
void ludcmp(float a[4][4], int *index, float *d)
{
    int i, imax, j, k;
    float big, dum, sum, temp;
    float vv[4];
    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0.0f;
        for (j = 0; j < 4; j++)
            if ((temp = (float)fabs(a[i][j])) > big)
                big = temp;
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            sum = a[i][j];
            for (k = 0; k < i; k++)
                sum -= a[i][k] * a[k][j];
            a[i][j] = sum;
        }
        big = 0.0f;
        for (i = j; i < 4; i++) {
            sum = a[i][j];
            for (k = 0; k < j; k++)
                sum -= a[i][k] * a[k][j];
            a[i][j] = sum;
            if ((dum = vv[i] * (float)fabs(sum)) >= big) {
                big = dum;
                imax = i;
            }
        }
        if (j != imax) {
            for (k = 0; k < 4; k++) {
                dum = a[imax][k];
                a[imax][k] = a[j][k];
                a[j][k] = dum;
            }
            *d = -(*d);
            vv[imax] = vv[j];
        }
        index[j] = imax;
        if (a[j][j] == 0.0f)
            a[j][j] = 1.0e-20f;
        if (j != 3) {
            dum = 1.0f / a[j][j];
            for (i = j + 1; i < 4; i++)
                a[i][j] *= dum;
        }
    }
}

Mat transpose(const Mat &m);

// FUNCTION: SPEL 0x45e550
Vec transform_normal(const Vec &v, const Mat &m)
{
    Mat t = inverse(m);
    t = transpose(t);
    return multiply_vector(v, t);
}

// FUNCTION: SPEL 0x45e970
Mat transpose(const Mat &m)
{
    Mat t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t.m[i][j] = m.m[j][i];
    return t;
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
