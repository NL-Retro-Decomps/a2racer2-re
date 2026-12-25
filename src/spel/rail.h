// rail.h: a crash barrier (rd_rail.cpp). The type's name is in the strings of its array's constructor.
#ifndef RAIL_H
#define RAIL_H
#include "lib3d.h"

class c_rail {
public:
    // FUNCTION: SPEL 0x44c410
    c_rail();
    // FUNCTION: SPEL 0x44c430
    ~c_rail();
    // FUNCTION: SPEL 0x44c440
    void set(D3DVECTOR from, D3DVECTOR to);
    // FUNCTION: SPEL 0x44c500
    void turn(int flip);
    // FUNCTION: SPEL 0x44c5c0
    D3DVECTOR column0();

    D3DVECTOR pos;           // +0x00
    D3DVECTOR along;         // +0x0c from its start to its end
    float heading;           // +0x18 0..4096
    Matrix matrix;           // +0x1c
    float length;            // +0x5c
};
// GLOBAL: SPEL 0x4ea340
extern T_ARRAY<c_rail> g_rails;
#endif
