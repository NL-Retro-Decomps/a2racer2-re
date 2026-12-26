// gfx_wolk.cpp: the clouds. The file is named by its __FILE__; the names are ours.
#include <stdlib.h>
#include <windows.h>   // move_cloud does not match without it
#include "spel.h"

// FUNCTION: SPEL 0x41f6a0
int check_cloud(int index)
{
    if (index < 0 || index >= 70)
        fatal_error("%s (%d) Cloud index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_wolk.cpp", 101, index);
    return index;
}

// FUNCTION: SPEL 0x41f6d0
int check_cloud_vertex(int index)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) vertex index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_wolk.cpp", 111, index);
    return index;
}

struct CloudVertex {
    float x, y, z, w;
    int color;
    int specular;
    float u, v;
    CloudVertex() {}
};
// 300 bytes per cloud.
struct CloudMatrix {
    float m[3][4];
    D3DVECTOR pos;           // +0x30
    float w;
};
struct Cloud {
    CloudMatrix matrix;      // +0x00
    CloudVertex vertices[6]; // +0x40
    D3DVECTOR speed;         // +0x100
    char pad10c[0xc];
    int steps;               // +0x118 how long it lasts
    int age;                 // +0x11c
    float width;             // +0x120 LIKELY
    float height;            // +0x124 LIKELY
    int active;              // +0x128
};
struct CloudUV {
    float u, v;
};
// GLOBAL: SPEL 0x4d3a18
Cloud clouds[70];
// SYNTHETIC: SPEL 0x41f670
// $E10
// GLOBAL: SPEL 0x489480
extern CloudUV cloud_uv[3][6];
// GLOBAL: SPEL 0x4d9ae0
extern int clouds_on;
// FUNCTION: SPEL 0x41fd80
void new_cloud(int index, D3DVECTOR pos, D3DVECTOR direction);

// FUNCTION: SPEL 0x41f700
void set_cloud_picture(int index)
{
    int picture = clouds[check_cloud(index)].age % 5;
    if (picture >= 3)
        picture = 4 - picture;
    if (picture < 0)
        picture = 0;
    if (picture >= 3)
        picture = 2;
    for (int i = 0; i < 6; i++) {
        clouds[check_cloud(index)].vertices[check_cloud_vertex(i)].u = cloud_uv[picture][i].u;
        clouds[check_cloud(index)].vertices[check_cloud_vertex(i)].v = cloud_uv[picture][i].v;
    }
}

