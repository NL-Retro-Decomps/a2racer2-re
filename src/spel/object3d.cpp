// object3d.cpp: the 3D objects. The file is named by its __FILE__ (OBJECT3D.CPP, 0x458fd0).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct Matrix {
    float m[16];
    Matrix() {}
};
// GLOBAL: SPEL 0x4ea468
extern Matrix identity;
struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) { x = a; y = b; z = c; }
    void operator+=(const Vec3 &v) { x += v.x; y += v.y; z += v.z; }
};
// FUNCTION: SPEL 0x458fc0
int fn_458fc0(int object);

#pragma pack(push, 1)
class c_3dobject {
public:
    c_3dobject();
    ~c_3dobject();
    void update();
    // That these return what they set is LIKELY: the compiler gives them that much weight inline.
    Vec3 set_pos(Vec3 v) { pos = v; return pos; }
    Vec3 set_angles(Vec3 v) { angles = v; return angles; }
    // FUNCTION: SPEL 0x459360
    void update_lod();
    void draw();
    void add_to_order();
    int kind;                // +0x00 1 one mesh, 2 an animation, 0 to 2
    int anim;                // +0x04
    int frame;               // +0x08
    int f0c;
    Matrix matrix;           // +0x10
    Vec3 pos;                // +0x50
    Vec3 speed;              // +0x5c
    Vec3 turning;            // +0x68
    Vec3 angles;             // +0x74
    int f80;                 // +0x80
    char shown;              // +0x84
    int every;               // +0x85 how many updates for one tick, -1 unused
    int texture;             // +0x89 -1 for the animation's
    int mesh;                // +0x8d -1 for the animation's
    int (*tick)(int object); // +0x91
    int has_lod;             // +0x95
};

// FUNCTION: SPEL 0x462bd0
void init_draw_order(int n);
// FUNCTION: SPEL 0x462cd0
void exit_draw_order();
#pragma pack(pop)

// GLOBAL: SPEL 0x4ea9e0
T_ARRAY<c_3dobject> d3d_objects_list("_d3d_objects", "c_3dobject");

// SYNTHETIC: SPEL 0x456ec0
// $E6
// SYNTHETIC: SPEL 0x456ed0
// $E1
// SYNTHETIC: SPEL 0x456fb0
// $E5
// SYNTHETIC: SPEL 0x456fc0
// $E4

// SYNTHETIC: SPEL 0x4642c0
// ?get_data@?$T_ARRAY@Vc_3dobject@@@@QAEAAVc_3dobject@@HPBDH@Z

// SYNTHETIC: SPEL 0x464160
// ?init@?$T_ARRAY@Vc_3dobject@@@@QAEXH@Z

// FUNCTION: SPEL 0x457040
int init_objects3d(int n)
{
    d3d_objects_list.init(n);
    init_draw_order(1000);
    return 0;
}

// FUNCTION: SPEL 0x457060
void free_object3d(int i)
{
    d3d_objects_list[i].every = -1;
    d3d_objects_list[i].has_lod = 1;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 49).mesh = -1;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 50).texture = -1;
    d3d_objects_list.free(i);
}

// FUNCTION: SPEL 0x457320
void exit_objects3d()
{
    d3d_objects_list.exit();
    exit_draw_order();
}

int new_object3d();
// FUNCTION: SPEL 0x4573a0
int new_mesh_object3d(int mesh, int texture, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 67).kind = 1;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 69).mesh = mesh;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 70).texture = texture;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 72).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 73).every = 1;
    return i;
}

// FUNCTION: SPEL 0x457670
int new_object3d()
{
    return d3d_objects_list.get_new();
}

// FUNCTION: SPEL 0x457710
int new_mesh_object3d_at(Vec3 pos, int mesh, int texture, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 82).kind = 1;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 84).mesh = mesh;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 85).texture = texture;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 86).set_pos(pos);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 88).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 89).every = 1;
    return i;
}

