// pth_objs.cpp: the smoke emitter and the objects that follow a path. The file's name is not known
// (pth_main.cpp follows); this one and the functions' names are ours.
#include <windows.h>   // move_emitter does not match without it
#include "spel.h"
#include <stdlib.h>

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

struct Emitter {
    char pad00[0x78];
    int f78;                 // +0x78
    char pad7c[8];
    int rate;                // +0x84 particles a frame
    int rate_spread;         // +0x88
    char pad8c[0x44];
    int on;                  // +0xd0
    float matrix[16];        // +0xd4
    void (*draw)(Emitter *e); // +0x114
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

struct PathObject {
    char pad00[0x10];
    int object;              // +0x10 index into the vehicles, -1 for none
};
struct Camera {
    char pad00[8];
    D3DVECTOR pos;           // +0x08
    char pad14[0x14c];
};
typedef T_ARRAY<Camera> CameraArray;
// GLOBAL: SPEL 0x4e66a0
extern CameraArray cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// GLOBAL: SPEL 0x4d9af4
extern int particles_on;
// GLOBAL: SPEL 0x4e0460
extern Emitter emitters[1];

// FUNCTION: SPEL 0x431fb0
void fn_431fb0();
// FUNCTION: SPEL 0x432000
void clear_emitter(Emitter *e);
// FUNCTION: SPEL 0x4328b0
void fn_4328b0(Emitter *e);
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x43f950
void free_object(int object);
// FUNCTION: SPEL 0x428a70
void stop_object_sound(int object);
// FUNCTION: SPEL 0x441700
void fn_441700(int object);
// FUNCTION: SPEL 0x432130
int start_emitter(Emitter *e);

// FUNCTION: SPEL 0x431f10
void fn_431f10()
{
}

// FUNCTION: SPEL 0x431f20
void init_emitters()
{
    if (particles_on) {
        fn_431fb0();
        for (int i = 0; i < 1; i++)
            start_emitter(&emitters[i]);
        fn_4328b0(emitters);
    }
}

// FUNCTION: SPEL 0x432130
int start_emitter(Emitter *e)
{
    clear_emitter(e);
    e->f78 = 0;
    return 1;
}

// FUNCTION: SPEL 0x432590
void set_emitter_matrix(Emitter *e, const Matrix *m)
{
    if (e)
        *(Matrix *)e->matrix = *m;
}

// FUNCTION: SPEL 0x432a70
void camera_0()
{
    change_active_camera(0);
}

// FUNCTION: SPEL 0x432d80
void end_siren_path(PathObject *p)
{
    siren(p->object, 0);
    if (p->object != -1)
        free_object(p->object);
}

// FUNCTION: SPEL 0x433380
void end_sound_path(PathObject *p)
{
    if (p->object != -1) {
        stop_object_sound(p->object);
        fn_441700(p->object);
        free_object(p->object);
    }
}

// FUNCTION: SPEL 0x434140
int path_true()
{
    return 1;
}

// FUNCTION: SPEL 0x434640
void end_path(PathObject *p)
{
    if (p->object != -1) {
        stop_object_sound(p->object);
        free_object(p->object);
    }
}

// FUNCTION: SPEL 0x4348d0
void end_quiet_path(PathObject *p)
{
    if (p->object != -1)
        free_object(p->object);
}


// A particle in the list of its emitter.
struct Particle {
    int f00;
    Particle *next;          // +0x04
};
// FUNCTION: SPEL 0x432410
void move_particle(Particle *p, Emitter *e);
// FUNCTION: SPEL 0x432150
void add_particle(Emitter *e);

// FUNCTION: SPEL 0x432520
int move_emitter(Emitter *e)
{
    if (e) {
        Particle *p = (Particle *)e->f78;
        while (p) {
            Particle *next = p->next;
            move_particle(p, e);
            p = next;
        }
        int n = (int)(random_part() * e->rate_spread) + e->rate;
        for (; n > 0; n--)
            add_particle(e);
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x431f60
void move_emitters()
{
    if (particles_on) {
        for (int i = 0; i < 1; i++) {
            if (emitters[i].on) {
                move_emitter(&emitters[i]);
                if (emitters[i].hook)
                    emitters[i].hook(&emitters[i]);
                emitters[i].draw(&emitters[i]);
            }
        }
    }
}

// GLOBAL: SPEL 0x4ea468
extern const Matrix identity;

// The smoke comes from 20 below or above the camera.
// FUNCTION: SPEL 0x432990
void emitter_to_camera(Emitter *e)
{
    int camera = camera_ids[active_camera];
    Matrix m = identity;
    D3DVECTOR pos = cameras[camera].pos;
    m.m[3][0] = pos.x;
    m.m[3][1] = pos.y + 20.0f;
    m.m[3][2] = pos.z;
    set_emitter_matrix(e, &m);
}
