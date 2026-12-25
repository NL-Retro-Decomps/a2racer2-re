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
struct Spark {
    SparkVertex vertices[6]; // +0x00
    char padc0[0x30];
    int active;              // +0xf0
    char padf4[0x40];
};
// GLOBAL: SPEL 0x4cc0c8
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
