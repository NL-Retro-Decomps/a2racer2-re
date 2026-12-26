// prt_main.cpp: the particles of an emitter: the smoke, and the rain round the camera. The file is
// named by its __FILE__; the names are ours. Its other functions are in pth_objs.cpp.
#include <windows.h>   // fill_vertices does not match without it
#include "spel.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

#define PRT_MAIN "C:\\work\\A2racII\\Game\\prt_main.cpp"
// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

struct Colour3 {
    float r, g, b;
};
struct Particle {
    Particle *prev;          // +0x00
    Particle *next;          // +0x04
    D3DVECTOR pos;           // +0x08
    D3DVECTOR old_pos;       // +0x14
    D3DVECTOR speed;         // +0x20 a frame
    int life;                // +0x2c frames left
    Colour3 colour;          // +0x30
    Colour3 old_colour;      // +0x3c
    Colour3 colour_step;     // +0x48
};
// Each value with a spread is that value and up to the spread more or less.
struct Emitter {
    int f00;                 // +0x00
    char name[80];           // +0x04
    int f54, f58, f5c;       // +0x54
    float yaw, yaw_spread;   // +0x60 radians
    float pitch, pitch_spread; // +0x68
    float speed, speed_spread; // +0x70
    Particle *first;         // +0x78
    int max;                 // +0x7c
    int count;               // +0x80
    int rate, rate_spread;   // +0x84 particles a frame
    int life, life_spread;   // +0x8c frames
    Colour3 colour;          // +0x94
    Colour3 colour_spread;   // +0xa0
    Colour3 end_colour;      // +0xac
    Colour3 end_colour_spread; // +0xb8
    D3DVECTOR gravity;       // +0xc4
    int on;                  // +0xd0
    Matrix matrix;           // +0xd4
    int (*draw)(Emitter *e); // +0x114
    void (*hook)(Emitter *e); // +0x118 0 for none
};
// -1..1
inline int centred_rand()
{
    int r = rand();
    r -= 16383;
    return r;
}
#define random_part() (centred_rand() / 16383.0f)

// GLOBAL: SPEL 0x4e057c
extern Particle *free_particles;
// GLOBAL: SPEL 0x4d9af8
extern int particle_rain_on;

// FUNCTION: SPEL 0x4326e0
int draw_emitter(Emitter *e);
// FUNCTION: SPEL 0x432990
void emitter_to_camera(Emitter *e);

extern "C" long __cdecl time(long *t);

// The free particles become one list.
// FUNCTION: SPEL 0x431fb0
int fn_431fb0()
{
    srand(time(0));
    free_particles = (Particle *)malloc(4000 * sizeof(Particle));
    for (int i = 0; i < 3999; i++)
        free_particles[i].next = &free_particles[i + 1];
    free_particles[3999].next = 0;
    return 1;
}

// FUNCTION: SPEL 0x432000
int clear_emitter(Emitter *e)
{
    e->f00 = 0;
    strcpy(e->name, "Emitter");
    e->f54 = 0;
    e->f58 = 0;
    e->f5c = 0;
    e->matrix = *(Matrix *)&identity;
    e->yaw = 0.0f;
    e->yaw_spread = 6.2831855f;
    e->pitch = 1.5707964f;
    e->pitch_spread = 0.69813168f;
    e->speed = 0.5f;
    e->speed_spread = 0.05f;
    e->max = 500;
    e->count = 0;
    e->rate = 15;
    e->rate_spread = 5;
    e->life = 80;
    e->life_spread = 15;
    e->colour.r = 1.0f;
    e->colour.g = 1.0f;
    e->colour.b = 1.0f;
    e->colour_spread.r = 0.0f;
    e->colour_spread.g = 0.0f;
    e->colour_spread.b = 0.0f;
    e->end_colour.r = 1.0f;
    e->end_colour.g = 1.0f;
    e->end_colour.b = 1.0f;
    e->end_colour_spread.r = 0.0f;
    e->end_colour_spread.g = 0.0f;
    e->end_colour_spread.b = 0.0f;
    e->gravity.x = 0.0f;
    e->gravity.y = -0.007f;
    e->gravity.z = 0.0f;
    e->draw = draw_emitter;
    e->hook = 0;
    e->on = 0;
    return 1;
}

// Starts a particle; 0 when there is no room.
// Not matching yet.
// FUNCTION: SPEL 0x432150
int add_particle(Emitter *e)
{
    if (e && free_particles && e->count < e->max) {
        Particle *p = free_particles;
        free_particles = p->next;
        if (e->first)
            e->first->prev = p;
        p->prev = 0;
        p->next = e->first;
        e->first = p;
        p->pos.x = 0.0f;
        p->pos.y = 0.0f;
        p->pos.z = 0.0f;
        p->old_pos.x = 0.0f;
        p->old_pos.y = 0.0f;
        p->old_pos.z = 0.0f;
        float yaw = random_part() * e->yaw_spread + e->yaw;
        float pitch = random_part() * e->pitch_spread + e->pitch;
        p->speed.x = (float)(-sin(yaw) * cos(pitch));
        p->speed.y = (float)sin(pitch);
        p->speed.z = (float)(cos(yaw) * cos(pitch));
        float speed = random_part() * e->speed_spread + e->speed;
        p->speed.x *= speed;
        p->speed.y *= speed;
        p->speed.z *= speed;
        Colour3 from, to;
        from.r = random_part() * e->colour_spread.r + e->colour.r;
        from.g = random_part() * e->colour_spread.g + e->colour.g;
        from.b = random_part() * e->colour_spread.b + e->colour.b;
        to.r = random_part() * e->end_colour_spread.r + e->end_colour.r;
        to.g = random_part() * e->end_colour_spread.g + e->end_colour.g;
        to.b = random_part() * e->end_colour_spread.b + e->end_colour.b;
        p->colour.r = from.r;
        p->colour.g = from.g;
        p->colour.b = from.b;
        p->life = (int)(random_part() * e->life_spread) + e->life;
        p->colour_step.r = (to.r - from.r) / p->life;
        p->colour_step.g = (to.g - from.g) / p->life;
        p->colour_step.b = (to.b - from.b) / p->life;
        e->count++;
        return 1;
    }
    return 0;
}

