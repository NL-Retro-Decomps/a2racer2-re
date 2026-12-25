// pth_main.cpp: the paths that trains, planes, buses and the like follow. The file is named by its
// __FILE__; the names are ours.
#include "spel.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

#define PTH_MAIN "C:\\work\\A2racII\\Game\\pth_main.cpp"

// An object on a path; handlers get a pointer to it.
struct PathObject {
    int running;             // +0x00
    int steps;               // +0x04 the frames from start to end
    int step;                // +0x08
    float t;                 // +0x0c 0.5 at the start
    int object;              // +0x10 index into the vehicles, -1 for none
    int f14;                 // +0x14
    int path;                // +0x18
    int f1c;                 // +0x1c 1: when it ends another takes its place (0x434df0)
    int closed;              // +0x20 the path goes back to its first point
};
struct ActivePath {
    int active;              // +0x00
    PathObject object;       // +0x04
};
// GLOBAL: SPEL 0x4e0580
extern ActivePath active_paths[10];

struct PathPoint {
    int f00;
    float x, y, z;
};
// A path of etappeN.pth.
struct Path {
    int chunk;               // +0x000 the road chunk that starts it, 0 for none
    int end_chunk;           // +0x004 the one that ends it (0x434670), 0 for none
    int type;                // +0x008 index into path_types
    int lap;                 // +0x00c the lap it starts in, 0 for every lap
    int time;                // +0x010 milliseconds
    int nr_points;           // +0x014
    PathPoint points[50];    // +0x018
    int used;                // +0x338 it started in this lap
};
// GLOBAL: SPEL 0x4e0710
extern Path paths[20];
// GLOBAL: SPEL 0x4e47c0
extern int nr_paths;
// GLOBAL: SPEL 0x4e47c4
extern int paths_lap;
// GLOBAL: SPEL 0x496750
extern int paths_chunk;

struct PathType {
    int (*start)(int path);
    int (*move)(PathObject *p);
    void (*end)(PathObject *p);
};
// GLOBAL: SPEL 0x4966f0
extern PathType path_types[8];
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// GLOBAL: SPEL 0x4d9ad4
extern int laps_done;
// GLOBAL: SPEL 0x4a7090
extern int path_camera;
// GLOBAL: SPEL 0x4969f8
extern const char *bus_anims[5];

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *to, const char *fmt, ...);
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x43f770
int add_object(D3DVECTOR pos, D3DVECTOR rotation, int anim, int a, int b, int c, int d, int e);

inline Path &path(int i)
{
#line 67
    if (i < 0 || i >= nr_paths) fatal_error("%s (%d) Path does not exist! \nIndex: %d", PTH_MAIN, __LINE__, i);
    return paths[i];
}

inline ActivePath &active_path(int i)
{
    if (i < 0 || i >= 10)
        fatal_error("%s (%d) Illegal index active path! \nIndex: %d", PTH_MAIN, 551, i);
    return active_paths[i];
}

// FUNCTION: SPEL 0x433710
void load_paths()
{
    int version;
    char name[32];
    int i;
    wsprintfA(name, "etappe%d.pth", etappe);
    FILE *f = fopen(name, "r+b");
    if (!f) {
        nr_paths = 0;
        return;
    }
    fread(&version, 4, 1, f);
    if (version != -1)
        fatal_error("%s (%d) Incorrect version path file.\nversion: %d track: %d ", PTH_MAIN, 102, version, etappe);
    fread(&nr_paths, 4, 1, f);
    for (i = 0; i < nr_paths; i++) {
        fread(&path(i).chunk, 4, 1, f);
        fread(&path(i).end_chunk, 4, 1, f);
        fread(&path(i).type, 4, 1, f);
        fread(&path(i).lap, 4, 1, f);
        fread(&path(i).time, 4, 1, f);
        fread(&path(i).nr_points, 4, 1, f);
        // LIKELY a bug: the file and the line are missing.
        if (path(i).nr_points > 50)
            fatal_error("%s (%d) Not enough memory allocated for path points!n\t\t\t\t\t\tPath nr: %d Path type: %d, Nr path points: %d", i, path(i).type, path(i).nr_points);
        fread(path(i).points, 16, path(i).nr_points, f);
    }
    fclose(f);
}

// FUNCTION: SPEL 0x433a00
void init_paths()
{
    int i;
    load_paths();
    for (i = 0; i < 10; i++)
        active_paths[i].active = 0;
    for (i = 0; i < nr_paths; i++)
        path(i).used = 0;
}