// FUNCTION: SPEL 0x457a10
int new_mesh_object3d_turned(Vec3 pos, Vec3 angles, int mesh, int texture, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 98).kind = 1;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 100).mesh = mesh;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 101).texture = texture;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 102).set_pos(pos);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 103).set_angles(angles);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 105).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 106).every = 1;
    return i;
}

// FUNCTION: SPEL 0x457d40
int new_anim_object3d(int anim, int frame, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 115).kind = 2;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 116).anim = anim;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 117).frame = frame;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 119).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 120).every = 1;
    return i;
}

// FUNCTION: SPEL 0x458010
int new_anim_object3d_at(Vec3 pos, int anim, int frame, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 129).kind = 2;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 130).anim = anim;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 131).frame = frame;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 133).set_pos(pos);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 135).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 136).every = 1;
    return i;
}

// FUNCTION: SPEL 0x458340
int new_anim_object3d_turned(Vec3 pos, Vec3 angles, int anim, int frame, int (*tick)(int object))
{
    int i = new_object3d();
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 145).kind = 2;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 146).anim = anim;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 147).frame = frame;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 149).set_pos(pos);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 150).set_angles(angles);
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 152).tick = tick;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 153).every = 1;
    return i;
}

// An animation: its frames' numbers.
#pragma pack(push, 1)
struct anim3d_t {
    int count;               // +0x00
    int *frames;             // +0x04
    char f08;                // +0x08
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4ea4f8
extern T_ARRAY<anim3d_t> anims3d_ptr;
struct frame3d_t {
    int mesh;                // +0x00
    int texture;             // +0x04
    int lm_mesh;             // +0x08
    int lt_texture;          // +0x0c
};
// GLOBAL: SPEL 0x4ea420
extern T_ARRAY<frame3d_t> frame3d_ptr;

// GLOBAL: SPEL 0x4eab8c
extern int updates;
// GLOBAL: SPEL 0x4eab90
extern int objects_drawn;

// FUNCTION: SPEL 0x458690
void update_objects3d()
{
    for (int i = 0; i < d3d_objects_list.count; i++)
        if (d3d_objects_list.get_used(i) && d3d_objects_list.get_data(i, "OBJECT3D.CPP", 166).every > 0 && updates++ % d3d_objects_list.get_data(i, "OBJECT3D.CPP", 167).every == 0) {
            if (d3d_objects_list.get_data(i, "OBJECT3D.CPP", 171).kind == 2) {
                d3d_objects_list.get_data(i, "OBJECT3D.CPP", 172).frame++;
                if (anims3d_ptr.get_data(d3d_objects_list.get_data(i, "OBJECT3D.CPP", 173).anim, "OBJECT3D.CPP", 173).count == 0)
                    fatal_error(" %s(%d) : divide by zero...\n", "OBJECT3D.CPP", 174);
                d3d_objects_list.get_data(i, "OBJECT3D.CPP", 176).frame %= anims3d_ptr.get_data(d3d_objects_list.get_data(i, "OBJECT3D.CPP", 176).anim, "OBJECT3D.CPP", 176).count;
            }
            if (d3d_objects_list.get_data(i, "OBJECT3D.CPP", 179).tick)
                if (d3d_objects_list.get_data(i, "OBJECT3D.CPP", 180).tick(i))
                    fatal_error(" %s(%d) : Error Execute objectfuncion : %d\n", "OBJECT3D.CPP", 181, i);
        }
}

#include "com.h"
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
#define MATERIAL_INL "c:\\visual~1\\dplib\\material.inl"
struct TextureInfo {
    unsigned long handle;    // +0x00
    char pad04[0x44];
};
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureInfo> d3d_texture_list;
struct IDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall SetTransform(int state, const Matrix *m) = 0;         // +0x68
};
class LibDevice {
public:
    char pad00[0x21c];
    Matrix world;            // +0x21c
    IDevice_ *device;        // +0x25c
    char pad260[0x14];
    int ready;               // +0x274
    char pad278[0x1c];
    int texture;             // +0x294