inline int free_cloud()
{
    for (int i = 0; i < 70; i++)
        if (!clouds[check_cloud(i)].active)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x41fff0
void add_clouds(D3DVECTOR pos, D3DVECTOR direction)
{
    if (clouds_on && !(1.0f / game_timer.get_dt() < 12.0f)) {
        for (int n = 0; n < 2; n++) {
            int i = free_cloud();
            if (i == -1)
                break;
            new_cloud(i, pos, direction);
        }
    }
}

// A cloud from above: the middle and the four corners, the first corner again at the end.
// GLOBAL: SPEL 0x4d8c60
extern CloudVertex cloud_fan[6];

// FUNCTION: SPEL 0x4200c0
void init_cloud_fan()
{
    cloud_fan[0].x = 0.0f;
    cloud_fan[0].y = 0.0f;
    cloud_fan[0].z = 0.0f;
    cloud_fan[0].color = 0x508484a4;
    cloud_fan[0].specular = 0;
    cloud_fan[1].x = -3.5f;
    cloud_fan[1].y = -3.5f;
    cloud_fan[1].z = 0.0f;
    cloud_fan[1].color = 0x646464;
    cloud_fan[1].specular = 0;
    cloud_fan[2].x = -3.5f;
    cloud_fan[2].y = 3.5f;
    cloud_fan[2].z = 0.0f;
    cloud_fan[2].color = 0x646464;
    cloud_fan[2].specular = 0;
    cloud_fan[3].x = 3.5f;
    cloud_fan[3].y = 3.5f;
    cloud_fan[3].z = 0.0f;
    cloud_fan[3].color = 0x646464;
    cloud_fan[3].specular = 0;
    cloud_fan[4].x = 3.5f;
    cloud_fan[4].y = -3.5f;
    cloud_fan[4].z = 0.0f;
    cloud_fan[4].color = 0x646464;
    cloud_fan[4].specular = 0;
    cloud_fan[5] = cloud_fan[1];
}

struct CloudCamera {
    char pad00[8];
    D3DVECTOR pos;           // +0x08
    CloudMatrix orientation; // +0x14
    char pad54[0x10c];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<CloudCamera> cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
struct CloudOrder {
    char pad00[0x30];
    float x, y, z;           // +0x30
};

// For qsort: the clouds far from the camera first.
// FUNCTION: SPEL 0x420300
int compare_clouds(const CloudOrder *a, const CloudOrder *b)
{
    D3DVECTOR camera = cameras[camera_ids[active_camera]].pos;
    float ax = a->x, az = a->z, bx = b->x, bz = b->z;
    ax -= camera.x;
    az -= camera.z;
    bx -= camera.x;
    bz -= camera.z;
    float da = (ax * ax) + (az * az);
    float db = bx * bx + bz * bz;
    if (da < db)
        return 1;
    if (da == db)
        return 0;
    return -1;
}

// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9b04
extern int alpha_source_caps;
// GLOBAL: SPEL 0x4d9b08
extern int alpha_dest_caps;
// GLOBAL: SPEL 0x4d9b18
extern int f_4d9b18;
// GLOBAL: SPEL 0x4d3a10
extern int cloud_texture;
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);

// FUNCTION: SPEL 0x4201a0
void init_clouds()
{
    trace("Entry init_clouds\n");
    if (f_4d9aac && (!(alpha_source_caps & 16) || !(alpha_dest_caps & 2) || !f_4d9b18)) {
        trace("Clouds disabled: Hardware doesn't support used alpha modes\n");
        clouds_on = 0;
        return;
    }
    init_cloud_fan();
    for (int i = 0; i < 70; i++) {
        for (int j = 0; j < 6; j++)
            clouds[check_cloud(i)].vertices[check_cloud_vertex(j)] = cloud_fan[j];
        clouds[check_cloud(i)].active = 0;
    }
    cloud_texture = get_texture("S_SFX.PCX");
}


// How much larger a cloud gets before it is gone.
const float cloud_growth = 29.0f;

inline void read_value(float &to, float from)
{
    to = from;
}

// Makes a cloud a bit larger; the four corners lie round the middle.
// FUNCTION: SPEL 0x41f810
void grow_cloud(int index)
{
    float width, height;
    read_value(width, clouds[check_cloud(index)].width);
    read_value(height, clouds[check_cloud(index)].height);
    width += cloud_growth / clouds[check_cloud(index)].steps;
    height += cloud_growth / clouds[check_cloud(index)].steps;
    clouds[check_cloud(index)].vertices[check_cloud_vertex(1)].x = -(width * 0.5f);
    clouds[check_cloud(index)].vertices[check_cloud_vertex(1)].y = -(height * 0.5f);
    clouds[check_cloud(index)].vertices[check_cloud_vertex(2)].x = -(width * 0.5f);
    clouds[check_cloud(index)].vertices[check_cloud_vertex(2)].y = height * 0.5f;
    clouds[check_cloud(index)].vertices[check_cloud_vertex(3)].x = width * 0.5f;
    clouds[check_cloud(index)].vertices[check_cloud_vertex(3)].y = height * 0.5f;
    clouds[check_cloud(index)].vertices[check_cloud_vertex(4)].x = width * 0.5f;
    clouds[check_cloud(index)].vertices[check_cloud_vertex(4)].y = -(height * 0.5f);
    clouds[check_cloud(index)].vertices[check_cloud_vertex(5)] = clouds[check_cloud(index)].vertices[check_cloud_vertex(1)];
    clouds[check_cloud(index)].width = width;
    clouds[check_cloud(index)].height = height;
}

inline void slow_down(D3DVECTOR &v, float n)
{
    v.x *= n;
    v.y *= n;
    v.z *= n;
}

inline unsigned cloud_color(int index, int n)
{
    return clouds[check_cloud(index)].vertices[check_cloud_vertex(n)].color;
}
inline void set_cloud_color(int index, int n, unsigned color)
{
    clouds[check_cloud(index)].vertices[check_cloud_vertex(n)].color = color;
}
inline Cloud &get_cloud(int index)
{
    return clouds[check_cloud(index)];
}

inline void fade_cloud(int index)
{
    unsigned color = cloud_color(index, 0);
    unsigned alpha = (unsigned)cloud_fan[0].color >> 24;
    unsigned step = alpha / get_cloud(index).steps;
    if (step <= 0)
        step = 1;
    alpha = color >> 24;
    if (alpha)
        alpha -= step;
    color = (alpha << 24) | (color & 0xffffff);
    set_cloud_color(index, 0, color);
}

// Moves a cloud on, slower and thinner each time, turned towards the camera.
// FUNCTION: SPEL 0x41fae0
void move_cloud(int index)
{
    set_cloud_picture(index);
    grow_cloud(index);
    fade_cloud(index);
    D3DVECTOR pos;
    CloudMatrix m;
    D3DVECTOR speed = clouds[check_cloud(index)].speed;
    slow_down(clouds[check_cloud(index)].speed, 0.9f);
    pos.x = speed.x + clouds[check_cloud(index)].matrix.pos.x;
    pos.y = speed.y + clouds[check_cloud(index)].matrix.pos.y;
    pos.z = speed.z + clouds[check_cloud(index)].matrix.pos.z;
    m = cameras[camera_ids[active_camera]].orientation;
    clouds[check_cloud(index)].matrix = m;
    clouds[check_cloud(index)].matrix.pos.x = pos.x;
    clouds[check_cloud(index)].matrix.pos.y = pos.y;
    clouds[check_cloud(index)].matrix.pos.z = pos.z;
}

// FUNCTION: SPEL 0x41fd80
void new_cloud(int index, D3DVECTOR pos, D3DVECTOR direction)
{
    CloudMatrix m = cameras[camera_ids[active_camera]].orientation;
    m.pos.x = pos.x;
    m.pos.y = pos.y;
    m.pos.z = pos.z;
    clouds[check_cloud(index)].matrix = m;
    clouds[check_cloud(index)].active = 1;
    clouds[check_cloud(index)].steps = (int)(4.0f / game_timer.get_dt());
    clouds[check_cloud(index)].age = rand() % 3;
    float x = (rand() * (0.25f / 32767.0f) - -0.75f) * direction.x;
    float z = (rand() * (0.25f / 32767.0f) - -0.75f) * direction.z;
    float y = rand() % 35 + 9.0f;
    y /= clouds[check_cloud(index)].steps;
    D3DVECTOR speed;
    speed.x = x;
    speed.y = y;
    speed.z = z;
    clouds[check_cloud(index)].speed = speed;
    clouds[check_cloud(index)].width = 7.0f;
    clouds[check_cloud(index)].height = 7.0f;
    clouds[check_cloud(index)].vertices[0].color = cloud_fan[0].color;
}

// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

inline void use_material(int texture)
{
    material_ptr[current_material]->set_texture_index(texture);
}

// Moves the clouds on and draws them, the ones far away first. When the game is slow it takes them all
// away.
// FUNCTION: SPEL 0x4203d0
void draw_clouds()
{
    if (clouds_on) {
        int i;
        if (1.0f / game_timer.get_dt() < 10.0f) {
            for (i = 0; i < 70; i++)
                clouds[check_cloud(i)].active = 0;
            return;
        }
        use_material(cloud_texture);
        d3_device.set_texture(cloud_texture);
        if (f_4d9aac) {
            d3_device.device->SetRenderState(27, 1);
            d3_device.device->SetRenderState(19, 5);
            d3_device.device->SetRenderState(20, 2);
        }
        for (i = 0; i < 70; i++)
            if (clouds[check_cloud(i)].active)
                move_cloud(i);
        qsort(clouds, 70, sizeof(Cloud), (int (*)(const void *, const void *))compare_clouds);
        for (i = 0; i < 70; i++) {
            if (clouds[check_cloud(i)].active) {
                d3_device.set_world(*(Matrix *)&clouds[check_cloud(i)].matrix);
                if (d3_device.device->DrawPrimitive(6, 2, clouds[check_cloud(i)].vertices, 6, 1))
                    fatal_error("%s (%d) DramPrimitive error\n", "C:\\work\\A2racII\\Game\\gfx_wolk.cpp", 693);
                if (++get_cloud(i).age >= get_cloud(i).steps)
                    clouds[check_cloud(i)].active = 0;
            }
        }
        if (f_4d9aac)
            d3_device.device->SetRenderState(27, 0);
    }
}