// The steps become a multiple of the number of pieces.
inline void round_steps(PathObject *p)
{
    int n;
    if (p->closed)
        n = path(p->path).nr_points;
    else
        n = path(p->path).nr_points - 1;
    p->steps = p->steps / n * n;
}

// FUNCTION: SPEL 0x433a70
void round_path_steps(PathObject *p)
{
    round_steps(p);
}

inline float power(float x, int n)
{
    float result = x;
    while (--n)
        result *= x;
    return result;
}

// A place on the curve from v[0] to v[1], with the slopes v[2] and v[3] there (Hermite).
// Not matching yet.
// FUNCTION: SPEL 0x434030
float curve_point(const float *v, int step, int steps)
{
    if (step > steps)
        fatal_error(" (%d) [%s] t(%d) bigger then number of steps(%d)", 178, PTH_MAIN, step, steps);
    float t = (float)step / steps;
    float h0 = power(t, 3) * 2.0f - power(t, 2) * 3.0f - -1.0f;
    float h1 = power(t, 3) * -2.0f + power(t, 2) * 3.0f;
    float h2 = power(t, 3) - power(t, 2) * 2.0f + t;
    float h3 = power(t, 3) - power(t, 2);
    return h0 * v[0] + h1 * v[1] + h2 * v[2] + h3 * v[3];
}

// Where an object is on a path after a number of the path's steps. t is how round the corners are.
// FUNCTION: SPEL 0x433b10
D3DVECTOR path_point(int index, int steps, int step, float t, int closed)
{
    Path p = path(index);
    int n, i, before, next, after, at, piece;
    if (path(index).nr_points <= 0)
        fatal_error("%s (%d) Path contains no points! \nIndex path: %d", PTH_MAIN, 247, index);
    if (path(index).nr_points == 1)
        return D3DVECTOR(p.points[0].x, p.points[0].y, p.points[0].z);
    if (closed)
        n = path(index).nr_points;
    else
        n = path(index).nr_points - 1;
    piece = steps / n;
    i = step / piece;
    if (closed) {
        if (i > path(index).nr_points - 1)
            i = path(index).nr_points - 1;
    } else {
        if (i > path(index).nr_points - 2)
            i = path(index).nr_points - 2;
    }
    at = step - piece * i;
    if (at < 0)
        at = 0;
    if (at >= piece)
        piece = at + 1;
    before = i - 1;
    next = i + 1;
    after = i + 2;
    if (closed) {
        if (before < 0)
            before = path(index).nr_points - 1;
        if (next > path(index).nr_points - 1) {
            next = 0;
            after = 1;
        } else if (after > path(index).nr_points - 1)
            after = 0;
    } else {
        if (before < 0)
            before = 0;
        if (next > path(index).nr_points - 1)
            next = path(index).nr_points - 1;
        if (after > path(index).nr_points - 1)
            after = path(index).nr_points - 1;
    }
    float v[4];
    D3DVECTOR place;
    v[0] = p.points[i].x;
    v[1] = p.points[next].x;
    v[2] = (p.points[next].x - p.points[before].x) * t;
    v[3] = (p.points[after].x - p.points[i].x) * t;
    place.x = curve_point(v, at, piece);
    v[0] = p.points[i].y;
    v[1] = p.points[next].y;
    v[2] = (p.points[next].y - p.points[before].y) * t;
    v[3] = (p.points[after].y - p.points[i].y) * t;
    place.y = curve_point(v, at, piece);
    v[0] = p.points[i].z;
    v[1] = p.points[next].z;
    v[2] = (p.points[next].z - p.points[before].z) * t;
    v[3] = (p.points[after].z - p.points[i].z) * t;
    place.z = curve_point(v, at, piece);
    return place;
}

// FUNCTION: SPEL 0x434150
int move_path(PathObject *p)
{
    if (!p->running)
        return 0;
    if (p->path < 0 || p->path >= nr_paths)
        fatal_error("%s (%d) Path does not exist! \nPath: %d, paths available: %d", PTH_MAIN, 432, p->path, nr_paths);
    int type = path(p->path).type;
    if (type < 0 || type >= 8)
        fatal_error("%s (%d) Unknown path type! \nPath: %d, path type: %d", PTH_MAIN, 440, p->path, type);
    if (!path_types[type].move)
        fatal_error("%s (%d) NULL pointer for path handling function! \nPath: %d, path type: %d", PTH_MAIN, 447, p->path, type);
    return path_types[type].move(p);
}

