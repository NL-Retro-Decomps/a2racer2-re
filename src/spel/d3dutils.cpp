// d3dutils.cpp: rows of matrices. The file's name is in the library's messages; the functions'
// names are ours.
#include "spel.h"

struct Matrix4 {
    float m[16];
};
// The unit matrix.
// GLOBAL: SPEL 0x4ea468
extern Matrix4 identity;

// FUNCTION: SPEL 0x45e1b0
D3DVECTOR matrix_row0(const float *m)
{
    D3DVECTOR v;
    v.x = m[0];
    v.y = m[1];
    v.z = m[2];
    return v;
}

// FUNCTION: SPEL 0x45e1f0
D3DVECTOR matrix_row1(const float *m)
{
    D3DVECTOR v;
    v.x = m[4];
    v.y = m[5];
    v.z = m[6];
    return v;
}

// FUNCTION: SPEL 0x45e230
D3DVECTOR matrix_row2(const float *m)
{
    D3DVECTOR v;
    v.x = m[8];
    v.y = m[9];
    v.z = m[10];
    return v;
}

// FUNCTION: SPEL 0x45e270
void set_matrix_row0(float *m, float x, float y, float z)
{
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

// FUNCTION: SPEL 0x45e290
void set_matrix_row1(float *m, float x, float y, float z)
{
    m[4] = x;
    m[5] = y;
    m[6] = z;
}

// FUNCTION: SPEL 0x45e2b0
void set_matrix_row2(float *m, float x, float y, float z)
{
    m[8] = x;
    m[9] = y;
    m[10] = z;
}

// FUNCTION: SPEL 0x45e370
Matrix4 scale_matrix(float s)
{
    Matrix4 m = identity;
    m.m[0] = s;
    m.m[5] = s;
    m.m[10] = s;
    return m;
}
