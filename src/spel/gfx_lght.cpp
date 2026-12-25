// gfx_lght.cpp: the objects' lights. The file is named by its __FILE__; the names are ours.

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
struct ObjectLight {
    int on;
    char pad04[12];
};
// GLOBAL: SPEL 0x4aa864
extern ObjectLight object_lights[20];

// FUNCTION: SPEL 0x41b560
void set_object_light(int index, int on)
{
    if (index < 0 || index >= 20)
        fatal_error("%s (%d) Illegal index for object light!\nindex: %d, on_off:%d", "C:\\work\\A2racII\\Game\\gfx_lght.cpp", 214, index, on);
    object_lights[index].on = on;
}

#include "spel.h"

struct ObjectLightRow {
    int f00;
    int on;                  // +0x04
    int f08;
    int object;              // +0x0c
};
// GLOBAL: SPEL 0x4aa860
extern ObjectLightRow object_light_rows[20];
// GLOBAL: SPEL 0x4aa9a0
extern int object_lights_ready;
// GLOBAL: SPEL 0x4d9b0c
extern int object_lights_on;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9b04
extern int alpha_source_caps;
// GLOBAL: SPEL 0x4d9b08
extern int alpha_dest_caps;
// GLOBAL: SPEL 0x4d9b18
extern int f_4d9b18;
// FUNCTION: SPEL 0x458fc0
int fn_458fc0();
// FUNCTION: SPEL 0x457d40
int new_object3d(int a, int b, int (*tick)());

inline C3dObject &light_object(int i) { return d3d_objects[object_light_rows[i].object]; }

// FUNCTION: SPEL 0x41b330
void init_object_lights()
{
    if (object_lights_on) {
        if (f_4d9aac) {
            if (!(alpha_source_caps & 16) || !(alpha_dest_caps & 32) || !f_4d9b18) {
                trace("Object lights disabled: Hardware doesn't support used alpha modes\n");
                object_lights_on = 0;
                return;
            }
            for (int i = 0; i < 20; i++) {
                object_light_rows[i].object = new_object3d(0, 0, fn_458fc0);
                if (object_light_rows[i].object < 0)
                    fatal_error("%s(%d) Couldn't create light object %d!\n", "C:\\work\\A2racII\\Game\\gfx_lght.cpp", 127, i);
                light_object(i).f95 = 2;
                object_light_rows[i].f00 = 0;
                object_light_rows[i].on = 0;
            }
            object_lights_ready = 1;
        } else
            object_lights_on = 0;
    }
}