inline int free_path()
{
    for (int i = 0; i < 10; i++)
        if (!active_paths[i].active)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x434220
int start_path(const PathObject *p)
{
    int n = free_path();
    if (n == -1)
        return -1;
    active_paths[n].object = *p;
    int i = active_paths[n].object.path;
    active_paths[n].object.steps = (int)(paths[i].time * 0.001f / game_timer.get_dt());
    active_paths[n].object.step = 0;
    if (!paths[i].time)
        fatal_error("%s (%d) Time not set for path %d", PTH_MAIN, 519, i);
    active_paths[n].active = 1;
    round_steps(&active_paths[n].object);
    return n;
}

// FUNCTION: SPEL 0x434380
void move_paths()
{
    for (int i = 0; i < 10; i++) {
        int type;
        if (active_paths[i].active && (type = move_path(&active_paths[i].object)) != 0) {
            type = path(active_path(i).object.path).type;
            if (type < 0 || type >= 8)
                fatal_error("%s (%d) Incorrect path type: %d", PTH_MAIN, 559, type);
            if (path_types[type].end)
                path_types[type].end(&active_paths[i].object);
            active_paths[i].active = 0;
        }
    }
}

// FUNCTION: SPEL 0x434460
void start_paths()
{
    int i;
    int old = paths_chunk;
    paths_chunk = player_chunk;
    if (old != player_chunk) {
        if (paths_lap != laps_done) {
            for (i = 0; i < nr_paths; i++)
                paths[i].used = 0;
            paths_lap = laps_done;
        }
        for (i = 0; i < nr_paths; i++) {
            if (paths[i].chunk && paths[i].chunk == player_chunk && (paths[i].lap == laps_done + 1 || !paths[i].lap) && !paths[i].used) {
                int type = paths[i].type;
                if (type < 0 || type >= 8)
                    fatal_error("%s (%d) Incorrect path type: %d", PTH_MAIN, 655, type);
                if (path_types[type].start && path_types[type].start(i))
                    paths[i].used++;
            }
        }
    }
}

// FUNCTION: SPEL 0x432a10
int start_camera_path(int path)
{
    PathObject p;
    p.running = 1;
    p.t = 0.5f;
    p.f14 = path_camera;
    p.object = -1;
    p.path = path;
    p.f1c = 0;
    p.closed = 1;
    change_active_camera(6);
    start_path(&p);
    return 1;
}

// FUNCTION: SPEL 0x434550
int start_plane(int path)
{
    PathObject p;
    int anim = get_anim_name_index("A_VLIEGT_ANIM");
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, 0, 0, 0, 0);
    vehicles[object].sample = 44;
    p.running = 1;
    p.t = 0.5f;
    p.f14 = -1;
    p.object = object;
    p.path = path;
    p.f1c = 0;
    p.closed = 0;
    start_path(&p);
    return 1;
}

// FUNCTION: SPEL 0x434800
int start_round_plane(int path)
{
    PathObject p;
    int anim = get_anim_name_index("E00_ROND_ANIM");
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, 0, 0, 0, 0);
    p.running = 1;
    p.t = 0.5f;
    p.f14 = -1;
    p.object = object;
    p.path = path;
    p.f1c = 0;
    p.closed = 0;
    start_path(&p);
    return 1;
}

// FUNCTION: SPEL 0x434a70
int start_train(int path)
{
    PathObject p;
    int anim = get_anim_name_index("C_TREIN_ANIM");
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, 0, 0, 0, 0);
    vehicles[object].sample = 45;
    p.running = 1;
    p.t = 0.5f;
    p.f14 = -1;
    p.object = object;
    p.path = path;
    p.f1c = 0;
    p.closed = 0;
    start_path(&p);
    return 1;
}

// FUNCTION: SPEL 0x434cf0
int start_bus(int path)
{
    PathObject p;
    int anim = get_anim_name_index(bus_anims[rand() % 5]);
    int object = add_object(D3DVECTOR(0, 0, 0), D3DVECTOR(0, 0, 0), anim, 0, 0, 0, 0, 0);
    vehicles[object].sample = 32;
    p.running = 1;
    p.t = 0.5f;
    p.f14 = -1;
    p.object = object;
    p.path = path;
    p.f1c = 1;
    p.closed = 0;
    start_path(&p);
    return 1;
}

// GLOBAL: SPEL 0x49b014
extern float angle_units;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// GLOBAL: SPEL 0x47fc70
extern const float two_pi;

