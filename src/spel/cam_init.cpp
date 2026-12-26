// cam_init.cpp: sets up the cameras of the race. The file's name is not known; this one and the
// functions' names are ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include "spel.h"

#pragma auto_inline(off)

// The camera of cam_main.cpp and cameras.cpp, as far as it is used here.
class c_camera {
public:
    // FUNCTION: SPEL 0x4474f0
    void set_position(D3DVECTOR p);
    // FUNCTION: SPEL 0x4476f0
    void lock_position(int object, D3DVECTOR offset);
    // FUNCTION: SPEL 0x447770
    void set_position_offset(D3DVECTOR offset);
    // FUNCTION: SPEL 0x4477c0
    void unlock_position();
    // FUNCTION: SPEL 0x4477f0
    void lock_target(int object, D3DVECTOR offset);
    // FUNCTION: SPEL 0x447720
    D3DVECTOR get_position_offset();
    // FUNCTION: SPEL 0x447820
    D3DVECTOR get_target_offset();
    // FUNCTION: SPEL 0x447ab0
    void update();
    // FUNCTION: SPEL 0x4478c0
    void unlock_target();
    // FUNCTION: SPEL 0x4475a0
    void enable_dampening(float factor);
    // FUNCTION: SPEL 0x4476d0
    void disable_dampening();
    void set_f7c(int n) { f7c = n; }
    char pad00[8];
    D3DVECTOR position;      // +0x08
    char pad14[0x40];
    D3DVECTOR target;        // +0x54
    char pad60[0x10];
    int position_locked;     // +0x70
    int target_locked;       // +0x74
    int f78;
    int f7c;                 // +0x7c
    char pad80[0xe0];
};
// Must stand before cameras: the place decides the order of the terms of a sum in first_visible_chunk.
// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<c_camera> cameras;
// The race's cameras. One structure: CONFIRMED by the loop of init_all_cameras (0x413ed0), which VC 5.0
// makes two memsets of when these are two arrays.
struct GameCameras {
    int ids[10];             // +0x00 index into cameras
    int chunks[10];          // +0x28 the road chunk each is at
    int active;              // +0x50
    int view_chunk;          // +0x54
};
// GLOBAL: SPEL 0x4a7078
extern GameCameras game_cameras;
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x414b70
void set_view(int view);
// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);
// GLOBAL: SPEL 0x486640
extern int current_view;
// GLOBAL: SPEL 0x4a5c00
extern int temp_camera_object;
// FUNCTION: SPEL 0x446e30
int new_camera();

// GLOBAL: SPEL 0x486644
extern int followed_object;
// GLOBAL: SPEL 0x4d9e28
extern int player_object;
// FUNCTION: SPEL 0x446d80
void init_cameras(int n);
// FUNCTION: SPEL 0x4147f0
void init_player_camera();
// FUNCTION: SPEL 0x414040
void init_temp_camera(int camera);
// FUNCTION: SPEL 0x414140
void init_topview_camera(int camera);

// FUNCTION: SPEL 0x413ed0
void init_all_cameras()
{
    for (int i = 0; i < 10; i++) {
        game_cameras.ids[i] = 0;
        game_cameras.chunks[i] = 1;
    }
    trace("Calling 'init_cameras'\n");
    init_cameras(10);
    trace("Calling 'init_player_camera'\n");
    init_player_camera();
    trace("Calling 'init_start_camera'\n");
    game_cameras.ids[1] = new_camera();
    trace("Calling 'init_temp_camera'\n");
    init_temp_camera(7);
    trace("Calling 'init_ai_cockpit_camera'\n");
    game_cameras.ids[8] = new_camera();
    cameras[game_cameras.ids[8]].lock_position(vehicles[temp_camera_object].d3d, D3DVECTOR(0.0f, 13.5f, 0.0f));
    trace("Calling 'init_topview_camera'\n");
    init_topview_camera(3);
    trace("Calling 'init_tankstation_camera'\n");
    game_cameras.ids[4] = new_camera();
    trace("Calling 'init_any_camera'\n");
    game_cameras.ids[6] = new_camera();
    trace("Calling 'add_camera'\n");
    game_cameras.ids[5] = new_camera();
    trace("Calling 'change_active_camera'\n");
    change_active_camera(0);
    trace("Exiting 'init_game_cameras'\n");
}

