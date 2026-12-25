// gfx_bkg.cpp: the picture of the landscape behind the road in the detailed mode, and its light. The
// file is named by its __FILE__; the functions' names are ours.
// The two headers of the runtime are here for how many names they declare: set_background_fog needs that.
#include <time.h>
#include <direct.h>
#include "spel.h"
#include "com.h"
#include <math.h>
#include <stdlib.h>

#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"

// The parts of d3dev.h that are used here, and SetLightState.
struct IDirect3DDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual long __stdcall SetLightState(int state, unsigned long value) = 0;    // +0x64
    virtual long __stdcall SetTransform(int state, const void *m) = 0;           // +0x68
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual long __stdcall DrawPrimitive(int type, int vertex_type, void *vertices, unsigned long count, unsigned long flags) = 0; // +0x74
    virtual long __stdcall DrawIndexedPrimitive(int type, int vertex_type, void *vertices, unsigned long count, short *indices, unsigned long index_count, unsigned long flags) = 0; // +0x78
};

// A texture's record.
struct TextureInfo {
    unsigned long handle;    // +0x00
    char pad04[0x44];
};
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureInfo> d3d_texture_list;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);
struct D3Device {
    char pad00[0x25c];
    IDirect3DDevice_ *device;         // +0x25c
    char pad260[0x1c];
    int fog;                 // +0x27c 1 when there is fog
    int fog_colour;          // +0x280
    char pad284[8];
    float fog_start;         // +0x28c
    float fog_end;           // +0x290
    int texture;             // +0x294
    char pad298[0xc];
    int blending;            // +0x2a4
    char pad2a8[0xc];
    int filter;              // +0x2b4

    void set_texture(int index)
    {
        if (texture != index) {
            texture = index;
            long result = device->SetRenderState(1, d3d_texture_list[index].handle);
            if (result)
                fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_INL, 290, d3d_error(result));
        }
    }
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;