// Moves the object a step along its path; 1 when the player reaches the path's last chunk.
// FUNCTION: SPEL 0x434670
int move_sound_path(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos, next;
    sndfx_play_object_sample(object, 1);
    if (p->step < p->steps - 2) {
        pos = path_point(p->path, p->steps, p->step, p->t, p->closed);
        next = path_point(p->path, p->steps, p->step + 1, p->t, p->closed);
    }
    vehicles[object].chunk = player_chunk;
    if (p->step < p->steps - 2) {
        p->step++;
        D3DVECTOR d = next - pos;
        d3d_objects[vehicles[object].d3d].yaw = (float)((atan2(d.z, d.x) - pi * 0.5f) * angle_units / two_pi);
        d3d_objects[vehicles[object].d3d].pos = pos;
        d3d_objects[vehicles[object].d3d].update_lod();
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}

// The same without the sound.
// FUNCTION: SPEL 0x4348f0
int move_quiet_path(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos, next;
    if (p->step < p->steps - 2) {
        pos = path_point(p->path, p->steps, p->step, p->t, p->closed);
        next = path_point(p->path, p->steps, p->step + 1, p->t, p->closed);
    }
    vehicles[object].chunk = player_chunk;
    if (p->step < p->steps - 2) {
        p->step++;
        D3DVECTOR d = next - pos;
        d3d_objects[vehicles[object].d3d].yaw = (float)((atan2(d.z, d.x) - pi * 0.5f) * angle_units / two_pi);
        d3d_objects[vehicles[object].d3d].pos = pos;
        d3d_objects[vehicles[object].d3d].update_lod();
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}

// The same as 0x434670.
// FUNCTION: SPEL 0x434b60
int move_sound_path_2(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos, next;
    sndfx_play_object_sample(object, 1);
    if (p->step < p->steps - 2) {
        pos = path_point(p->path, p->steps, p->step, p->t, p->closed);
        next = path_point(p->path, p->steps, p->step + 1, p->t, p->closed);
    }
    vehicles[object].chunk = player_chunk;
    if (p->step < p->steps - 2) {
        p->step++;
        D3DVECTOR d = next - pos;
        d3d_objects[vehicles[object].d3d].yaw = (float)((atan2(d.z, d.x) - pi * 0.5f) * angle_units / two_pi);
        d3d_objects[vehicles[object].d3d].pos = pos;
        d3d_objects[vehicles[object].d3d].update_lod();
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}

class RoadEngine {
public:
    // FUNCTION: SPEL 0x445a10
    int find_chunk(int hint, D3DVECTOR pos);
};
// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;
// FUNCTION: SPEL 0x45e270
void set_matrix_row0(float *m, D3DVECTOR v);
// FUNCTION: SPEL 0x45e290
void set_matrix_row1(float *m, D3DVECTOR v);
// FUNCTION: SPEL 0x45e2b0
void set_matrix_row2(float *m, D3DVECTOR v);

inline void set_anim(int object, int anim)
{
    d3d_objects[vehicles[object].d3d].anim = anim;
}

// A bus or the like: it also slopes with its path. At the end another one starts, when p->f1c says so.
// Not matching yet.
// FUNCTION: SPEL 0x434df0
int move_bus(PathObject *p)
{
    int object = p->object;
    D3DVECTOR pos, next;
    sndfx_play_object_sample(object, 1);
    if (p->step < p->steps - 2) {
        pos = path_point(p->path, p->steps, p->step, p->t, p->closed);
        next = path_point(p->path, p->steps, p->step + 1, p->t, p->closed);
    }
    p->step++;
    if (p->step >= p->steps - 2) {
        if (p->f1c) {
            set_anim(p->object, get_anim_name_index(bus_anims[rand() % 5]));
            p->steps = (int)((rand() % 5 - -5.0f) / game_timer.get_dt());
            round_path_steps(p);
            p->step = 0;
        }
    } else {
        D3DVECTOR d;
        d = next - pos;
        d = Normalize(d);
        int id = vehicles[object].d3d;
        D3DVECTOR right, up;
        right.x = d.z;
        right.y = 0.0f;
        right.z = -d.x;
        up.x = d.y * right.z;
        up.y = d.z * right.x - d.x * right.z;
        up.z = -d.y * right.x;
        set_matrix_row0(d3d_objects[id].matrix, right);
        set_matrix_row1(d3d_objects[id].matrix, up);
        set_matrix_row2(d3d_objects[id].matrix, d);
        d3d_objects[id].matrix[12] = pos.x;
        d3d_objects[id].matrix[13] = pos.y;
        d3d_objects[id].matrix[14] = pos.z;
        vehicles[object].chunk = road_engine.find_chunk(player_chunk, pos);
    }
    if (paths[p->path].end_chunk != 0 && paths[p->path].end_chunk == player_chunk) {
        p->running = 0;
        return 1;
    }
    return 0;
}
