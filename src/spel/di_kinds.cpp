// di_kinds.cpp: the kinds of force feedback effect, and the global DirectInput object. The file's
// name is not known; this one and the methods' names are ours.
#include <string.h>
#include "di_dev.h"

// Built without /Ob2.
#pragma auto_inline(off)

// A constant force: DICONSTANTFORCE behind the effect.
class DIConstantEffect : public DIEffect {
public:
    void set_magnitude(int n);

    int magnitude;               // +0x174
};

// A periodic force: DIPERIODIC behind the effect.
class DIPeriodicEffect : public DIEffect {
public:
    void set_magnitude(int n);
    void set_period(int n);
    void set_phase(int n);
    void set_offset(int n);

    int magnitude;               // +0x174
    int offset;                  // +0x178
    int phase;                   // +0x17c
    int period;                  // +0x180
};

// FUNCTION: SPEL 0x435c80
void DIEffect::set_direction(int n)
{
    memset(direction, 0, sizeof(direction));
    direction[0] = n;
    if (live == 1)
        set_parameters(flags | 0x40);
}

// FUNCTION: SPEL 0x435ec0
void DIEffect::set_all_parameters()
{
    set_parameters(flags | 0x1ff);
}

// FUNCTION: SPEL 0x436070
void DIConstantEffect::set_magnitude(int n)
{
    magnitude = n;
    if (live == 1)
        set_parameters(flags | 0x100);
}

// FUNCTION: SPEL 0x4361e0
void DIPeriodicEffect::set_magnitude(int n)
{
    magnitude = n;
    if (live == 1)
        set_parameters(flags | 0x100);
}

// FUNCTION: SPEL 0x436210
void DIPeriodicEffect::set_period(int n)
{
    period = n;
    if (live == 1)
        set_parameters(flags | 0x100);
}

// FUNCTION: SPEL 0x436240
void DIPeriodicEffect::set_phase(int n)
{
    phase = n;
    if (live == 1)
        set_parameters(flags | 0x100);
}

// FUNCTION: SPEL 0x436270
void DIPeriodicEffect::set_offset(int n)
{
    offset = n;
    if (live == 1)
        set_parameters(flags | 0x100);
}

// SYNTHETIC: SPEL 0x436380
// $E4
// SYNTHETIC: SPEL 0x436390
// $E1
// SYNTHETIC: SPEL 0x4363a0
// $E3
// SYNTHETIC: SPEL 0x4363b0
// $E2
// GLOBAL: SPEL 0x4e4810
DIInput di_input;

// FUNCTION: SPEL 0x4363c0
void init_input(void *window)
{
    di_input.init(window);
}

// FUNCTION: SPEL 0x4363d0
void close_input()
{
    di_input.close();
}

// A DIDEVICEOBJECTINSTANCE of 316 bytes with three numbers behind it.
class DIObjectInfo {
public:
    DIObjectInfo();
    ~DIObjectInfo();
    char pad00[0x13c];
    int f13c;
    int f140;
    int f144;
};

// FUNCTION: SPEL 0x43c800
DIObjectInfo::DIObjectInfo()
{
    f140 = -1;
    f13c = -1;
    f144 = -1;
}

// FUNCTION: SPEL 0x43c820
DIObjectInfo::~DIObjectInfo()
{
}

// A DIEFFECTINFO of 292 bytes with three numbers behind it.
class DIEffectKind {
public:
    DIEffectKind();
    ~DIEffectKind();
    char pad00[0x124];
    int f124;
    int f128;
    int f12c;
};

// FUNCTION: SPEL 0x43d3c0
DIEffectKind::DIEffectKind()
{
    f128 = -1;
    f124 = -1;
    f12c = -1;
}

// FUNCTION: SPEL 0x43d3e0
DIEffectKind::~DIEffectKind()
{
}
