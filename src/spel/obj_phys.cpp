// obj_phys.cpp: the vehicles' physics and drawing (obj_main.cpp in the game, by its __FILE__). The
// names are ours but those that a string gives.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "lib3d.h"

// Built without /Ob2: the functions call each other.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4ea9e0
extern C3dObjectArray d3d_objects;
typedef int (*object_tick)();
// FUNCTION: SPEL 0x458340
int new_anim_object(D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, object_tick tick);
// FUNCTION: SPEL 0x458fc0
int fn_458fc0();
// FUNCTION: SPEL 0x4527b0
int copy_mesh(int mesh);
// FUNCTION: SPEL 0x445d70
int chunks_around(int chunk, int n, int *from, int *to, int *from2, int *to2);
// FUNCTION: SPEL 0x4497f0
void handle_contact();
// FUNCTION: SPEL 0x4499e0
int get_contact();
// FUNCTION: SPEL 0x44a0f0
float move_until_hit(int object, int *hit, float dt);
// FUNCTION: SPEL 0x442020
void rceng_update_object_chunk(int object);
// FUNCTION: SPEL 0x4424b0
void rceng_add_object_in_waypoint_obstacle_list(int object, int is_player);

struct Contact {
    int hit;
    int type;                // +0x04 1 another vehicle
    int a;                   // +0x08
    int b;                   // +0x0c
    int f10, f14, f18;
    D3DVECTOR normal;        // +0x1c
};
// GLOBAL: SPEL 0x4e6760
extern Contact contact_record;

struct PhysicsEntry {
    int used;
    int object;
};
// GLOBAL: SPEL 0x4e4988
extern PhysicsEntry physics_list[500];
// GLOBAL: SPEL 0x4e65d0
extern int g_4e65d0;
// GLOBAL: SPEL 0x4e65d8
extern int g_4e65d8;

struct DamageItem {
    int vertex;
    float x, y, z;
};
class MeshDamage {
public:
    virtual ~MeshDamage();
    int get_change_count()
    {
        trace("Euh, hallo?\n");
        return count;
    }
    DamageItem *get_change(int i) { return &items[i]; }
    int count;               // +0x04
    DamageItem *items;       // +0x08
};
class c_damage {
public:
    virtual ~c_damage();
    MeshDamage *get_changes(int level, int region)
    {
        if (level < 0 || level >= m_levels || region < 0 || region >= 8)
#line 58
            fatal_error("%s(%d): Invalid parameter: m_levels = %d, p_level = %d, p_region = %d.", "obj_dmg.inl", __LINE__, m_levels, level, region);
        return &changes[level][region];
    }
    int m_levels;            // +0x04
    MeshDamage **changes;    // +0x08
};
// GLOBAL: SPEL 0x4e6718
extern T_ARRAY<c_damage *> g_damages;

// FUNCTION: SPEL 0x43f8a0
void init_physics(int object, D3DVECTOR velocity, float yaw_rate, float mass, float e, float width, float length)
{
    trace("Init physics for main-object (%d)\n", object);
    vehicles[object].init_physics(velocity, yaw_rate, mass, e, width, length);
}

// FUNCTION: SPEL 0x43f900
void integrate(int object, float dt, float t, int hit, int moved, const D3DVECTOR *v)
{
    if (dt < 0.0f)
        dt = 0.0f;
    vehicles[object].integrate(dt, t, hit, moved, v);
}

inline int object_mesh(const C3dObject &o)
{
    int mesh;
    switch (o.type) {
    case 2:
        mesh = frame3d_ptr[anims3d_ptr[o.anim].frames[o.f08]].mesh;
        break;
    case 1:
        mesh = o.mesh;
        break;
    }
    return mesh;
}

// FUNCTION: SPEL 0x43fa40
void Vehicle::init(int object, D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, void (*on_tick)(int), void (*on_collision)(int), int f10_, int sample_)
{
    f10 = f10_;
    sample = sample_;
    tick = on_tick;
    collision = on_collision;
    d3d = new_anim_object(pos, angles, anim, frame, fn_458fc0);
    d3d_objects[d3d].effect = object;
    d3d_objects[d3d].set_kind(2);
    d3d_objects[d3d].visible = 1;
    d3d_objects[d3d].update_lod();
    int mesh = object_mesh(d3d_objects[d3d]);
    if (g_damages[mesh]) {
        damage = mesh;
        damage_mesh = copy_mesh(mesh);
    }
}

