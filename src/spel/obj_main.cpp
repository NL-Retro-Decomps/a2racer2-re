// obj_main.cpp: small methods of the vehicles and other moving objects. The file is named by its
// __FILE__; the methods' names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);

class c_damage {
public:
    virtual ~c_damage();
    int f04;                 // +0x04
};
template <class T> struct ArrayView {
    T *data;
    T &operator[](int i) { return data[i]; }
};
// GLOBAL: SPEL 0x4e6718
extern ArrayView<c_damage *> g_damages;

class c_obj_main {
public:
    c_obj_main();
    ~c_obj_main();
    void release();
    void clear_forces();
    int sub_object(int i);
    void set_sub_object(int i, int object);
    int damage_levels();

    // As Vehicle in spel.h.
    int f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48;
    int sub_objects[4];      // +0x4c
    int sub_object_count;    // +0x5c
    float f60, f64, f68;     // +0x60
    int f6c, f70, f74, f78, f7c, f80;
    int f84, f88, f8c, f90;  // +0x84
    int f94;
    int damage;              // +0x98 index into g_damages
    int damage_mesh;         // +0x9c
};

// FUNCTION: SPEL 0x43f990
c_obj_main::c_obj_main()
{
    f00 = 0;
    f04 = 0;
    f08 = -1;
    f0c = -1;
    f10 = 0;
    f14 = 0;
    f44 = 0;
    f48 = 0;
    f28 = 0;
    f2c = 1;
    f30 = 0;
    f38 = 0;
    f40 = 0;
    f34 = 1;
    f24 = -1;
    f60 = 0;
    f64 = 0;
    f68 = 1.0f;
    f6c = 0;
    f70 = 0;
    f74 = 0;
    f78 = 0;
    f7c = 0;
    f80 = 0;
    f84 = 0;
    f88 = 0;
    f8c = 0;
    f90 = 0;
    sub_object_count = 0;
    sub_objects[0] = 0;
    sub_objects[1] = 0;
    sub_objects[2] = 0;
    sub_objects[3] = 0;
    f94 = -1;
    damage = -1;
    damage_mesh = -1;
}

// FUNCTION: SPEL 0x43fb90
void c_obj_main::clear_forces()
{
    f84 = 0;
    f88 = 0;
    f8c = 0;
    f90 = 0;
}

// FUNCTION: SPEL 0x43fbb0
int c_obj_main::sub_object(int i)
{
    if (i >= sub_object_count)
        fatal_error("%s[%d] : Sub-object not yet initialized (%d)\n", "obj_main.cpp", 204, i);
    return sub_objects[i];
}

// FUNCTION: SPEL 0x43fbe0
void c_obj_main::set_sub_object(int i, int object)
{
    if (i < 0 || i >= 4)
        fatal_error("%s[%d] : illegal sub-object index (%d)\n", "obj_main.cpp", 214, i);
    sub_objects[i] = object;
}

// FUNCTION: SPEL 0x43fc20
int c_obj_main::damage_levels()
{
    return g_damages[damage]->f04;
}

// FUNCTION: SPEL 0x43fa30
c_obj_main::~c_obj_main()
{
    release();
}

// FUNCTION: SPEL 0x440490
void c_obj_main::release()
{
}

void trace(const char *fmt, ...);
class c_mesh_ {
public:
    // FUNCTION: SPEL 0x4545d0
    void restore(int damage);
    char pad00[0xbc];
};
// GLOBAL: SPEL 0x4ea898
extern ArrayView<c_mesh_> d3d_meshes;
// GLOBAL: SPEL 0x4e5dc2
extern int new_draw_objects;
class c_obj_body {
public:
    void add_force(float fx, float fy, float fz, float x, float y, float z);
    void reset_damage();
    char pad00[0x84];
    float force_x;           // +0x84
    float force_y;
    float force_z;
    float torque;            // +0x90
    char pad94[4];
    int damage;              // +0x98
    int damage_mesh;         // +0x9c
};
// FUNCTION: SPEL 0x4409e0
void draw_objects_new(int a, int b, int c, int d);
// FUNCTION: SPEL 0x440b30
void draw_objects_old(int a, int b, int c, int d);

// FUNCTION: SPEL 0x440200
void c_obj_body::reset_damage()
{
    if (damage_mesh != -1 && damage != -1) {
        trace("Resetting damage...\n");
        d3d_meshes[damage_mesh].restore(damage);
    } else
        trace("%s(%d): Damage mesh not initialised!\n", "obj_main.cpp", 337);
}

// FUNCTION: SPEL 0x4407e0
void c_obj_body::add_force(float fx, float fy, float fz, float x, float y, float z)
{
    force_x += fx;
    force_y += fy;
    force_z += fz;
    torque += -z * fx + fz * x;
}

// FUNCTION: SPEL 0x440990
void draw_objects(int a, int b, int c, int d)
{
    if (!new_draw_objects)
        draw_objects_old(a, b, c, d);
    else
        draw_objects_new(a, b, c, d);
}