// FUNCTION: SPEL 0x414040
void init_temp_camera(int camera)
{
    if (camera < 0 || camera > 10)
        fatal_error("(init_temp_camera) illegal camera index(%d) max. (%d)\n", camera, 10);
    game_cameras.ids[camera] = new_camera();
    cameras[game_cameras.ids[camera]].lock_position(vehicles[temp_camera_object].d3d, D3DVECTOR(0.0f, 30.0f, -90.0f));
    cameras[game_cameras.ids[camera]].lock_target(vehicles[temp_camera_object].d3d, D3DVECTOR(0.0f, 0.0f, 0.0f));
}

// FUNCTION: SPEL 0x414140
void init_topview_camera(int camera)
{
    if (camera < 0 || camera > 10)
        fatal_error("(init_topview_camera) illegal camera index(%d) max. (%d)\n", camera, 10);
    game_cameras.ids[camera] = new_camera();
    D3DVECTOR above = d3d_objects[vehicles[player_object].d3d].pos;
    above.y += 15.0f;
    cameras[game_cameras.ids[camera]].set_position(above);
    cameras[game_cameras.ids[camera]].lock_position(vehicles[player_object].d3d, D3DVECTOR(100.0f, 15.0f, 0.0f));
    cameras[game_cameras.ids[camera]].lock_target(vehicles[player_object].d3d, D3DVECTOR(0.0f, 15.0f, 0.0f));
}

// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera)
{
    if (camera < 0 || camera > 10)
        fatal_error("(change_active_camera) illegal camera index(%d) max. (%d)\n", camera, 10);
    switch (camera) {
    case 0:
        game_cameras.active = 0;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[0] = vehicles[followed_object].chunk;
        break;
    case 1:
        game_cameras.active = 1;
        game_cameras.chunks[1] = vehicles[followed_object].chunk;
        break;
    case 7:
        game_cameras.active = 7;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[7] = vehicles[followed_object].chunk;
        break;
    case 3:
        game_cameras.active = 3;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[3] = vehicles[followed_object].chunk;
        break;
    case 4:
        game_cameras.active = 4;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[4] = vehicles[followed_object].chunk;
        break;
    case 5:
        game_cameras.active = 5;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[5] = vehicles[followed_object].chunk;
        cameras[game_cameras.ids[5]].set_f7c(0);
        break;
    case 8:
        game_cameras.active = 8;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[8] = vehicles[followed_object].chunk;
        break;
    case 6:
        game_cameras.active = 6;
        game_cameras.view_chunk = vehicles[followed_object].chunk;
        game_cameras.chunks[6] = vehicles[followed_object].chunk;
        break;
    default:
        game_cameras.active = 0;
        break;
    }
}

// FUNCTION: SPEL 0x4147f0
void init_player_camera()
{
    int camera = new_camera();
    game_cameras.ids[0] = camera;
    followed_object = player_object;
    D3DVECTOR above = d3d_objects[vehicles[followed_object].d3d].pos;
    above.y += 15.0f;
    cameras[game_cameras.ids[0]].set_position(above);
    D3DVECTOR offset(0.0f, 20.0f, -150.0f);
    D3DVECTOR target(0.0f, 10.0f, 0.0f);
    cameras[game_cameras.ids[0]].lock_position(vehicles[followed_object].d3d, offset);
    cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
    cameras[game_cameras.ids[0]].update();
    cameras[game_cameras.ids[0]].enable_dampening(0.7f * 0.35f);
    cameras[game_cameras.ids[0]].set_f7c(0);
    current_view = 1;
    set_view(1);
}