struct Colour3 {
    float r, g, b;
};
class Material {
public:
    int size;                // +0x00
    Colour3 diffuse;         // +0x04
    float diffuse_a;         // +0x10
    Colour3 ambient;         // +0x14
    char pad20[0x28];
    unsigned long texture;   // +0x48
    char pad4c[8];
    IDirect3DMaterial_ *material; // +0x54
    int changed;             // +0x58
    int live;                // +0x5c
    int texture_index;       // +0x60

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
    // FUNCTION: SPEL 0x4192c0
    void set_diffuse(const Colour3 &c);
    void set_texture(const unsigned long &t)
    {
        texture = t;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_texture_index(int index)
    {
        texture_index = index;
        set_texture(d3d_texture_list[index].handle);
    }
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<Material *> material_ptr;
// The material in use.
// GLOBAL: SPEL 0x49b008
extern int current_material;
// The material of the background, LIKELY.
// GLOBAL: SPEL 0x49b00c
extern int second_material;

inline void set_fog_colour(int colour)
{
    d3_device.fog_colour = colour;
    if (d3_device.fog) {
        long result = d3_device.device->SetRenderState(0x22, colour);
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

inline void set_fog_start(float distance)
{
    d3_device.fog_start = distance;
    if (d3_device.fog) {
        long result = d3_device.device->SetLightState(5, *(unsigned long *)&d3_device.fog_start);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 168, d3d_error(result));
    }
}
inline void set_fog_end(float distance)
{
    d3_device.fog_end = distance;
    if (d3_device.fog) {
        long result = d3_device.device->SetLightState(6, *(unsigned long *)&d3_device.fog_end);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_INL, 184, d3d_error(result));
    }
}

struct BackgroundVertex {
    float x, y, z;           // +0x00
    float rhw;               // +0x0c
    unsigned color, specular;
    float u, v;
};
// Two rectangles.
// GLOBAL: SPEL 0x4a7c68
extern BackgroundVertex background_vertices[8];

// How far the picture lies: z = 1 - 1 / distance, between 0 and 1.
// FUNCTION: SPEL 0x418760
void set_background_distance(float distance)
{
    if (!(distance > 0.000001f))
        distance = 0.000001f;
    distance = 1.0f / distance;
    float z = 1.0f - distance;
    if (z < 0.0)
        z = 0.0f;
    if (z > 1.0)
        z = 1.0f;
    background_vertices[0].rhw = distance;
    background_vertices[1].rhw = distance;
    background_vertices[2].rhw = distance;
    background_vertices[3].rhw = distance;
    background_vertices[4].rhw = distance;
    background_vertices[5].rhw = distance;
    background_vertices[6].rhw = distance;
    background_vertices[7].rhw = distance;
    background_vertices[0].z = z;
    background_vertices[1].z = z;
    background_vertices[2].z = z;
    background_vertices[3].z = z;
    background_vertices[4].z = z;
    background_vertices[5].z = z;
    background_vertices[6].z = z;
    background_vertices[7].z = z;
}

// GLOBAL: SPEL 0x48815c
extern int fog_red;
// GLOBAL: SPEL 0x488160
extern int fog_green;
// GLOBAL: SPEL 0x488164
extern int fog_blue;
// What the light adds to them.
// GLOBAL: SPEL 0x4a7d6c
extern float fog_red_light;
// GLOBAL: SPEL 0x488168
extern float fog_green_light;
// GLOBAL: SPEL 0x4a7d70
extern float fog_blue_light;
// GLOBAL: SPEL 0x488180
extern float fog_length;

inline int lighten(float colour, float white)
{
    return (int)((255.0f - colour) * white) + (int)colour;
}

#pragma auto_inline(off)
// The fog that goes with the picture behind the road.
// FUNCTION: SPEL 0x418830
void set_background_fog(float white, float light, float distance)
{
    float green = fog_green + light * fog_green_light;
    float blue = fog_blue + light * fog_blue_light;
    set_fog_colour(lighten(fog_red + light * fog_red_light, white) << 16 | lighten(green, white) << 8 | lighten(blue, white));
    set_fog_start(435.0f - distance * -750.0f);
    set_fog_end((fog_length - -1.0f) * 750.0f - distance * -7500.0f);
}
#pragma auto_inline(on)

// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
struct BackgroundWindow {
    int left, top, right, bottom;
};
// GLOBAL: SPEL 0x488190
extern BackgroundWindow background_windows[];
// GLOBAL: SPEL 0x488188
extern float background_rhw;
// The chunk where the race starts.
// GLOBAL: SPEL 0x4a7c58
extern int background_chunk;
// FUNCTION: SPEL 0x42a460
int find_start_chunk();

// Two rectangles under each other over the whole window, a third and two thirds of it.
// FUNCTION: SPEL 0x418ab0
void init_background_vertices()
{
    float w = ((float)background_windows[display_size].right - (float)background_windows[display_size].left);
    float h = ((float)background_windows[display_size].bottom - (float)background_windows[display_size].top);
    background_vertices[0].x = (float)background_windows[display_size].left;
    background_vertices[0].y = (float)background_windows[display_size].top;
    background_vertices[0].z = 0.0f;
    background_vertices[0].rhw = background_rhw;
    background_vertices[0].color = 0xffffff;
    background_vertices[0].specular = 0x80000000;
    background_vertices[0].u = 0.0f;
    background_vertices[0].v = 0.0f;
    background_vertices[1].x = background_vertices[0].x + w;
    background_vertices[1].y = background_vertices[0].y;
    background_vertices[1].z = 0.0f;
    background_vertices[1].rhw = background_rhw;
    background_vertices[1].color = 0xffffff;
    background_vertices[1].specular = 0x80000000;
    background_vertices[1].u = 1.0f;
    background_vertices[1].v = 0.0f;
    background_vertices[2].x = background_vertices[0].x + w;
    background_vertices[2].y = background_vertices[0].y - h * -0.33333333f;
    background_vertices[2].z = 0.0f;
    background_vertices[2].rhw = background_rhw;
    background_vertices[2].color = 0xc83737;
    background_vertices[2].specular = 0x40000000;
    background_vertices[2].u = 1.0f;
    background_vertices[2].v = 0.333333f;
    background_vertices[3].x = background_vertices[0].x;
    background_vertices[3].y = background_vertices[0].y - h * -0.33333333f;
    background_vertices[3].z = 0.0f;
    background_vertices[3].rhw = background_rhw;
    background_vertices[3].color = 0xc83737;
    background_vertices[3].specular = 0x40000000;
    background_vertices[3].u = 0.0f;
    background_vertices[3].v = 0.333333f;
    background_vertices[4].x = background_vertices[0].x;
    background_vertices[4].y = background_vertices[3].y;
    background_vertices[4].z = 0.0f;
    background_vertices[4].rhw = background_rhw;
    background_vertices[4].color = 0xc83737;
    background_vertices[4].specular = 0x40000000;
    background_vertices[4].u = 0.0f;
    background_vertices[4].v = 0.333333f;
    background_vertices[5].x = background_vertices[0].x + w;
    background_vertices[5].y = background_vertices[3].y;
    background_vertices[5].z = 0.0f;
    background_vertices[5].rhw = background_rhw;
    background_vertices[5].color = 0xc83737;
    background_vertices[5].specular = 0x40000000;
    background_vertices[5].u = 1.0f;
    background_vertices[5].v = 0.333333f;
    background_vertices[6].x = background_vertices[0].x + w;
    background_vertices[6].y = background_vertices[0].y + h;
    background_vertices[6].z = 0.0f;
    background_vertices[6].rhw = background_rhw;
    background_vertices[6].color = 0xffffff;
    background_vertices[6].specular = 0;
    background_vertices[6].u = 1.0f;
    background_vertices[6].v = 1.0f;
    background_vertices[7].x = background_vertices[0].x;
    background_vertices[7].y = background_vertices[0].y + h;
    background_vertices[7].z = 0.0f;
    background_vertices[7].rhw = background_rhw;
    background_vertices[7].color = 0xffffff;
    background_vertices[7].specular = 0;
    background_vertices[7].u = 0.0f;
    background_vertices[7].v = 1.0f;
    background_chunk = find_start_chunk();
    set_background_distance(320.0f);
}

// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9abc
extern int weather;
// GLOBAL: SPEL 0x49b028
extern int background_material;
// GLOBAL: SPEL 0x4a7d68
extern int background_texture;
// GLOBAL: SPEL 0x4a7d74
extern int background_ready;
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *name);
// FUNCTION: SPEL 0x429e30
void init_fog();

inline void set_blending(int mode)
{
    if (d3_device.blending != mode) {
        d3_device.blending = mode;
        long result = d3_device.device->SetRenderState(0x15, mode);
        if (result)
            fatal_error(" %s(%d) : *BLENDING* error setting render state <%s>\n", D3DEV_INL, 565, d3d_error(result));
    }
}
inline void set_filter(int filter)
{
    if (d3_device.filter != filter) {
        d3_device.filter = filter;
        long result = d3_device.device->SetRenderState(0x11, filter);
        if (result)
            fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 361, d3d_error(result));
        result = d3_device.device->SetRenderState(0x12, filter);
        if (result)
            fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 364, d3d_error(result));
    }
}

