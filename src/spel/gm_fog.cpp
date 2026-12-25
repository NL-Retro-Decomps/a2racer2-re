// gm_fog.cpp: the colour of the fog after trigger 16 (0x429ad0). The file's name and the function's
// are ours.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "spel.h"
#include "com.h"

// The parts of d3dev.h that are used here; a name more in that header changes the code of other files.
struct DeviceVtbl {
    char pad00[0x5c];
    long (__stdcall *SetRenderState)(struct Device_ *self, int state, unsigned long value);   // +0x5c
};
struct Device_ {
    DeviceVtbl *lpVtbl;
};
struct D3Device {
    char pad00[0x25c];
    Device_ *device;         // +0x25c
    char pad260[0x1c];
    int fog;                 // +0x27c 1 when there is fog
    int fog_colour;          // +0x280
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);

struct Colour3 {
    float r, g, b;
};
class Material {
public:
    int size;                // +0x00
    Colour3 diffuse;         // +0x04
    float diffuse_a;         // +0x10
    Colour3 ambient;         // +0x14
    char pad20[0x34];
    IDirect3DMaterial_ *material; // +0x54
    int changed;             // +0x58
    int live;                // +0x5c

    // FUNCTION: SPEL 0x41b230
    long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    void set_ambient(const Colour3 &c)
    {
        ambient.r = c.r;
        ambient.g = c.g;
        ambient.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_diffuse(const Colour3 &c)
    {
        diffuse.r = c.r;
        diffuse.g = c.g;
        diffuse.b = c.b;
        changed = 1;
        if (live == 1)
            update();
    }
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<Material *> material_ptr;
// The material of the background, LIKELY.
// GLOBAL: SPEL 0x49b00c
extern int second_material;

inline void set_fog_colour(int colour)
{
    d3_device.fog_colour = colour;
    if (d3_device.fog) {
        long result = d3_device.device->lpVtbl->SetRenderState(d3_device.device, 0x22, colour);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 122, d3d_error(result));
        Colour3 c;
        float r = (float)(d3_device.fog_colour >> 16);
        float g = (float)((d3_device.fog_colour >> 8) & 255);
        float b = (float)(d3_device.fog_colour & 255);
        // Leaves no code, but makes the compiler work out the three before it uses them.
        if (r == 0)
            r = r;
        c.r = r * (1.0f / 255.0f);
        c.g = g * (1.0f / 255.0f);
        c.b = b * (1.0f / 255.0f);
        Material *m = material_ptr[second_material];
        m->set_ambient(c);
        m->set_diffuse(c);
    }
}

// GLOBAL: SPEL 0x4dc9a0
extern int f_4dc9a0;
// GLOBAL: SPEL 0x4dc9a8
extern int f_4dc9a8;
// GLOBAL: SPEL 0x4dc9ac
extern int f_4dc9ac;
// GLOBAL: SPEL 0x4dc9b0
extern int f_4dc9b0;
// GLOBAL: SPEL 0x4dc9b4
extern int f_4dc9b4;
// GLOBAL: SPEL 0x4dc9b8
extern int f_4dc9b8;

// Turns the fog from blue to red while the player drives on.
// FUNCTION: SPEL 0x4157e0
int fog_tick()
{
    if (f_4dc9a0 && vehicles[player_object].chunk > vehicles[player_object].prev_chunk) {
        f_4dc9ac++;
        if (f_4dc9ac == f_4dc9a8) {
            f_4dc9b0 += 5;
            f_4dc9b4 += 2;
            f_4dc9b8 -= 5;
            set_fog_colour((f_4dc9b0 << 8 | f_4dc9b4) << 8 | f_4dc9b8);
            f_4dc9ac = 0;
        }
    }
    return 0;
}
