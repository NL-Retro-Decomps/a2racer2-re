// viewport.cpp: the viewports, and what D3DLIB.CPP does with them. The files are named by their
// __FILE__; the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#include "com.h"

#pragma auto_inline(off)

struct IViewport_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual long __stdcall Clear(unsigned long n, const void *rects, unsigned long flags) = 0; // +0x30
};
struct D3DRect {
    long x1, y1, x2, y2;
};
class Viewport {
public:
    void clear();
    void clear_flags(unsigned long flags);
    int f00;
    int x;                   // +0x04
    int y;                   // +0x08
    int width;               // +0x0c
    int height;              // +0x10
    char pad14[0x18];
    IViewport_ *viewport;    // +0x2c
};
// GLOBAL: SPEL 0x4ea9c8
extern T_ARRAY<Viewport *> *viewports;
// GLOBAL: SPEL 0x4eabac
extern int viewports_ready;
// GLOBAL: SPEL 0x4eabb0
extern int active_viewport;
// GLOBAL: SPEL 0x4eab74
extern int has_zbuffer;
// GLOBAL: SPEL 0x4ea83c
extern int zbuffer_on;
// GLOBAL: SPEL 0x49b028
extern int background_material;
// GLOBAL: SPEL 0x49b02c
extern int background_handle;
// FUNCTION: SPEL 0x45a460
int new_background_material(int texture);
// FUNCTION: SPEL 0x44f1a0
int set_background(int material, int viewport);

// FUNCTION: SPEL 0x45c9c0
void exit_viewports()
{
    if (viewports_ready) {
        if (viewports)
            delete viewports;
        viewports_ready = 1;
    }
}

// FUNCTION: SPEL 0x45ce90
void setbkg(int texture)
{
    if (!viewports_ready)
        fatal_error(" %s(%d) : viewport array not initialised\n", "VIEWPORT.CPP", 113);
    trace("setbkg: setting bkg material in viewport\n");
    background_material = new_background_material(texture);
    background_handle = set_background(background_material, active_viewport);
}

// FUNCTION: SPEL 0x45d340
void Viewport::clear()
{
    D3DRect r;
    r.x1 = x;
    r.y1 = y;
    r.x2 = x + width;
    r.y2 = y + height;
    long result = viewport->Clear(1, &r, 1);
    if (result)
        fatal_error(" %s(%d) :D3DError Clearing z-buffer : %s\n", "VIEWPORT.CPP", 209, d3d_error(result));
}

// FUNCTION: SPEL 0x45d3a0
void Viewport::clear_flags(unsigned long flags)
{
    D3DRect r;
    r.x1 = x;
    r.y1 = y;
    r.x2 = x + width;
    r.y2 = y + height;
    long result = viewport->Clear(1, &r, flags);
    if (result)
        fatal_error(" %s(%d) :D3DError Clearing z-buffer : %s\n", "VIEWPORT.CPP", 225, d3d_error(result));
}

// FUNCTION: SPEL 0x44cab0
int clear_viewport()
{
    unsigned long flags = 1;
    if (has_zbuffer && zbuffer_on)
        flags = 3;
    viewports->get_data(active_viewport, "D3DLIB.CPP", 190)->clear_flags(flags);
    return 0;
}

// FUNCTION: SPEL 0x44cb70
int clear_viewport_flags(unsigned long what)
{
    unsigned long flags = 0;
    if (has_zbuffer && zbuffer_on)
        flags = what | 2;
    viewports->get_data(active_viewport, "D3DLIB.CPP", 205)->clear_flags(flags);
    return 0;
}

// FUNCTION: SPEL 0x44d6b0
void exit_lights();
// FUNCTION: SPEL 0x44ec20
void exit_materials();
// FUNCTION: SPEL 0x44cc30
void release_zbuffer();
// FUNCTION: SPEL 0x45f740
void release_device();
// FUNCTION: SPEL 0x44c7a0
void release_d3d();

// FUNCTION: SPEL 0x44cc80
void exit_d3dlib()
{
    trace("releasing lights\n");
    exit_lights();
    trace("releasing materials\n");
    exit_materials();
    trace("releasing viewport\n");
    exit_viewports();
    trace("releasing zbuffer\n");
    release_zbuffer();
    trace("releasing d3d device\n");
    release_device();
    trace("releasing d3dlib done\n");
    release_d3d();
}