    void check(const char *file, int line)
    {
        if (ready != 1)
            fatal_error(" %s(%d) : device was not initialised\n", "c:\\visual~1\\dplib\\d3dev.h", 175);
    }
    void set_world_copy(Matrix m)
    {
        check(D3DEV_INL, 17);
        world = m;
        long result = device->SetTransform(1, &world);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 20, d3d_error(result));
    }
    // FUNCTION: SPEL 0x463f60
    void set_world(const Matrix &m);
    // FUNCTION: SPEL 0x463fd0
    void set_texture(int index);
};
// GLOBAL: SPEL 0x4ea5a0
extern LibDevice d3_device;
class LibMaterial {
public:
    // FUNCTION: SPEL 0x463e90
    void set_texture_index(int index);
};
// GLOBAL: SPEL 0x4ea980
extern T_ARRAY<LibMaterial *> material_ptr;
// GLOBAL: SPEL 0x49b008
extern int current_material;

struct draw_info_t {
    int mesh;                // +0x00
    int texture;             // +0x04
    const Matrix *matrix;    // +0x08
};
// GLOBAL: SPEL 0x4ea8e0
extern T_ARRAY<draw_info_t> draw_order;
// FUNCTION: SPEL 0x462d30
void free_draw_order();
// FUNCTION: SPEL 0x463270
void sort_draw_order(int method);
// FUNCTION: SPEL 0x463000
int add_draw_order_matrix(int mesh, int order, const Matrix *matrix);
// FUNCTION: SPEL 0x454110
void draw_mesh(int i);
// FUNCTION: SPEL 0x453d10
void draw_mesh_with(int mesh, int texture);

// FUNCTION: SPEL 0x458ae0
void draw_objects3d(int method)
{
    int i;
    int last = -1;
    objects_drawn = 0;
    switch (method) {
    case 0:
        for (i = 0; i < d3d_objects_list.count; i++)
            if (d3d_objects_list.get_used(i) && d3d_objects_list.get_data(i, "OBJECT3D.CPP", 204).every > 0 && d3d_objects_list.get_data(i, "OBJECT3D.CPP", 205).shown)
                d3d_objects_list.get_data(i, "OBJECT3D.CPP", 206).draw();
        break;
    case 1:
    case 2:
        free_draw_order();
    case 3:
    case 4:
        for (i = 0; i < d3d_objects_list.count; i++)
            if (d3d_objects_list.get_used(i) && d3d_objects_list.get_data(i, "OBJECT3D.CPP", 220).every > 0 && d3d_objects_list.get_data(i, "OBJECT3D.CPP", 221).shown)
                d3d_objects_list.get_data(i, "OBJECT3D.CPP", 222).add_to_order();
        sort_draw_order(method);
        for (i = 0; i < draw_order.count; i++)
            if (draw_order.get_used(i)) {
                int mesh = draw_order[i].mesh;
                int texture = draw_order[i].texture;
                d3_device.set_world(*draw_order[i].matrix);
                if (last != texture) {
                    last = texture;
                    material_ptr.get_data(current_material, "OBJECT3D.CPP", 241)->set_texture_index(texture);
                    d3_device.set_texture(texture);
                }
                if (draw_order.get_used(i))
                    draw_mesh(mesh);
            }
        break;
    }
}

// FUNCTION: SPEL 0x458fc0
int fn_458fc0(int object)
{
    return 0;
}

// Not used by the code we have; the compiler orders the operands of the last sum by how many names came
// before, and this gives the right number. That the game had something like it here is not known.
inline float sum_of(float a, float b) { return a + b; }

// FUNCTION: SPEL 0x458fd0
int move_object3d(int i)
{
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 263).pos += d3d_objects_list.get_data(i, "OBJECT3D.CPP", 263).speed;
    d3d_objects_list.get_data(i, "OBJECT3D.CPP", 264).angles += d3d_objects_list.get_data(i, "OBJECT3D.CPP", 264).turning;
    return 0;
}

