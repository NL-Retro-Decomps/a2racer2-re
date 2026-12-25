// gfx_3dft.cpp: texts of 3D letters that fly in, hold still and leave. The names of the array and its
// type are in its strings; the functions' and the fields' are ours.
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include "spel.h"

struct Vec3 {
    float x, y, z;
};

// One letter. An effect changes it over a number of steps.
struct t_3d_effect_object {
    Vec3 to;            // +0x00
    Vec3 from;          // +0x0c
    char pad18[4];
    float heading;           // +0x1c 0..4096, from the first place to the last
    char pad20[4];
    int height;              // +0x24 the bounce
    int angle;               // +0x28
    int letter;              // +0x2c its place in the text
    int object;              // +0x30
    int steps;               // +0x34
    int style;               // +0x38 index into effect_styles
    int stage;               // +0x3c
    int step;                // +0x40
};
struct EffectStyle {
    int count;
    int effects[10];
};
struct EffectKind {
    void (*begin)(int object);
    int (*tick)(int object);
};
// GLOBAL: SPEL 0x486ae0
extern EffectStyle effect_styles[];
// GLOBAL: SPEL 0x486ab8
extern EffectKind effect_kinds[];
// GLOBAL: SPEL 0x4a7c48
extern int font3d_anim;
// GLOBAL: SPEL 0x4a7c4c
extern int font3d_ready;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// FUNCTION: SPEL 0x42b310
int get_anim_name_index(const char *name);
// FUNCTION: SPEL 0x457060
void free_object3d(int i);
// FUNCTION: SPEL 0x458fd0
int move_object3d(int object);

// GLOBAL: SPEL 0x4a7c00
T_ARRAY<t_3d_effect_object> letters("g_3d_effect_object", "t_3d_effect_object");
// SYNTHETIC: SPEL 0x417010
// $E12
// SYNTHETIC: SPEL 0x4170e0
// $E10
// SYNTHETIC: SPEL 0x418200
// ?get_new@?$T_ARRAY@Ut_3d_effect_object@@@@QAEHXZ

#define GFX_3DFT "C:\\work\\A2racII\\Game\\gfx_3dft.cpp"
// The width of a letter.
// GLOBAL: SPEL 0x486b64
extern float letter_width;
// The letters the 3D font has.
// GLOBAL: SPEL 0x486b68
extern char font3d_letters[48];
// FUNCTION: SPEL 0x458340
int new_anim_object3d_turned(D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, int (*tick)(int object));
// FUNCTION: SPEL 0x458fc0
int fn_458fc0(int object);

inline D3DVECTOR &operator-=(D3DVECTOR &v1, const D3DVECTOR &v2)
{
    v1.x -= v2.x;
    v1.y -= v2.y;
    v1.z -= v2.z;
    return v1;
}

inline int find_letter(char c)
{
    for (int i = 0; i < 48; i++)
        if (c == font3d_letters[i])
            return i;
    return -1;
}

// Normalize with one pair of brackets more. The game's form is not known: the plain one gives another order of
// two multiplications in new_text3d, and six functions in other files match only with the plain one.
inline float length_of(const D3DVECTOR &v)
{
    return ((float)sqrt(SquareMagnitude(v)));
}
inline D3DVECTOR unit(const D3DVECTOR &v)
{
    return v / length_of(v);
}