// FUNCTION: SPEL 0x43fc40
void Vehicle::set_part(int region, int level)
{
    if (level == -1)
        return;
    if (damage_mesh != -1 && damage != -1) {
        int mesh;
        int i;
        trace("Checking object type...\n");
        switch (d3d_objects[d3d].type) {
        case 2:
            trace("Anim.\n");
            mesh = frame3d_ptr[anims3d_ptr[d3d_objects[d3d].anim].frames[d3d_objects[d3d].f08]].mesh;
            break;
        case 1:
            trace("Standard.\n");
            mesh = d3d_objects[d3d].mesh;
            break;
        }
        trace("Hmmm\n");
        if (damage != mesh)
            fatal_error("%s(%d): Mesh used by object has changed!", "obj_main.cpp", 273);
        trace("Hmmm 1\n");
        MeshDamage *l_changes = g_damages[damage]->get_changes(level, region);
        trace("Hmmm 2\n");
        trace("l_changes->get_change_count() = %d.\n", l_changes->get_change_count());
        for (i = 0; i < l_changes->get_change_count(); i++) {
            trace("Hmmm %d A\n", i);
            DamageItem *item = l_changes->get_change(i);
            if (d3d_meshes[damage].vertex_count) {
                trace("Hmmm %d B\n", i);
                Vertex v = d3d_meshes[damage].get_vertex(item->vertex);
                v.x += item->x;
                v.y += item->y;
                v.z += item->z;
                d3d_meshes[damage_mesh].set_vertex(item->vertex, v);
            }
            if (d3d_meshes[damage].lvertex_count) {
                trace("Hmmm %d C\n", i);
                LVertex v = d3d_meshes[damage].get_lvertex(item->vertex);
                v.x += item->x;
                v.y += item->y;
                v.z += item->z;
                d3d_meshes[damage_mesh].set_lvertex(item->vertex, v);
            }
        }
        trace("Hmmm %d\n", i);
    } else
        trace("%s(%d): Cannot apply damage to uninitialised object.\n", "obj_main.cpp", 250);
}

// FUNCTION: SPEL 0x440270
void Vehicle::draw()
{
    int mesh = -1;
    if (damage_mesh != -1 && damage != -1) {
        switch (d3d_objects[d3d].type) {
        case 2:
            break;
        case 1:
            mesh = d3d_objects[d3d].mesh;
            break;
        default:
            goto draw_sub_objects;
        }
        d3d_objects[d3d].mesh = damage_mesh;
        d3d_objects[d3d].draw();
        d3d_objects[d3d].mesh = mesh;
    } else
        d3d_objects[d3d].draw();
draw_sub_objects:
    for (int i = 0; i < sub_object_count; i++) {
        int sub = sub_objects[i];
        d3d_objects[sub].update_lod();
        Matrix &m = (Matrix &)d3d_objects[sub].matrix;
        m = multiply((Matrix &)d3d_objects[d3d].matrix, m);
        d3d_objects[sub].draw();
    }
}

// FUNCTION: SPEL 0x4403b0
void Vehicle::init_physics(D3DVECTOR velocity, float yaw_rate_, float mass, float e, float width, float length)
{
    type = 1;
    if (mass < 0.1f) {
        inverse_mass = 0;
        inverse_inertia = 0;
    } else {
        float inertia = (mass * (1.0f / 12.0f)) * ((width * width) + (length * length));
        inverse_mass = 1.0f / mass;
        inverse_inertia = 1.0f / inertia;
    }
    if (e < 0.0f || e > 1.0f)
        fatal_error("%s[%d] : Invalid coef. of restitution [%f]\n", "obj_main.cpp", 412, e);
    restitution = e;
    (D3DVECTOR &)lateral = velocity;
    yaw_rate = yaw_rate_;
}