// Not matching yet.
// FUNCTION: SPEL 0x459250
c_3dobject::c_3dobject()
{
    f80 = -1;
    texture = -1;
    mesh = -1;
    every = -1;
    frame = -1;
    anim = -1;
    pos = Vec3(0.0f, 0.0f, 0.0f);
    angles = Vec3(0.0f, 0.0f, 0.0f);
    kind = 2;
    has_lod = 1;
    speed = Vec3(0.0f, 0.0f, 0.0f);
    matrix = identity;
    tick = fn_458fc0;
    shown = 1;
}

// FUNCTION: SPEL 0x459340
c_3dobject::~c_3dobject()
{
}

// FUNCTION: SPEL 0x459350
void c_3dobject::update()
{
    if (has_lod == 1)
        update_lod();
}

// FUNCTION: SPEL 0x459460
void c_3dobject::draw()
{
    update();
    int texture;
    if (this->texture == -1)
        texture = frame3d_ptr.get_data(anims3d_ptr.get_data(anim, "OBJECT3D.CPP", 350).frames[frame], "OBJECT3D.CPP", 350).texture;
    else
        texture = this->texture;
    int mesh;
    if (this->mesh == -1)
        mesh = frame3d_ptr.get_data(anims3d_ptr.get_data(anim, "OBJECT3D.CPP", 357).frames[frame], "OBJECT3D.CPP", 357).mesh;
    else
        mesh = this->mesh;
    d3_device.set_world_copy(matrix);
    objects_drawn++;
    draw_mesh_with(mesh, texture);
}

class MeshPart {
public:
    // FUNCTION: SPEL 0x456310
    int on_screen();
    char pad00[0x6c];
};
struct ObjectMesh {
    char pad00[0xc];
    MeshPart part;           // +0x0c
    char pad78[0x44];
};
// GLOBAL: SPEL 0x4ea898
extern T_ARRAY<ObjectMesh> d3d_meshes;

// FUNCTION: SPEL 0x459790
void c_3dobject::add_to_order()
{
    update();
    int texture;
    if (this->texture == -1)
        texture = frame3d_ptr.get_data(anims3d_ptr.get_data(anim, "OBJECT3D.CPP", 383).frames[frame], "OBJECT3D.CPP", 383).texture;
    else
        texture = this->texture;
    int mesh;
    if (this->mesh == -1)
        mesh = frame3d_ptr.get_data(anims3d_ptr.get_data(anim, "OBJECT3D.CPP", 390).frames[frame], "OBJECT3D.CPP", 390).mesh;
    else
        mesh = this->mesh;
    d3_device.set_world_copy(matrix);
    if (d3d_meshes.get_data(mesh, "OBJECT3D.CPP", 398).part.on_screen()) {
        objects_drawn++;
        add_draw_order_matrix(mesh, texture, &matrix);
    }
}

// FUNCTION: SPEL 0x459b60
int fn_459b60()
{
    return 0;
}

// FUNCTION: SPEL 0x45e140
Matrix table_rotate_z(int angle);
// FUNCTION: SPEL 0x45e060
Matrix table_rotate_x(int angle);
// FUNCTION: SPEL 0x45e0d0
Matrix table_rotate_y(int angle);
// FUNCTION: SPEL 0x45e450
Matrix multiply(const Matrix &a, const Matrix &b);

// FUNCTION: SPEL 0x459360
void c_3dobject::update_lod()
{
    matrix = identity;
    if (angles.z != 0.0f)
        matrix = multiply(table_rotate_z((int)angles.z), matrix);
    if (angles.x != 0.0f)
        matrix = multiply(table_rotate_x((int)angles.x), matrix);
    if (angles.y != 0.0f)
        matrix = multiply(table_rotate_y((int)angles.y), matrix);
    Vec3 &p = pos;
    matrix.m[12] = p.x;
    matrix.m[13] = p.y;
    matrix.m[14] = p.z;
}