// FUNCTION: SPEL 0x418da0
void init_background()
{
    if (f_4d9aac) {
        background_texture = background_material;
        init_background_vertices();
        if (weather && (rand() & 1)) {
            if (weather != 2) {
                set_blending(7);
                open_ini("game.ini");
                if (read_ini_value_setting("options", "FILTER") == 2)
                    set_filter(2);
            }
            init_fog();
            fog_red = 220;
            fog_green = 125;
            fog_blue = 100;
        }
        background_ready = 1;
    }
}

// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// GLOBAL: SPEL 0x4a7d78
extern int background_visible;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// GLOBAL: SPEL 0x488178
extern int light_speed;
// GLOBAL: SPEL 0x488184
extern float fog_distance;
// The colour of the picture's middle.
// GLOBAL: SPEL 0x488150
extern int light_red;
// GLOBAL: SPEL 0x488154
extern int light_green;
// GLOBAL: SPEL 0x488158
extern int light_blue;
// The first field of the road that is used here (rceng.h).
struct RoadLength {
    char pad00[8];
    int count;               // +0x08 how many chunks
};
// GLOBAL: SPEL 0x4e6670
extern RoadLength *current_road;
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
inline int light_colour(float red, float green, float blue, float white)
{
    return lighten(red, white) << 16 | lighten(green, white) << 8 | lighten(blue, white);
}

