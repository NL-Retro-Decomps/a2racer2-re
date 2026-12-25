// gfx_sprk.cpp: the sparks. The file is named by its __FILE__; the names are ours.
#include "spel.h"

struct SparkVertex {
    float x, y, z, w;
    int color;
    int specular;
    float u, v;
    SparkVertex() {}
};
// 308 bytes per spark.
struct SparkMatrix {
    float m[3][4];
    D3DVECTOR pos;           // +0x30
    float w;
};
struct Spark {
    SparkMatrix matrix;      // +0x00
    SparkVertex vertices[6]; // +0x40
    D3DVECTOR move;          // +0x100
    D3DVECTOR spin;          // +0x10c LIKELY
    char pad118[0xc];
    int age;                 // +0x124
    float height;            // +0x128
    int steps;               // +0x12c how long it lasts, LIKELY
    int active;              // +0x130
};
// GLOBAL: SPEL 0x4cc088
Spark sparks[100];
// SYNTHETIC: SPEL 0x41eb30
// $E10
// GLOBAL: SPEL 0x4d3918
extern SparkVertex spark_shape[6];
// GLOBAL: SPEL 0x4cc080
extern int spark_texture;
// GLOBAL: SPEL 0x4d9e34
extern int player_speed;
// FUNCTION: SPEL 0x41ed30
void new_spark(int index, D3DVECTOR pos, D3DVECTOR direction);
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);

inline int check_spark(int index)
{
    if (index < 0 || index >= 100)
        fatal_error("%s (%d) Spark index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_sprk.cpp", 40, index);
    return index;
}

inline int check_spark_vertex(int index)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) vertex index incorrect! Index was:%d", "C:\\work\\A2racII\\Game\\gfx_sprk.cpp", 50, index);
    return index;
}

inline Spark &spark(int i) { return sparks[check_spark(i)]; }

inline int free_spark()
{
    for (int i = 0; i < 100; i++)
        if (!sparks[check_spark(i)].active)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x41f150
void add_sparks(D3DVECTOR pos, D3DVECTOR direction)
{
    int count = player_speed / 10 + 5;
    if (count > 25)
        count = 25;
    for (int n = 0; n < count; n++) {
        int i = free_spark();
        if (i == -1)
            break;
        new_spark(i, pos, direction);
    }
}

// FUNCTION: SPEL 0x41f220
void init_spark_shape()
{
    spark_shape[0].x = -0.225f;
    spark_shape[0].z = 0.0f;
    spark_shape[0].y = -0.225f;
    spark_shape[0].color = 0xffffff;
    spark_shape[0].specular = 0;
    spark_shape[0].u = 0.806846f;
    spark_shape[0].v = 0.185014f;
    spark_shape[1].x = 0.0f;
    spark_shape[1].z = 0.0f;
    spark_shape[1].y = 0.225f;
    spark_shape[1].color = 0xffffff;
    spark_shape[1].specular = 0;
    spark_shape[1].u = 0.806846f;
    spark_shape[1].v = 0.0f;
    spark_shape[2].x = 0.225f;
    spark_shape[2].z = 0.0f;
    spark_shape[2].y = -0.225f;
    spark_shape[2].color = 0xffffff;
    spark_shape[2].specular = 0;
    spark_shape[2].u = 0.99186f;
    spark_shape[2].v = 0.0f;
    spark_shape[3] = spark_shape[2];
    spark_shape[4] = spark_shape[1];
    spark_shape[5] = spark_shape[0];
}

#pragma auto_inline(off)
// FUNCTION: SPEL 0x41f300
void init_sparks()
{
    init_spark_shape();
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 6; j++) {
            int n = check_spark(i);
            sparks[n].vertices[j] = spark_shape[check_spark_vertex(j)];
        }
        spark(i).active = 0;
    }
    spark_texture = get_texture("S_SFX.PCX");
}

// The camera of cam_main.cpp, as far as it is used here.
struct SparkCamera {
    char pad00[0x14];
    SparkMatrix orientation; // +0x14
    char pad54[0x10c];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<SparkCamera> cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;

// Moves a spark on, turned towards the camera.
// FUNCTION: SPEL 0x41eb60
void move_spark(int index)
{
    SparkMatrix m = spark(index).matrix;
    D3DVECTOR move, pos;
    pos = m.pos;
    move = spark(index).move;
    // The game checks the index here for nothing.
    check_spark(index);
    m = cameras[camera_ids[active_camera]].orientation;
    m.pos.x = pos.x + move.x;
    m.pos.y = pos.y + move.y;
    m.pos.z = pos.z + move.z;
    int angle = 2048 / spark(index).steps * spark(index).age;
    m.pos.y += cos_table[(angle + 300) & angle_mask] * spark(index).height;
    spark(index).matrix = m;
}

// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

// FUNCTION: SPEL 0x41f420
void draw_sparks()
{
    material_ptr[current_material]->set_texture_index(spark_texture);
    d3_device.set_texture(spark_texture);
    for (int i = 0; i < 100; i++) {
        if (spark(i).active) {
            move_spark(i);
            d3_device.set_world(*(Matrix *)&spark(i).matrix);
            if (d3_device.device->DrawPrimitive(4, 2, spark(i).vertices, 6, 1))
                fatal_error("%s (%d) DramPrimitive error\n", "C:\\work\\A2racII\\Game\\gfx_sprk.cpp", 412);
            if (++spark(i).age >= spark(i).steps)
                spark(i).active = 0;
        }
    }
}

inline D3DVECTOR &operator/=(D3DVECTOR &v, float s)
{
    v.x /= s;
    v.y /= s;
    v.z /= s;
    return v;
}

inline D3DVECTOR &operator*=(D3DVECTOR &v, float s)
{
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}
// -0.5 to 0.5
inline float part() { return rand() * (1.0f / 32767.0f) - -0.5f; }
inline D3DVECTOR scatter(D3DVECTOR d)
{
    float x = part() * d.x;
    float z = part() * d.z;
    return D3DVECTOR(x, 0.0f, z);
}

// Starts a spark near a place, in about a direction. The faster the player drives the further it goes.
// FUNCTION: SPEL 0x41ed30
void new_spark(int index, D3DVECTOR pos, D3DVECTOR direction)
{
    SparkMatrix m = *(SparkMatrix *)&identity;
    float dx = rand() % 10 * 0.5f;
    m.pos.x = dx + pos.x - 2.5f;
    float dy = rand() % 10 * 0.5f;
    m.pos.y = dy + pos.y - 2.5f;
    float dz = rand() % 10 * 0.5f;
    m.pos.z = dz + pos.z - 2.5f;
    spark(index).matrix = m;
    spark(index).active = 1;
    spark(index).steps = (int)(2.5f / game_timer.get_dt());
    float reach = player_speed * 3.0f;
    direction *= reach;
    spark(index).move = scatter(direction);
    spark(index).move /= spark(index).steps;
    spark(index).spin = D3DVECTOR(rand() % 500 - 250.0f, rand() % 500 - 250.0f, rand() % 500 - 250.0f);
    spark(index).age = 0;
    spark(index).height = (rand() % 50 + player_speed - 25) * 0.02f - -1.5f;
    if (spark(index).height < 1.5f)
        spark(index).height = 1.5f;
    if (spark(index).height > 2.3f)
        spark(index).height = 2.3f;
}
