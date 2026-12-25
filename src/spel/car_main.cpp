// car_main.cpp: car shadows and vehicle constructor (discoveries, Car shadows).
#include "spel.h"

// The shadow object index (discoveries: init_car_shadow_object 0x410df0 keeps the index here).
// GLOBAL: SPEL 0x4d9a90
int shadow_object;

// The car's top-gear ceiling in m/s for the checkpoint clock: the upgraded 6th gear's ceiling
// (A[23]) when the gearbox upgrade is owned, else the stock 5th's (A[16]), plus 4.0 with the
// motor upgrade. Its only caller is the checkpoint clock at 0x42433f (discoveries, "The
// checkpoint clock on the highway stages"). The name is ours.
// FUNCTION: SPEL 0x410b00
float car_top_speed(int car)
{
    if (car < 0 || car >= 7)
#line 283 "C:\\work\\A2racII\\Game\\Car_main.cpp"
        fatal_error("%s (%d) Incorrect index car : %d", __FILE__, __LINE__, car);
    float top;
    if (gearbox_upgrade)
        top = car_tweaks[car].field[23];
    else
        top = car_tweaks[car].field[16];
    if (motor_upgrade)
        top -= -4.0f;
    return top;
}

// Fills the 16 vehicle records' anim ids from their names, then starts the player, traffic,
// grid, AI, cops and ADAC. The name is the game's own (the trace before the call in
// init_game).
// FUNCTION: SPEL 0x410b60
void init_game_cars()
{
    char *field = (char *)&car_table[0].anim;
    char *end = field + 16 * sizeof(CarRecord);
    do {
        *(int *)field = get_anim_name_index(field - 14);
        field += sizeof(CarRecord);
    } while ((int)field < (int)end);
    init_player_car();
    fn_40ca70();
    fn_411170();
    fn_4093b0();
    fn_40c8b0();
    fn_40c4f0();
}

// Calls 0x457060 (an accessor from object3d.cpp) with the shadow object index. The name is ours.
// FUNCTION: SPEL 0x410bb0
void fn_410bb0()
{
    extern void fn_457060(int);
    fn_457060(shadow_object);
}

// The 3D library's lists, as far as they are used here.
struct LVertexC {
    float x, y, z;
    int f0c;
    unsigned long colour;    // +0x10
    unsigned long specular;  // +0x14
    float u, v;              // +0x18
};
struct MeshC {
    char pad00[0x80];
    LVertexC *vertices;      // +0x80
    int vertex_count;        // +0x84
    char pad88[0x34];
};
#pragma pack(push, 1)
struct AnimC {
    int count;
    int *frames;             // +0x04
    char f08;
};
#pragma pack(pop)
struct FrameC {
    int mesh;                // +0x00
    int texture;             // +0x04
    int f08, f0c;
};
struct TextureC {
    char pad00[0x24];
    int width;               // +0x24
    char pad28[0x20];
};
// GLOBAL: SPEL 0x4ea898
extern T_ARRAY<MeshC> d3d_meshes;
// GLOBAL: SPEL 0x4ea4f8
extern T_ARRAY<AnimC> anims3d_ptr;
// GLOBAL: SPEL 0x4ea420
extern T_ARRAY<FrameC> frame3d_ptr;
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureC> d3d_texture_list;
// FUNCTION: SPEL 0x458340
int new_anim_object(D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, int (*tick)());

// Makes the square under every car. The name is the game's own.
// FUNCTION: SPEL 0x410df0
void init_car_shadow_object()
{
    D3DVECTOR angles(0.0f, 0.0f, 0.0f);
    D3DVECTOR pos(0.0f, 0.0f, 0.0f);
    int anim = get_anim_name_index("S_SHADOW_ANIM");
    shadow_object = new_anim_object(pos, angles, anim, 0, 0);
    d3d_objects[shadow_object].set_kind(2);
    if (shadow_object < 0)
        fatal_error("(init_car_shadow_object) Not enough 03d objects\n");
    int mesh = frame3d_ptr[anims3d_ptr[d3d_objects[shadow_object].anim].frames[d3d_objects[shadow_object].f08]].mesh;
    int texture = frame3d_ptr[anims3d_ptr[d3d_objects[shadow_object].anim].frames[d3d_objects[shadow_object].f08]].texture;
    if (d3d_meshes[mesh].vertex_count != 4)
        fatal_error("%s[%d] : shadow mesh (%d) is not square\n", "C:\\work\\A2racII\\Game\\Car_main.cpp", 447, mesh);
    d3d_meshes[mesh].vertices[0].colour = 0x80000000;
    d3d_meshes[mesh].vertices[0].specular = 0;
    d3d_meshes[mesh].vertices[1].colour = 0x80000000;
    d3d_meshes[mesh].vertices[1].specular = 0;
    d3d_meshes[mesh].vertices[2].colour = 0x80000000;
    d3d_meshes[mesh].vertices[2].specular = 0;
    d3d_meshes[mesh].vertices[3].colour = 0x80000000;
    d3d_meshes[mesh].vertices[3].specular = 0;
    d3d_meshes[mesh].vertices[0].colour = 0x80000000;
    d3d_meshes[mesh].vertices[1].u = 2.0f / d3d_texture_list[texture].width;
    d3d_meshes[mesh].vertices[1].v = 2.0f / d3d_texture_list[texture].width;
    d3d_meshes[mesh].vertices[0].u = 1.0f - (2.0f / d3d_texture_list[texture].width);
    d3d_meshes[mesh].vertices[0].v = (2.0f / d3d_texture_list[texture].width);
    d3d_meshes[mesh].vertices[3].u = 1.0f - 2.0f / d3d_texture_list[texture].width;
    d3d_meshes[mesh].vertices[3].v = 1.0f - 2.0f / d3d_texture_list[texture].width;
    d3d_meshes[mesh].vertices[2].u = 2.0f / d3d_texture_list[texture].width;
    float v = 1.0f - (2.0f / d3d_texture_list[texture].width);
    d3d_meshes[mesh].vertices[2].v = v;
}
