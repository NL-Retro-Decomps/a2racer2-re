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
int new_anim_object3d(int anim, int frame, int (*tick)());

inline C3dObject &light_object(int i) { return d3d_objects[object_light_rows[i].object]; }

// FUNCTION: SPEL 0x41b330
void init_object_lights()
{
    if (object_lights_on) {
        if (f_4d9aac) {
            int no_alpha = !(alpha_source_caps & 16) || !(alpha_dest_caps & 32) || !f_4d9b18;
            if (no_alpha) {
                trace("Object lights disabled: Hardware doesn't support used alpha modes\n");
                object_lights_on = 0;
                return;
            }
            for (int i = 0; i < 20; i++) {
                object_light_rows[i].object = new_anim_object3d(0, 0, fn_458fc0);
                if (object_light_rows[i].object < 0)
                    fatal_error("%s(%d) Couldn't create light object %d!\n", "C:\\work\\A2racII\\Game\\gfx_lght.cpp", 127, i);
                light_object(i).set_kind(2);
                object_light_rows[i].f00 = 0;
                object_light_rows[i].on = 0;
            }
            object_lights_ready = 1;
        } else
            object_lights_on = 0;
    }
}

#include <math.h>
#include "lib3d.h"
#define GFX_LGHT "C:\\work\\A2racII\\Game\\gfx_lght.cpp"

inline LVertex *light_vertices(int mesh) { return d3d_meshes[mesh].lvertices; }

// Colours the mesh of a light: the further from the middle, the more transparent.
// FUNCTION: SPEL 0x41b400
void colour_light(int object, unsigned long colour)
{
    float distances[1000];
    float furthest = 0.0f;
    int i;
    c_mesh &mesh = d3d_meshes[frame3d_ptr[anims3d_ptr[d3d_objects[object].anim].frames[d3d_objects[object].f08]].mesh];
    LVertex *vertices = mesh.lvertices;
    int count = mesh.lvertex_count;
    if (count > 1000)
        fatal_error("%s (%d) Too many vertices in this mesh to make it a light object!\n Nr vertices:%d", GFX_LGHT, 167, count);
    for (i = 0; i < count; i++) {
        float x = vertices[i].x, y = vertices[i].y, z = vertices[i].z;
        distances[i] = (float)sqrt(x * x + y * y + z * z);
        if (distances[i] > furthest)
            furthest = distances[i];
    }
    int alpha = colour >> 24;
    for (i = 0; i < count; i++) {
        int a = alpha - (int)(distances[i] / furthest * alpha);
        vertices[i].colour = (a << 24) | (colour & 0xffffff);
        vertices[i].specular = 0;
    }
}

inline int find_free_light()
{
    for (int i = 0; i < 20; i++)
        if (!object_light_rows[i].f00)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x41b5a0
int new_object_light(int object, int anim, int frame, D3DVECTOR pos, D3DVECTOR angles, unsigned long colour)
{
    if (!object_lights_on)
        return -1;
    if (!object_lights_ready)
        fatal_error("%s (%d) Object lights not initted yet!", GFX_LGHT, 265);
    int i = find_free_light();
    if (i == -1)
        return -1;
    int d3d = object_light_rows[i].object;
    d3d_objects[d3d].anim = anim;
    d3d_objects[d3d].f08 = frame;
    *(D3DVECTOR *)&d3d_objects[d3d].pitch = angles;
    d3d_objects[d3d].pos = pos;
    d3d_objects[d3d].velocity = D3DVECTOR(0.0f, 0.0f, 0.0f);
    d3d_objects[d3d].spin = D3DVECTOR(0.0f, 0.0f, 0.0f);
    d3d_objects[d3d].visible = 1;
    d3d_objects[d3d].update_lod();
    colour_light(d3d, colour);
    object_light_rows[i].f08 = object;
    object_light_rows[i].f00 = 1;
    object_light_rows[i].on = 0;
    return i;
}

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

// FUNCTION: SPEL 0x41b720
void draw_object_lights()
{
    if (object_lights_on) {
        if (!object_lights_ready)
            fatal_error("%s (%d) Object lights not initted yet!", GFX_LGHT, 386);
        if (f_4d9aac) {
            d3_device_interface->lpVtbl->SetRenderState(d3_device_interface, 27, 1);
            d3_device_interface->lpVtbl->SetRenderState(d3_device_interface, 19, 5);
            d3_device_interface->lpVtbl->SetRenderState(d3_device_interface, 20, 6);
            for (int i = 0; i < 20; i++) {
                if (object_light_rows[i].f00 && object_light_rows[i].on == 1) {
                    int d3d = object_light_rows[i].object;
                    d3d_objects[d3d].update_lod();
                    Matrix m = *(Matrix *)d3d_objects[vehicles[object_light_rows[i].f08].d3d].matrix;
                    *(Matrix *)d3d_objects[d3d].matrix = multiply(m, *(Matrix *)d3d_objects[d3d].matrix);
                    light_object(i).draw();
                }
            }
            d3_device_interface->lpVtbl->SetRenderState(d3_device_interface, 27, 0);
        }
    }
}
