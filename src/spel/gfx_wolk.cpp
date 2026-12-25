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
