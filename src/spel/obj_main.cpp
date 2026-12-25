// obj_main.cpp: small methods of the vehicles and other moving objects. The file is named by its
// __FILE__; the methods' names are ours.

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
};
// GLOBAL: SPEL 0x4e6718
extern ArrayView<c_damage *> g_damages;

class c_obj_main {
public:
    ~c_obj_main();
    void release();
    void clear_forces();
    int sub_object(int i);
    void set_sub_object(int i, int object);
    int damage_f04();

    char pad00[0x4c];
    int sub_objects[4];      // +0x4c
    int sub_object_count;    // +0x5c
    char pad60[0x24];
    int f84, f88, f8c, f90;  // +0x84
    char pad94[4];
    int damage;              // +0x98 index into g_damages
    char pad9c[4];
};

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
int c_obj_main::damage_f04()
{
    return g_damages.data[damage]->f04;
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
extern int new_damage_model;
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
void damage_new(int a, int b, int c, int d);
// FUNCTION: SPEL 0x440b30
void damage_old(int a, int b, int c, int d);

// FUNCTION: SPEL 0x440200
void c_obj_body::reset_damage()
{
    if (damage_mesh != -1 && damage != -1) {
        trace("Resetting damage...\n");
        d3d_meshes.data[damage_mesh].restore(damage);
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
void damage_object(int a, int b, int c, int d)
{
    if (!new_damage_model)
        damage_old(a, b, c, d);
    else
        damage_new(a, b, c, d);
}