// FUNCTION: SPEL 0x4149b0
void follow_object(int object)
{
    followed_object = object;
    cameras[game_cameras.ids[0]].unlock_position();
    cameras[game_cameras.ids[0]].unlock_target();
    D3DVECTOR above = d3d_objects[vehicles[followed_object].d3d].pos;
    above.y += 15.0f;
    cameras[game_cameras.ids[0]].set_position(above);
    D3DVECTOR offset(0.0f, 20.0f, -150.0f);
    D3DVECTOR target(0.0f, 10.0f, 0.0f);
    cameras[game_cameras.ids[0]].lock_position(vehicles[followed_object].d3d, offset);
    cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
    game_cameras.view_chunk = vehicles[followed_object].chunk;
    game_cameras.chunks[0] = vehicles[followed_object].chunk;
    set_view(current_view);
}

// One of the views of the first camera around the car it follows: 0 far, 1 behind, 3 inside, 5 backwards,
// 6 to 9 from its corners. The name is ours.
// FUNCTION: SPEL 0x414b70
void set_view(int view)
{
    D3DVECTOR place(0.0f, 0.0f, 0.0f);
    D3DVECTOR target(0.0f, 10.0f, 0.0f);
    current_view = view;
    switch (view) {
    case 0:
        place.y = 25.0f;
        place.z = -100.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        cameras[game_cameras.ids[0]].enable_dampening(0.7f * 0.35f);
        break;
    case 1:
        place.y = 25.0f;
        place.z = -60.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        cameras[game_cameras.ids[0]].enable_dampening(0.7f * 0.35f);
        break;
    case 2:
        place.y = 38.0f;
        place.z = -55.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        cameras[game_cameras.ids[0]].enable_dampening(0.7f * 0.35f);
        break;
    case 10:
        place.y = 45.0f;
        place.z = -55.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        cameras[game_cameras.ids[0]].enable_dampening(0.7f * 0.35f);
        break;
    case 3:
        place.y = 15.5f;
        place.z = -1.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(1);
        cameras[game_cameras.ids[0]].unlock_target();
        vehicles[followed_object].visible = 0;
        cameras[game_cameras.ids[0]].disable_dampening();
        break;
    case 4:
        place.x = 25.0f;
        place.y = 15.0f;
        place.z = -50.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].unlock_target();
        vehicles[followed_object].visible = 1;
        cameras[game_cameras.ids[0]].disable_dampening();
        break;
    case 5:
        place.y = 23.0f;
        place.z = 40.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        break;
    case 6:
        place.x = -30.0f;
        place.y = 15.0f;
        place.z = 60.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        break;
    case 7:
        place.x = 25.0f;
        place.y = 15.0f;
        place.z = -50.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        break;
    case 8:
        place.x = -20.0f;
        place.y = 9.0f;
        place.z = -30.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        break;
    case 9:
        place.x = -25.0f;
        place.y = 55.0f;
        place.z = -30.0f;
        cameras[game_cameras.ids[0]].set_position_offset(place);
        change_active_camera(0);
        cameras[game_cameras.ids[0]].set_f7c(0);
        cameras[game_cameras.ids[0]].lock_target(vehicles[followed_object].d3d, target);
        vehicles[followed_object].visible = 1;
        break;
    }
}

// FUNCTION: SPEL 0x414b60
int get_view()
{
    return current_view;
}

// Puts the path's camera where the active one is and holds it to the player's car.
// FUNCTION: SPEL 0x415b20
void follow_with_path_camera()
{
    c_camera &from = cameras[game_cameras.active];
    int camera = game_cameras.ids[6];
    D3DVECTOR position, target;
    if (from.position_locked)
        position = from.get_position_offset();
    else
        position = D3DVECTOR(0.0f, 0.0f, 0.0f);
    if (cameras[game_cameras.active].target_locked)
        target = cameras[game_cameras.active].get_target_offset();
    else
        target = D3DVECTOR(0.0f, 0.0f, 0.0f);
    int d3d = vehicles[player_object].d3d;
    cameras[camera].lock_position(d3d, position);
    cameras[camera].lock_target(d3d, target);
    cameras[camera].update();
    change_active_camera(6);
}