class D3Device {
public:
    // FUNCTION: SPEL 0x4601e0
    void choose(int device);
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4eace0
extern void *palette_entries;
// FUNCTION: SPEL 0x44c930
int create_zbuffer(int device, int depth, int width, int height);
// FUNCTION: SPEL 0x469d10
int set_palette(void *entries, int from, int count);
// FUNCTION: SPEL 0x45c870
void init_viewports(int n);

// FUNCTION: SPEL 0x44ccf0
void init_d3dlib(int device)
{
    trace("init z-buffer\n");
    if (!create_zbuffer(device, 16, display_width, display_height))
        fatal_error(" %s(%d) : D3D : Error creating Z-buffer \n", "D3DLIB.CPP", 259);
    trace("z-buffer initialized : %d\n", has_zbuffer);
    d3_device.choose(device);
    set_palette(palette_entries, 0, 256);
    trace("init viewport\n");
    init_viewports(10);
    trace("init viewport ok\n");
}

struct Vec {
    float x, y, z;
};
// FUNCTION: SPEL 0x450fd0
void vec_dot(float *to, const Vec *a, const Vec *b);
// FUNCTION: SPEL 0x4507a0
void vec_negated(Vec *to, const Vec *from);
// FUNCTION: SPEL 0x450720
void vec_scale_by(Vec *v, float s);
// FUNCTION: SPEL 0x451040
void vec_add(Vec *to, const Vec *a, const Vec *b);

// FUNCTION: SPEL 0x44ce70
int in_front(const Vec *p, const Vec *normal, const Vec *on)
{
    float a, b;
    vec_dot(&a, normal, on);
    vec_dot(&b, normal, p);
    if (a < b)
        return 0;
    return 1;
}

struct Frustum {
    char pad00[8];
    int height_angle;               // +0x08 how far it opens, 0..4096
    int width_angle;                // +0x0c
    Vec left, right, bottom, top;   // +0x10
    Vec front, back;                // +0x40
    Vec eye;                        // +0x58
    Vec front_point, back_point;    // +0x64
};

// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { angle &= angle_mask; return sin_table[angle]; }
inline float cosine(int angle) { angle &= angle_mask; return cos_table[angle]; }
// FUNCTION: SPEL 0x4505e0
void vec_set(Vec *v, float x, float y, float z);

// FUNCTION: SPEL 0x44cd90
void set_planes(Frustum *f)
{
    float s = sine(f->height_angle / 2);
    float c = cosine(f->height_angle / 2);
    vec_set(&f->right, c, 0.0f, -s);
    vec_set(&f->left, -c, 0.0f, -s);
    s = sine(f->width_angle / 2);
    c = cosine(f->width_angle / 2);
    vec_set(&f->top, 0.0f, s, -c);
    vec_set(&f->bottom, 0.0f, -s, -c);
    vec_set(&f->front, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: SPEL 0x44cec0
int in_frustum(const Frustum *f, const Vec *p)
{
    return in_front(p, &f->left, &f->eye)
        && in_front(p, &f->right, &f->eye)
        && in_front(p, &f->top, &f->eye)
        && in_front(p, &f->bottom, &f->eye)
        && in_front(p, &f->front, &f->front_point)
        && in_front(p, &f->back, &f->back_point);
}

// FUNCTION: SPEL 0x44cf60
void point_behind(Vec *to, const Vec *direction, const Vec *from, float distance)
{
    Vec v;
    vec_negated(&v, direction);
    vec_scale_by(&v, distance);
    vec_add(to, &v, from);
}

// Is a part of a ball in sight?
// FUNCTION: SPEL 0x44cfb0
int ball_in_frustum(const Frustum *f, const Vec *p, float radius)
{
    Vec q;
    point_behind(&q, &f->left, p, radius);
    if (!in_front(p, &f->left, &f->eye))
        return 0;
    point_behind(&q, &f->right, p, radius);
    if (!in_front(p, &f->right, &f->eye))
        return 0;
    point_behind(&q, &f->top, p, radius);
    if (!in_front(p, &f->top, &f->eye))
        return 0;
    point_behind(&q, &f->bottom, p, radius);
    if (!in_front(p, &f->bottom, &f->eye))
        return 0;
    point_behind(&q, &f->front, p, radius);
    if (!in_front(p, &f->front, &f->front_point))
        return 0;
    point_behind(&q, &f->back, p, radius);
    if (!in_front(p, &f->back, &f->back_point))
        return 0;
    return 1;
}
