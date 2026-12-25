// di_kinds.cpp: the kinds of force feedback effect, and the global DirectInput object. The file's
// name is not known; this one and the methods' names are ours.
#include <string.h>
#include "di_list.h"

// Built without /Ob2.
#pragma auto_inline(off)

// A constant force: DICONSTANTFORCE behind the effect.
class DIConstantEffect : public DIEffect {
public:
    DIConstantEffect();
    DIConstantEffect(int n);
    DIConstantEffect(int n, int duration);
    void set_magnitude(int n);

    int magnitude;               // +0x174
};

// A periodic force: DIPERIODIC behind the effect.
class DIPeriodicEffect : public DIEffect {
public:
    DIPeriodicEffect();
    DIPeriodicEffect(int duration);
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

// An effect with nothing of its own; kind 6.
class DIPlainEffect : public DIEffect {
public:
    DIPlainEffect();
    DIPlainEffect(int duration);
};

// SYNTHETIC: SPEL 0x436380
// $E6
// SYNTHETIC: SPEL 0x436390
// $E3
// SYNTHETIC: SPEL 0x4363a0
// $E5
// SYNTHETIC: SPEL 0x4363b0
// $E4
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


// SYNTHETIC: SPEL 0x4358a0
// ??0DIEffect@@QAE@XZ
DIEffect::DIEffect()
{
    created = 0;
    axis_count = 0;
    memset(&parameters, 0, sizeof(parameters));
    memset(&envelope, 0, sizeof(envelope));
    envelope.dwSize = sizeof(DIENVELOPE);
    memset(axes, 0, sizeof(axes));
    memset(direction, 0, sizeof(direction));
    parameters.dwSize = sizeof(DIEFFECT);
    parameters.dwSamplePeriod = 0;
    parameters.dwTriggerButton = -1;
    parameters.dwTriggerRepeatInterval = 0;
    parameters.dwGain = 7500;
    parameters.dwFlags = 0x12;
    parameters.rgdwAxes = axes;
    parameters.rglDirection = direction;
    parameters.lpEnvelope = 0;
    kind = 0;
    live = -1;
}

// FUNCTION: SPEL 0x435940
DIEffect::~DIEffect()
{
    release();
}

// The offsets are DIJOYSTATE's.
// FUNCTION: SPEL 0x435c00
void DIEffect::set_axes(int set)
{
    int n = 0;
    if (set & 1)
        axes[n++] = 0;
    if (set & 2)
        axes[n++] = 4;
    if (set & 4)
        axes[n++] = 8;
    if (set & 8)
        axes[n++] = 12;
    if (set & 16)
        axes[n++] = 16;
    if (set & 32)
        axes[n++] = 20;
    axis_count = n;
    parameters.cAxes = n;
    axes_set = set;
    if (live == 1)
        set_parameters(flags | 0x20);
}

// SYNTHETIC: SPEL 0x435cc0
// ?set_direction@DIEffect@@QAEXMMM@Z
void DIEffect::set_direction(float x, float y, float z)
{
    int n = 0;
    memset(direction, 0, sizeof(direction));
    if (axes_set & 1)
        direction[n++] = (int)x;
    if (axes_set & 2)
        direction[n++] = (int)y;
    if (axes_set & 4)
        direction[n++] = (int)z;
    if (axes_set & 8)
        direction[n++] = (int)x;
    if (axes_set & 16)
        direction[n++] = (int)y;
    if (axes_set & 32)
        direction[n++] = (int)z;
    if (live == 1)
        set_parameters(flags | 0x40);
}

// SYNTHETIC: SPEL 0x435d80
// ?set_direction@DIEffect@@QAEXHHH@Z
void DIEffect::set_direction(int x, int y, int z)
{
    int n = 0;
    memset(direction, 0, sizeof(direction));
    if (axes_set & 1)
        direction[n++] = x;
    if (axes_set & 2)
        direction[n++] = y;
    if (axes_set & 4)
        direction[n++] = z;
    if (axes_set & 8)
        direction[n++] = x;
    if (axes_set & 16)
        direction[n++] = y;
    if (axes_set & 32)
        direction[n++] = z;
    if (live == 1)
        set_parameters(flags | 0x40);
}

// SYNTHETIC: SPEL 0x435e20
// ?set_direction@DIEffect@@QAEXHHHHHH@Z
void DIEffect::set_direction(int a, int b, int c, int d, int e, int f)
{
    int n = 0;
    memset(direction, 0, sizeof(direction));
    if (axes_set & 1)
        direction[n++] = a;
    if (axes_set & 2)
        direction[n++] = b;
    if (axes_set & 4)
        direction[n++] = c;
    if (axes_set & 8)
        direction[n++] = d;
    if (axes_set & 16)
        direction[n++] = e;
    if (axes_set & 32)
        direction[n++] = f;
    if (live == 1)
        set_parameters(flags | 0x40);
}

// SYNTHETIC: SPEL 0x435ee0
// ??0DIConstantEffect@@QAE@XZ
DIConstantEffect::DIConstantEffect()
{
    kind = 2;
    envelope.dwSize = sizeof(DIENVELOPE);
    envelope.dwAttackLevel = 0;
    envelope.dwAttackTime = 0;
    envelope.dwFadeLevel = 0;
    envelope.dwFadeTime = 0;
    magnitude = 10000;
    parameters.dwFlags = 0x12;
    parameters.lpEnvelope = &envelope;
    parameters.cbTypeSpecificParams = 4;
    parameters.lpvTypeSpecificParams = &magnitude;
    parameters.dwDuration = 1000000;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x435f70
// ??0DIConstantEffect@@QAE@H@Z
DIConstantEffect::DIConstantEffect(int n)
{
    kind = 2;
    envelope.dwSize = sizeof(DIENVELOPE);
    envelope.dwAttackLevel = 0;
    envelope.dwAttackTime = 0;
    envelope.dwFadeLevel = 0;
    envelope.dwFadeTime = 0;
    magnitude = n;
    parameters.lpEnvelope = &envelope;
    parameters.cbTypeSpecificParams = 4;
    parameters.lpvTypeSpecificParams = &magnitude;
    parameters.dwDuration = 1000000;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x436000
// ??0DIConstantEffect@@QAE@HH@Z
DIConstantEffect::DIConstantEffect(int n, int duration)
{
    kind = 2;
    magnitude = n;
    parameters.cbTypeSpecificParams = 4;
    parameters.lpvTypeSpecificParams = &magnitude;
    parameters.dwDuration = duration;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x4360a0
// ??0DIPeriodicEffect@@QAE@XZ
DIPeriodicEffect::DIPeriodicEffect()
{
    kind = 1;
    envelope.dwSize = sizeof(DIENVELOPE);
    envelope.dwAttackLevel = 0;
    envelope.dwAttackTime = 30000;
    envelope.dwFadeLevel = 0;
    envelope.dwFadeTime = 30000;
    magnitude = 10000;
    offset = 0;
    phase = 0;
    period = 1000000;
    parameters.dwFlags = 0x12;
    parameters.lpEnvelope = &envelope;
    parameters.cbTypeSpecificParams = 16;
    parameters.lpvTypeSpecificParams = &magnitude;
    parameters.dwDuration = 1000000;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x436140
// ??0DIPeriodicEffect@@QAE@H@Z
DIPeriodicEffect::DIPeriodicEffect(int duration)
{
    kind = 1;
    envelope.dwSize = sizeof(DIENVELOPE);
    envelope.dwAttackLevel = 0;
    envelope.dwAttackTime = 30000;
    envelope.dwFadeLevel = 0;
    envelope.dwFadeTime = 30000;
    magnitude = 10000;
    offset = 0;
    phase = 0;
    period = 1000000;
    parameters.lpEnvelope = &envelope;
    parameters.cbTypeSpecificParams = 16;
    parameters.lpvTypeSpecificParams = &magnitude;
    parameters.dwDuration = duration;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x4362a0
// ??0DIPlainEffect@@QAE@XZ
DIPlainEffect::DIPlainEffect()
{
    kind = 6;
    parameters.dwFlags = 0x12;
    parameters.lpEnvelope = 0;
    parameters.cbTypeSpecificParams = 0;
    parameters.lpvTypeSpecificParams = 0;
    parameters.dwDuration = 1000000;
    set_axes(3);
}

// SYNTHETIC: SPEL 0x436310
// ??0DIPlainEffect@@QAE@H@Z
DIPlainEffect::DIPlainEffect(int duration)
{
    kind = 6;
    parameters.dwFlags = 0x12;
    parameters.lpEnvelope = 0;
    parameters.cbTypeSpecificParams = 0;
    parameters.lpvTypeSpecificParams = 0;
    parameters.dwDuration = duration;
    set_axes(3);
}
