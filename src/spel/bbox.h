// bbox.h: the boxes that vehicles and barriers hit each other with (bbox.cpp). The names are ours.
#ifndef BBOX_H
#define BBOX_H
#include "spel.h"

// Where two boxes touch.
struct Hit {
    int hit;                 // +0x00
    D3DVECTOR point;         // +0x04
    float f10, f14, f18, f1c;
    int side;                // +0x20
};
// A box that can be hit, 76 bytes.
struct Candidate {
    D3DVECTOR corners[4];    // +0x00 seen from above, around pos
    D3DVECTOR pos;           // +0x30
    float radius;            // +0x3c
    int object;              // +0x40 -1 for a barrier
    int heading;             // +0x44
    int moving;              // +0x48 1 for a vehicle, 0 for a barrier
};

// The last contact.
struct Contact {
    int hit;                 // +0x00
    int type;                // +0x04 1 between vehicles, 0 with a barrier
    int a;                   // +0x08 the vehicles
    int b;                   // +0x0c
    D3DVECTOR point;         // +0x10
    D3DVECTOR normal;        // +0x1c
};
#endif
