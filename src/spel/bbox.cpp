// bbox.cpp: the collision candidates and small helpers of the bounding boxes. The file is named by
// its __FILE__; the names are ours.
#include "spel.h"

#pragma auto_inline(off)

// The collision record; its first number says whether there is a contact.
// GLOBAL: SPEL 0x4e6760
extern int contact;
// GLOBAL: SPEL 0x4ea2f0
extern int candidate_count;

struct Candidate {
    D3DVECTOR corners[4];
    char pad30[0x1c];
};
// SYNTHETIC: SPEL 0x448440
// ??0D3DVECTOR@@QAE@XZ
// SYNTHETIC: SPEL 0x4499f0
// $E10
// SYNTHETIC: SPEL 0x449a00
// $E9
// GLOBAL: SPEL 0x4e6790
Candidate candidates[200];

// FUNCTION: SPEL 0x4499c0
void fn_4499c0()
{
}

// FUNCTION: SPEL 0x4499d0
void clear_contact()
{
    contact = 0;
}

// FUNCTION: SPEL 0x4499e0
int get_contact()
{
    return contact;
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
        corners[i].x += by->x;
        corners[i].y += by->y;
        corners[i].z += by->z;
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