inline D3DVECTOR times(const D3DVECTOR &v, const float &s)
{
    D3DVECTOR r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

inline int new_letter() { return letters.get_new(); }
inline void stop_object(int object)
{
    d3d_objects[object].velocity = D3DVECTOR(0.0f, 0.0f, 0.0f);
    d3d_objects[object].spin = D3DVECTOR(0.0f, 0.0f, 0.0f);
}

// Puts a text in the world, a letter next to the other around a place, seen from a direction.
// FUNCTION: SPEL 0x417140
void new_text3d(const char *text, D3DVECTOR pos, D3DVECTOR dir, int style)
{
    int letter = 0;
    if (style < 0 || style >= 3)
        fatal_error("%s (%d) Illegal value effect serie :%d!", GFX_3DFT, 207, style);
    if (effect_styles[style].count <= 0 || effect_styles[style].count >= 10)
        fatal_error("%s (%d) Illegal value for nr of fx :%d!", GFX_3DFT, 213, effect_styles[style].count);
    int effect = effect_styles[style].effects[0];
    srand(time(0));
    D3DVECTOR to = pos;
    D3DVECTOR right = CrossProduct(D3DVECTOR(0.0f, 1.0f, 0.0f), dir);
    right = unit(right);
    int length = strlen(text);
    pos -= times(right, (float)(length / 2)) * letter_width;
    if (!(length & 1))
        pos += right * letter_width * 0.5f;
    if (letters.last_used() + length > 30)
        return;
    for (int i = 0; i < length; i++) {
        int frame = find_letter(text[i]);
        if (frame == -1) {
            pos += right * letter_width;
        } else {
            int slot = new_letter();
            letters[slot].letter = letter;
            *(D3DVECTOR *)&letters[slot].from = pos;
            *(D3DVECTOR *)&letters[slot].to = to;
            letters[slot].style = style;
            letters[slot].stage = 0;
            if (!effect_kinds[effect].tick)
                effect_kinds[effect].tick = fn_458fc0;
            int object = new_anim_object3d_turned(pos, D3DVECTOR(0.0f, 0.0f, 0.0f), font3d_anim, frame, effect_kinds[effect].tick);
            letters[slot].object = object;
            if (object < 0)
                fatal_error("%s(%d) : not enough objects\n", GFX_3DFT, 288);
            stop_object(object);
            d3d_objects[object].yaw = (atan2(dir.z, dir.x) - pi * 0.5f) * angle_units / two_pi;
            d3d_objects[object].effect = slot;
            d3d_objects[object].visible = 1;
            d3d_objects[object].update_lod();
            if (effect_kinds[effect].begin)
                effect_kinds[effect].begin(object);
            pos += right * letter_width;
            letter++;
        }
    }
}

// FUNCTION: SPEL 0x417720
void init_text3d()
{
    letters.init(30);
    font3d_anim = get_anim_name_index("FONT3D_ANIM");
    font3d_ready = 1;
}

// FUNCTION: SPEL 0x417810
void exit_text3d()
{
    letters.exit();
}

#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
struct IDevice_;
struct IDeviceVtbl_ {
    void *before[23];
    long (__stdcall *SetRenderState)(IDevice_ *, int state, unsigned long value);   // +0x5c
};
struct IDevice_ {
    IDeviceVtbl_ *lpVtbl;
};
// GLOBAL: SPEL 0x4ea7fc
extern IDevice_ *d3_device_interface;
// GLOBAL: SPEL 0x4ea83c
extern int zbuffer_on;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);