inline float round4(float f) { return (int)(f * 10000.0f) * 0.0001f; }

// FUNCTION: SPEL 0x4404a0
void Vehicle::integrate(float dt, float t, int hit, int moved, const D3DVECTOR *v)
{
    if (dt < 0.0f)
        fatal_error("%s[%d] : Illegal dt [%f] while integrating\n", "obj_main.cpp", 436, dt);
    int angle = (int)floor(d3d_objects[d3d].yaw);
    D3DVECTOR d;
    if (moved)
        d = *v * 10.0f * dt;
    else
        d = (D3DVECTOR &)lateral * t * 10.0f * dt;
    float sine = sin_table[angle & angle_mask];
    float cosine = cos_table[angle & angle_mask];
    float z = (round4(sine * d.x + cosine * d.z));
    float x = (round4(d.x * (cos_table[angle & angle_mask]) - (sin_table[angle & angle_mask]) * d.z));
    float spin = dt * yaw_rate;
    D3DVECTOR &pos = d3d_objects[d3d].pos;
    D3DVECTOR *from = &pos;
    pos.x = from->x + x;
    pos.y = from->y;
    pos.z = from->z + z;
    float turn = spin * angle_units / two_pi;
    if (!hit)
        d3d_objects[d3d].yaw += turn;
    if (!f38) {
        int a = (int)-turn;
        d.x = ((cos_table[a & angle_mask]) * lateral - (sin_table[a & angle_mask]) * speed);
        d.y = f70;
        d.z = ((cos_table[a & angle_mask]) * speed + (sin_table[a & angle_mask]) * lateral);
        (D3DVECTOR &)lateral = d;
    }
    (D3DVECTOR &)lateral += force * inverse_mass * dt;
    yaw_rate += (torque) * inverse_inertia * dt;
}

void update_physics(int chunk, int n, int player);

// FUNCTION: SPEL 0x440850
void update_objects(int chunk, int n, int player)
{
    int from, to, from2, to2;
    int last = vehicles.last_used();
    int wrapped = chunks_around(chunk, n, &from, &to, &from2, &to2);
    for (int i = 0; i <= last; i++) {
        if (vehicles[i].on && vehicles.get_used(i)) {
            if ((vehicles[i].chunk >= from && vehicles[i].chunk <= to) || vehicles[i].always)
                if (vehicles[i].tick)
                    vehicles[i].tick(i);
            if (wrapped && !vehicles[i].always)
                if (vehicles[i].chunk >= from2 && vehicles[i].chunk <= to2)
                    if (vehicles[i].tick)
                        vehicles[i].tick(i);
        }
    }
    update_physics(chunk, n, player);
}

int bounce(int object, float dt, D3DVECTOR *v, float t, int *hit);
// FUNCTION: SPEL 0x442390
void set_on_slope(int object);

#define STEP() \
            rceng_remove_object_in_waypoint_obstacle_list(object); \
            for (k = steps; k > 0; k--) { \
                if (g_4e65d0) \
                    t = move_until_hit(object, &hit, step); \
                if (g_4e65d0 && bounce(object, step, &v, t, &hit)) \
                    integrate(object, step, t, hit, 1, &v); \
                else \
                    integrate(object, step, t, hit, 0, &v); \
                d3d_objects[vehicles[object].d3d].update_lod(); \
                handle_contact(); \
                if (get_contact()) { \
                    if (vehicles[object].collision && !vehicles[object].f3c) \
                        vehicles[object].collision(object); \
                    vehicles[object].f3c = 1; \
                    vehicles[contact_record.a].f3c = 1; \
                    if (contact_record.type == 1) \
                        vehicles[contact_record.b].f3c = 1; \
                } else \
                    vehicles[object].f3c = 0; \
            } \
            rceng_update_object_chunk(object); \
            if (object == player) \
                rceng_add_object_in_waypoint_obstacle_list(object, 1); \
            else \
                rceng_add_object_in_waypoint_obstacle_list(object, 0); \
            set_on_slope(object);

