// gfx_wolk.cpp: the clouds. The file is named by its __FILE__; the names are ours.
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
struct Cloud {
    CloudVertex vertices[6]; // +0x00
    char padc0[0x1c];
    int age;                 // +0xdc
    char pade0[8];
    int active;              // +0xe8
    char padec[0x40];
};
struct CloudUV {
    float u, v;
};
// GLOBAL: SPEL 0x4d3a58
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
    char pad14[0x14c];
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