// The light changes along the road.
// FUNCTION: SPEL 0x418f00
void update_background_light()
{
    int length = current_road->count * 2;
    int place = abs((player_chunk - background_chunk) * light_speed) % length;
    float half = (float)(length / 2);
    float t = (float)place / half;
    int seconds = read_timer(0) / 1000;
    float a = (float)fabs(sin(t * 1.570798));
    float b = (float)fabs(sin(t * 3.141596));
    float quarter = t * (3.141596 / 4);
    float c = (float)fabs(sin(quarter));
    float slow = seconds * (1.0f / 240.0f);
    float d = (float)fabs(sin(slow * (3.141596 / 4)));
    set_background_fog(a, d, fog_distance - a * -0.8f);
    unsigned specular = (128 - (int)(a * -127.0)) << 24;
    background_vertices[0].specular = specular;
    background_vertices[1].specular = specular;
    specular = (int)(a * 255.0) << 24;
    background_vertices[2].specular = specular;
    background_vertices[3].specular = specular;
    background_vertices[4].specular = specular;
    background_vertices[5].specular = specular;
    background_vertices[6].specular = specular;
    background_vertices[7].specular = specular;
    int colour = light_colour(light_red - c * -25.0f, light_green - c * -175.0f, (float)light_blue, b);
    background_vertices[2].color = colour;
    background_vertices[3].color = colour;
    background_vertices[4].color = colour;
    background_vertices[5].color = colour;
}

// Draws the picture; it turns with the player's car.
// FUNCTION: SPEL 0x4190d0
void draw_landscape()
{
    if (f_4d9aac && background_ready) {
        if (background_visible != chunks_visible)
            set_background_distance(260.0f - (chunks_visible - 20) * -10.0f);
        int angle = (int)d3d_objects[vehicles[player_object].d3d].yaw & angle_mask;
        float u = 1.0f - angle / angle_units;
        background_vertices[0].u = u;
        background_vertices[3].u = u;
        float right = u - -0.15f;
        background_vertices[1].u = right;
        background_vertices[2].u = right;
        background_vertices[4].u = u;
        background_vertices[7].u = u;
        background_vertices[5].u = right;
        background_vertices[6].u = right;
        update_background_light();
        int texture = background_texture;
        material_ptr[current_material]->set_texture_index(texture);
        d3_device.set_texture(texture);
        long result = d3_device.device->DrawPrimitive(6, 3, &background_vertices[0], 4, 0);
        if (result)
            fatal_error(" %s(%d) : draw primitive error <%s>\n", "C:\\work\\A2racII\\Game\\Gfx_bkg.cpp", 299, d3d_error(result));
        result = d3_device.device->DrawPrimitive(6, 3, &background_vertices[4], 4, 0);
        if (result)
            fatal_error(" %s(%d) : draw primitive error <%s>\n", "C:\\work\\A2racII\\Game\\Gfx_bkg.cpp", 307, d3d_error(result));
    }
}