// FUNCTION: SPEL 0x440ea0
void update_physics(int chunk, int n, int player)
{
    int i;
    int hit = 0;
    D3DVECTOR v;
    int from, to, from2, to2;
    float dt;
    dt = (game_timer.get_dt());
    int wrapped = chunks_around(chunk, n, &from, &to, &from2, &to2);
    for (i = 0; i < 500; i++) {
        if (physics_list[i].used) {
            int object = physics_list[i].object;
            float t = 1.0f;
            int k;
            if (vehicles[object].on && vehicles.get_used(object) && vehicles[object].type == 1) {
                vehicles[object].lateral = round4(vehicles[object].lateral);
                vehicles[object].speed = round4(vehicles[object].speed);
                int at = vehicles[object].chunk;
                float step;
                int steps;
                if (object == g_4e65d8) {
                    step = dt * 0.125f;
                    steps = 8;
                } else {
                    steps = 1;
                    step = dt;
                }
                if ((at >= from && at <= to) || vehicles[object].always) {
                    STEP()
                }
                if (wrapped && !vehicles[object].always && at >= from2 && at <= to2) {
                    STEP()
                }
            }
        }
    }
}

// FUNCTION: SPEL 0x441320
void place_on_road(int object)
{
    Matrix m = identity;
    Chunk &c = chunks[vehicles[object].chunk];
    D3DVECTOR right = c.right;
    D3DVECTOR up = c.up;
    D3DVECTOR forward = c.forward;
    m.m[0][0] = right.x;
    m.m[1][0] = up.x;
    m.m[2][0] = forward.x;
    m.m[0][1] = right.y;
    m.m[1][1] = up.y;
    m.m[2][1] = forward.y;
    m.m[0][2] = right.z;
    m.m[1][2] = up.z;
    m.m[2][2] = forward.z;
    Matrix r;
    r = multiply(m, table_rotate_y((int)d3d_objects[vehicles[object].d3d].yaw));
    C3dObject &o = d3d_objects[vehicles[object].d3d];
    r.m[3][0] = o.pos.x;
    r.m[3][1] = o.pos.y;
    r.m[3][2] = o.pos.z;
    (Matrix &)o.matrix = r;
}