inline void set_zbuffer(int on)
{
    if (zbuffer_on != on) {
        zbuffer_on = on;
        long result = d3_device_interface->lpVtbl->SetRenderState(d3_device_interface, 7, on);
        if (result)
            fatal_error(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", D3DEV_INL, 336, d3d_error(result));
    }
}

// FUNCTION: SPEL 0x417870
void draw_text3d()
{
    if (!font3d_ready)
        fatal_error("%s (%d) 3D Font not initted!", GFX_3DFT, 392);
    set_zbuffer(0);
    for (int i = 0; i < 30; i++) {
        if (letters.get_used(i) == 1) {
            int object = letters[i].object;
            d3d_objects[object].tick(object);
            if (d3d_objects.get_used(object) == 1)
                d3d_objects[object].draw();
        }
    }
    set_zbuffer(1);
}

#pragma auto_inline(off)
inline float sine(int angle) { angle &= angle_mask; return sin_table[angle]; }
inline C3dObject &object3d(int i) { return d3d_objects[i]; }
inline t_3d_effect_object &letter(int e) { return letters[e]; }
inline t_3d_effect_object &effect_of(int object) { return letters[d3d_objects[object].effect]; }

// FUNCTION: SPEL 0x4179e0
void next_effect(int object)
{
    int e = d3d_objects[object].effect;
    if (++letter(e).stage >= effect_styles[letters[e].style].count) {
        letters.used[d3d_objects[object].effect] = 0;
        free_object3d(object);
        return;
    }
    int kind = effect_styles[letters[e].style].effects[letters[e].stage];
    if (effect_kinds[kind].begin)
        effect_kinds[kind].begin(object);
    d3d_objects[object].tick = effect_kinds[kind].tick;
}

// FUNCTION: SPEL 0x417a90
void bounce_begin(int object)
{
    int e = d3d_objects[object].effect;
    int angle = letters[e].letter * 75;
    if (angle > 2047)
        angle -= 2047;
    letters[e].height = 80;
    letters[e].angle = angle;
    letter(e).steps = (int)(3.0f / game_timer.get_dt());
    letters[e].step = 0;
}

// FUNCTION: SPEL 0x417b20
int bounce_tick(int object)
{
    int e = d3d_objects[object].effect;
    letters[e].angle += 4096 / letters[e].steps;
    if (letters[e].angle >= 2047)
        letters[e].angle = 0;
    D3DVECTOR pos = *(D3DVECTOR *)&letters[e].from;
    if (letters[e].height > 25) {
        int d = 60 / letters[e].steps;
        if (d <= 0)
            d = 1;
        letters[e].height -= d;
    }
    d3d_objects[object].pos.y = pos.y + sine(letters[e].angle) * letters[e].height;
    if (++letter(e).step >= letters[e].steps)
        next_effect(object);
    return 1;
}

// FUNCTION: SPEL 0x417c30
void scatter_begin(int object)
{
    int e = d3d_objects[object].effect;
    D3DVECTOR to = *(D3DVECTOR *)&letters[e].to;
    D3DVECTOR pos = d3d_objects[object].pos;
    D3DVECTOR d = pos - to;
    d3d_objects[object].velocity.x = d.x * 0.2f;
    d3d_objects[object].velocity.z = d.z * 0.2f;
    d3d_objects[object].velocity.y = 15.0f;
    object3d(object).spin.x = rand() % 200;
    object3d(object).spin.y = rand() % 200;
    object3d(object).spin.z = rand() % 200;
    letters[e].steps = 25;
}

// FUNCTION: SPEL 0x417d50
int move_tick(int object)
{
    move_object3d(object);
    if (--effect_of(object).steps == 0)
        next_effect(object);
    return 1;
}

// FUNCTION: SPEL 0x417da0
void leave_begin(int object)
{
    int e = d3d_objects[object].effect;
    D3DVECTOR pos = d3d_objects[object].pos;
    D3DVECTOR car = d3d_objects[vehicles[player_object].d3d].pos;
    letter(e).steps = (int)(0.8f / game_timer.get_dt());
    D3DVECTOR d = pos - car;
    d3d_objects[object].velocity.x = d.x * -0.9f / letters[e].steps;
    d3d_objects[object].velocity.z = (-0.9f * d.z) / letters[e].steps;
    d3d_objects[object].velocity.y = 0.0f;
    d3d_objects[object].spin.x = 4096 / letters[e].steps;
}

// FUNCTION: SPEL 0x417ec0
void hold_begin(int object)
{
    effect_of(object).steps = (int)(0.2f / game_timer.get_dt());
}

// FUNCTION: SPEL 0x417f10
int hold_tick(int object)
{
    if (--effect_of(object).steps == 0)
        next_effect(object);
    return 1;
}

// FUNCTION: SPEL 0x417f50
void slide_begin(int object)
{
    int e = d3d_objects[object].effect;
    letters[e].steps = (int)(1.0f / game_timer.get_dt());
    d3d_objects[object].spin.y = -4096 / letters[e].steps;
    d3d_objects[object].spin.x = 0.0f;
    d3d_objects[object].spin.z = 0.0f;
    float x = letters[e].from.x - letters[e].to.x;
    float z = letters[e].from.z - letters[e].to.z;
    letters[e].height = (int)sqrt(x * x + z * z);
    if (x != 0.0f || z != 0.0f)
        letters[e].heading = (atan2(z, x) - pi * 0.5f) * angle_units / two_pi;
}

// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }
inline float sine_of(int angle) { return sin_table[angle & angle_mask]; }

// The letter goes round while it moves to the car.
// FUNCTION: SPEL 0x418050
int spiral_tick(int object)
{
    int e = d3d_objects[object].effect;
    int radius = letters[e].height;
    D3DVECTOR centre = *(D3DVECTOR *)&letters[e].to;
    letters[e].heading += (int)d3d_objects[object].spin.y;
    int angle = (int)letters[e].heading;
    d3d_objects[object].pos.x = (cosine(angle + 1024) * radius) + centre.x;
    d3d_objects[object].pos.z = sine_of(angle + 1024) * radius + centre.z;
    D3DVECTOR d = d3d_objects[vehicles[player_object].d3d].pos;
    d = (d - centre) / letters[e].steps;
    letters[e].to.x += d.x;
    letters[e].to.z += d.z;
    move_object3d(object);
    if (--letters[e].steps == 0)
        next_effect(object);
    return 1;
}
