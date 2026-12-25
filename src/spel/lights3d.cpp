// lights3d.cpp: the light objects of LIGHT.CPP, by the __FILE__ in the first constructor. The class's
// name c_light is in its message; the others are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <math.h>
#include <float.h>
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

struct Vec {
    float x, y, z;
};
struct Colour {
    float r, g, b;
};
// D3DLIGHT.
struct LightData {
    int size;                // +0x00
    int type;                // +0x04
    float r, g, b, a;        // +0x08
    Vec position;            // +0x18
    Vec direction;           // +0x24
    float range;             // +0x30
    float falloff;           // +0x34
    float attenuation[3];    // +0x38
    float theta;             // +0x44
    float phi;               // +0x48
    int f4c;                 // +0x4c
};
struct IDirect3D_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual long __stdcall CreateLight(void **light, void *outer) = 0;  // +0x10
};
// GLOBAL: SPEL 0x4ea9cc
extern IDirect3D_ *direct_3d;
// GLOBAL: SPEL 0x4eaab0
extern float light_attenuation[3];

class c_light {
public:
    c_light();
    int kind;                // +0x00
    int f04;                 // +0x04
    LightData data;          // +0x08
    void *light;             // +0x58
    int changed;             // +0x5c
};
class PointLight : public c_light {
public:
    PointLight(const Colour &c, const Vec &position);
};
class SpotLight : public c_light {
public:
    SpotLight(const Colour &c, const Vec &position, const Vec &direction, float theta, float phi);
};
class DirectionalLight : public c_light {
public:
    DirectionalLight(const Colour &c, const Vec &direction);
};
class ParallelLight : public c_light {
public:
    ParallelLight(const Colour &c, const Vec &position);
};

// FUNCTION: SPEL 0x44e620
c_light::c_light()
{
    kind = 0;
    light = 0;
    memset(&data, 0, sizeof(data));
    data.size = sizeof(data);
    long result = direct_3d->CreateLight(&light, 0);
    if (result)
        fatal_error(" %s(%d) : c_light error creating light : %s\n", "LIGHT.CPP", 126, d3d_error(result));
    f04 = 2;
    data.attenuation[0] = light_attenuation[0];
    data.attenuation[1] = light_attenuation[1];
    data.attenuation[2] = light_attenuation[2];
    data.range = (float)sqrt(FLT_MAX);
    changed = 1;
    data.f4c = 1;
    data.position.x = 0;
    data.position.y = 0;
    data.position.z = 0;
}

// FUNCTION: SPEL 0x44e6f0
PointLight::PointLight(const Colour &c, const Vec &position)
{
    kind = 1;
    data.type = 1;
    data.r = c.r;
    data.g = c.g;
    data.b = c.b;
    data.position.x = position.x;
    data.position.y = position.y;
    data.position.z = position.z;
    changed = 1;
}

// FUNCTION: SPEL 0x44e740
SpotLight::SpotLight(const Colour &c, const Vec &position, const Vec &direction, float theta, float phi)
{
    kind = 2;
    data.type = 2;
    data.r = c.r;
    data.g = c.g;
    data.b = c.b;
    data.position.x = position.x;
    data.position.y = position.y;
    data.position.z = position.z;
    data.direction.x = direction.x;
    data.direction.y = direction.y;
    data.direction.z = direction.z;
    data.theta = theta;
    data.phi = phi;
    changed = 1;
}

// FUNCTION: SPEL 0x44e7b0
DirectionalLight::DirectionalLight(const Colour &c, const Vec &direction)
{
    kind = 4;
    data.type = 3;
    data.r = c.r;
    data.g = c.g;
    data.b = c.b;
    data.direction.x = direction.x;
    data.direction.y = direction.y;
    data.direction.z = direction.z;
    changed = 1;
}

// FUNCTION: SPEL 0x44e800
ParallelLight::ParallelLight(const Colour &c, const Vec &position)
{
    kind = 3;
    data.type = 4;
    data.r = c.r;
    data.g = c.g;
    data.b = c.b;
    data.position.x = position.x;
    data.position.y = position.y;
    data.position.z = position.z;
    changed = 1;
}