inline float dot(const D3DVECTOR &a, const D3DVECTOR &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// FUNCTION: SPEL 0x441490
int bounce(int object, float dt, D3DVECTOR *v, float t, int *hit)
{
    Contact old_contact;
    D3DVECTOR normal;
    if (t != 0.0f && get_contact()) {
        old_contact = contact_record;
        D3DVECTOR old;
        old = (D3DVECTOR &)vehicles[object].lateral;
        normal = contact_record.normal;
        if ((dot(normal, old)) > 0.0f)
            return 0;
        (D3DVECTOR &)vehicles[object].lateral += normal * -((dot(normal, old)) - 10.0f);
        int again;
        t = move_until_hit(object, &again, dt);
        if (again == 1)
            *hit = 1;
        *v = (D3DVECTOR &)vehicles[object].lateral * t;
        (D3DVECTOR &)vehicles[object].lateral = old;
        contact_record = old_contact;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x441630
void add_sub_object(int object, int anim, int frame, D3DVECTOR pos, D3DVECTOR angles)
{
    int n = vehicles[object].sub_object_count;
    if (n >= 4)
        fatal_error("%s[%d] : No more sub-objects available\n", "obj_main.cpp", 1037);
    int sub = new_anim_object(pos, angles, anim, frame, fn_458fc0);
    vehicles[object].set_sub_object(n, sub);
    d3d_objects[sub].f95 = 2;
    d3d_objects[sub].effect = object;
    vehicles[object].sub_object_count++;
}

// FUNCTION: SPEL 0x43f770
int add_object(D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, void (*on_tick)(int), void (*on_collision)(int), int f10, int sample)
{
    int i = vehicles.get_new();
    trace("Adding main-object (%d)\n", i);
    trace("\tanim %d frame %d\n", anim, frame);
    vehicles[i].init(i, pos, angles, anim, frame, on_tick, on_collision, f10, sample);
    return i;
}

// FUNCTION: SPEL 0x457060
void free_object3d(int i);

// FUNCTION: SPEL 0x441700
void free_sub_objects(int object)
{
    int n = vehicles[object].sub_object_count;
    if (n >= 4)
        fatal_error("%s[%d] : Illegal amount of subobjects(%d) to free\n", "obj_main.cpp", 1059, n);
    for (int i = 0; i < n; i++) {
        int sub = vehicles[object].sub_object(i);
        d3d_objects[sub].visible = 0;
        free_object3d(sub);
    }
    vehicles[object].sub_object_count = 0;
}

// FUNCTION: SPEL 0x445cf0
int calc_start_and_end_chunk(int start, int n, int *from, int *to, int *from2, int *to2);
// FUNCTION: SPEL 0x441f00
void call_vehicle_hook(int object);

// Draws the objects on n chunks from start on; the road may go on at its first chunk.
// FUNCTION: SPEL 0x4409e0
void draw_objects_new(int start, int n)
{
    int from, to, from2, to2;
    int last = vehicles.last_used();
    int wraps = calc_start_and_end_chunk(start, n, &from, &to, &from2, &to2);
    for (int i = 0; i <= last; i++) {
        if (vehicles[i].on && vehicles.get_used(i)) {
            if (vehicles[i].chunk >= from && vehicles[i].chunk <= to && vehicles[i].visible) {
                if (vehicles[i].shadow != -1)
                    call_vehicle_hook(i);
                vehicles[i].draw();
            }
            if (wraps && vehicles[i].chunk >= from2 && vehicles[i].chunk <= to2 && vehicles[i].visible) {
                if (vehicles[i].shadow != -1)
                    call_vehicle_hook(i);
                vehicles[i].draw();
            }
        }
    }
}

struct TexturePage {
    char pad00[0x44];
    int paged;               // +0x44
};
class TexturePages {
public:
    TexturePage &operator[](int i) { return data[i]; }
    TexturePage *data;
};
// GLOBAL: SPEL 0x4eaa28
extern TexturePages d3d_texture_list;
inline int object_texture(C3dObject &o)
{
    return frame3d_ptr[anims3d_ptr[o.anim].frames[o.f08]].material;
}

// The same in two rounds: first the objects with a texture of a page, then the others.
// FUNCTION: SPEL 0x440b30
void draw_objects_old(int start, int n)
{
    int from, to, from2, to2;
    int count = 0;
    int last = vehicles.last_used();
    int wraps = calc_start_and_end_chunk(start, n, &from, &to, &from2, &to2);
    int i;
    for (i = 0; i <= last; i++) {
        if (vehicles[i].on && vehicles.get_used(i)) {
            if (vehicles[i].chunk >= from && vehicles[i].chunk <= to && vehicles[i].visible)
                if (d3d_texture_list[object_texture(d3d_objects[vehicles[i].d3d])].paged)
                    vehicles[i].draw();
            if (wraps && vehicles[i].chunk >= from2 && vehicles[i].chunk <= to2 && vehicles[i].visible)
                if (d3d_texture_list[object_texture(d3d_objects[vehicles[i].d3d])].paged)
                    vehicles[i].draw();
            count++;
        }
    }
    // Leaves no code, but keeps the count, which the game never reads.
    if (count == 0)
        count = count;
    for (i = 0; i <= last; i++) {
        if (vehicles[i].on && vehicles.get_used(i)) {
            if (vehicles[i].chunk >= from && vehicles[i].chunk <= to && vehicles[i].visible) {
                if (vehicles[i].shadow != -1)
                    call_vehicle_hook(i);
                if (!d3d_texture_list[object_texture(d3d_objects[vehicles[i].d3d])].paged)
                    vehicles[i].draw();
            }
            if (wraps && vehicles[i].chunk >= from2 && vehicles[i].chunk <= to2 && vehicles[i].visible) {
                if (vehicles[i].shadow != -1)
                    call_vehicle_hook(i);
                if (!d3d_texture_list[object_texture(d3d_objects[vehicles[i].d3d])].paged)
                    vehicles[i].draw();
            }
        }
    }
}