inline void end_particle(Particle *p, Emitter *e)
{
    if (p && !p->life) {
        if (p->prev)
            p->prev->next = p->next;
        else
            e->first = p->next;
        if (p->next)
            p->next->prev = p->prev;
        p->next = free_particles;
        free_particles = p;
        e->count--;
    }
}

// 0 when it is gone.
// FUNCTION: SPEL 0x432410
int move_particle(Particle *p, Emitter *e)
{
    if (p && p->life > 0) {
        p->old_pos.x = p->pos.x;
        p->old_pos.y = p->pos.y;
        p->old_pos.z = p->pos.z;
        p->pos.x += p->speed.x;
        p->pos.y += p->speed.y;
        p->pos.z += p->speed.z;
        p->speed.x += e->gravity.x;
        p->speed.y += e->gravity.y;
        p->speed.z += e->gravity.z;
        p->old_colour.r = p->colour.r;
        p->old_colour.g = p->colour.g;
        p->old_colour.b = p->colour.b;
        p->colour.r += p->colour_step.r;
        p->colour.g += p->colour_step.g;
        p->colour.b += p->colour_step.b;
        p->life--;
        return 1;
    }
    end_particle(p, e);
    return 0;
}

inline unsigned long pack_colour(const Colour3 &c)
{
    return ((((int)((c.r) * 255.0f)) << 8) | ((int)((c.g) * 255.0f))) << 8 | ((int)((c.b) * 255.0f));
}

// Each particle is a line from its last place to its new one.
// FUNCTION: SPEL 0x4325b0
int fill_vertices(Emitter *e, LVertex *v, int max)
{
    int n = 0;
    if (!e)
        fatal_error("%s (%d) No emitter!", PRT_MAIN, 385);
    Particle *p = e->first;
    while (p) {
        if (n >= max)
            fatal_error("%s (%d) Incorrect index current vertex! \ncur_vertex: %d", PRT_MAIN, 400, n);
        v[n].x = p->pos.x;
        v[n].y = p->pos.y;
        v[n].z = p->pos.z;
        v[n].colour = pack_colour(p->colour);
        v[n].specular = 0;
        n++;
        if (n >= max)
            fatal_error("%s (%d) Incorrect index current vertex! \ncur_vertex: %d", PRT_MAIN, 414, n);
        v[n].x = p->old_pos.x;
        v[n].y = p->old_pos.y;
        v[n].z = p->old_pos.z;
        v[n].colour = pack_colour(p->old_colour);
        v[n].specular = 0;
        n++;
        p = p->next;
    }
    return n;
}

inline void set_zbuffer(int on)
{
    int &zbuffer = *(int *)&d3_device.pad298[4];
    if (zbuffer != on) {
        zbuffer = on;
        long result = d3_device.device->SetRenderState(7, on);
        if (result)
            fatal_error(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", D3DEV_INL, 336, d3d_error(result));
    }
}

// FUNCTION: SPEL 0x4326e0
int draw_emitter(Emitter *e)
{
    LVertex vertices[8000];
    material_ptr[current_material]->set_texture_index(0);
    d3_device.set_texture(0);
    if (e) {
        d3_device.set_world(e->matrix);
        int n = fill_vertices(e, vertices, 8000);
        set_zbuffer(0);
        long result = d3_device.device->DrawPrimitive(2, 2, vertices, n, 1);
        if (result)
            fatal_error("%s (%d) DramPrimitive error\n", PRT_MAIN, 472);
        set_zbuffer(1);
        return 1;
    }
    return 0;
}

// The rain: drops all round the camera.
// FUNCTION: SPEL 0x4328b0
void fn_4328b0(Emitter *e)
{
    e->hook = emitter_to_camera;
    e->yaw = 0.0f;
    e->yaw_spread = 6.2831855f;
    e->pitch = 0.0f;
    e->pitch_spread = 0.0f;
    e->speed = 2.0f;
    e->speed_spread = 0.05f;
    e->max = 200;
    e->count = 0;
    e->rate = 10;
    e->rate_spread = 5;
    e->life = 50;
    e->life_spread = 15;
    e->colour.r = 0.5f;
    e->colour.g = 0.5f;
    e->colour.b = 0.5f;
    e->colour_spread.r = 0.1f;
    e->colour_spread.g = 0.1f;
    e->colour_spread.b = 0.1f;
    e->end_colour.r = 0.5f;
    e->end_colour.g = 0.5f;
    e->end_colour.b = 0.5f;
    e->end_colour_spread.r = 0.1f;
    e->end_colour_spread.g = 0.1f;
    e->end_colour_spread.b = 0.1f;
    e->gravity.x = 0.0f;
    e->gravity.y = -0.1f;
    e->gravity.z = 0.0f;
    e->on = particle_rain_on;
}