// GLOBAL: SPEL 0x4e5d30
extern int chunk_count;
inline float dot(const D3DVECTOR &a, const D3DVECTOR &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The first chunk that is drawn: by the way the camera looks along the road.
// FUNCTION: SPEL 0x4252b0
int first_visible_chunk(int behind)
{
    int first;
    D3DVECTOR road = chunks[game_cameras.view_chunk].forward;
    c_camera &c = cameras[game_cameras.ids[game_cameras.active]];
    road = Normalize(road);
    D3DVECTOR view = c.target - c.position;
    view = Normalize(view);
    float a = dot(view, road);
    if (a > 0.0f) {
        if (a > 0.5736f)
            first = game_cameras.view_chunk - behind;
        else
            first = game_cameras.view_chunk - chunks_visible / 2;
    } else {
        if (a < -0.5736f)
            first = game_cameras.view_chunk + behind - chunks_visible;
        else
            first = game_cameras.view_chunk - chunks_visible / 2;
    }
    if (first < 0)
        first += chunk_count - 1;
    return first;
}

// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

#include <math.h>

class RoadEngine {
public:
    // FUNCTION: SPEL 0x445a10
    int find_chunk(int hint, D3DVECTOR pos);
};
// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;
// GLOBAL: SPEL 0x4eab84
extern int clip_meshes;
// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
// The view from before the look behind.
// GLOBAL: SPEL 0x4863cc
extern int last_view;
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x45d910
Matrix view_matrix(const D3DVECTOR &from, const D3DVECTOR &at, const D3DVECTOR &up, float roll);
// FUNCTION: SPEL 0x45dc50
Matrix clipped_view_matrix(const D3DVECTOR &from, const D3DVECTOR &at, const D3DVECTOR &up);
// FUNCTION: SPEL 0x41eac0
void turn_sky(float direction);

inline c_camera &active_camera()
{
    return cameras[game_cameras.ids[game_cameras.active]];
}
inline void set_view_transform(const Matrix &m)
{
    Matrix &view = *(Matrix *)&d3_device.pad00[0x1dc];
    view = m;
    long result = d3_device.device->SetTransform(2, &view);
    if (result)
        fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 54, d3d_error(result));
}

inline int to_angle(float radians)
{
    return (int)(radians * angle_units / two_pi);
}

// The keys for the cameras, then the view of the one that is active. The name is the game's own.
// FUNCTION: SPEL 0x4144b0
void handle_game_cameras()
{
    if (is_key_down('1') && !game_mode)
        set_view(1);
    if (is_key_down('2') && !game_mode)
        set_view(3);
    if (!game_mode) {
        if (is_key_down('3')) {
            if (get_view() != 5) {
                last_view = get_view();
                set_view(5);
            }
        } else if (get_view() == 5)
            set_view(last_view);
    }
    if (is_key_down('4') && !game_mode)
        set_view(0);
    if (follow_allowed) {
        if (is_key_down('5') && !game_mode)
            set_view(4);
        if (is_key_down('7') && !game_mode)
            set_view(6);
        if (is_key_down('8') && !game_mode)
            set_view(7);
        if (is_key_down('9') && !game_mode)
            set_view(8);
        if (is_key_down('0') && !game_mode)
            set_view(9);
    }
    int chunk = road_engine.find_chunk(game_cameras.chunks[game_cameras.active], active_camera().position);
    game_cameras.view_chunk = chunk;
    game_cameras.chunks[game_cameras.active] = chunk;
    active_camera().update();
    c_camera &c = active_camera();
    Matrix m;
    if (clip_meshes)
        m = clipped_view_matrix(c.position, c.target, *(D3DVECTOR *)c.pad60);
    else
        m = view_matrix(c.position, c.target, *(D3DVECTOR *)c.pad60, 0.0f);
    set_view_transform(m);
    c_camera &now = active_camera();
    D3DVECTOR d = now.target - now.position;
    float n = (float)sqrt((d.x * d.x) + (d.z * d.z));
    d.x /= n;
    d.z /= n;
    turn_sky(cosine(to_angle(atan2(d.z, d.x) - (pi * 0.5f))));
}
