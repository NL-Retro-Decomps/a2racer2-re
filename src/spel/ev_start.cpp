// ev_start.cpp: the countdown "3", "2", "1", "GO!" at the start. The functions' names are ours.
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
    // FUNCTION: SPEL 0x447720
    D3DVECTOR get_position_offset();
    // FUNCTION: SPEL 0x447770
    void set_position_offset(D3DVECTOR offset);
    // FUNCTION: SPEL 0x4477c0
    void unlock_position();
    // FUNCTION: SPEL 0x4477f0
    void lock_target(int object, D3DVECTOR offset);
    // FUNCTION: SPEL 0x447820
    D3DVECTOR get_target_offset();
    // FUNCTION: SPEL 0x447ab0
    void update();
    char pad00[0x70];
    int position_locked;     // +0x70
    char pad74[0xec];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<c_camera> cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x414b70
void set_view(int view);
// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);
#pragma pack(push, 1)
struct CountText {
    char text[10];           // +0x00
    int sample;              // +0x0a
    int style;               // +0x0e
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4869d8
extern CountText count_texts[4];
// GLOBAL: SPEL 0x4a76a0
extern D3DVECTOR count_pos;
// GLOBAL: SPEL 0x4a76ac
extern int count_index;
// GLOBAL: SPEL 0x4a76b0
extern int count_last;
// GLOBAL: SPEL 0x4a76b8
extern D3DVECTOR count_dir;
// GLOBAL: SPEL 0x4d9e0c
extern int f_4d9e0c;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// FUNCTION: SPEL 0x417140
void new_text3d(const char *text, D3DVECTOR pos, D3DVECTOR dir, int style);
typedef void (*sequence_begin)();
typedef int (*sequence_tick)();
// FUNCTION: SPEL 0x416760
void add_sequence_ticked(int steps, sequence_begin begin, sequence_tick tick, sequence_begin end);
struct Matrix4 {
    float m[4][4];
};
class c_3dobject {
public:
    // FUNCTION: SPEL 0x459360
    void update_lod();
};

inline c_camera &get_camera(int i) { return cameras[i]; }

// FUNCTION: SPEL 0x416b00
void countdown_begin()
{
    count_last = GetTickCount();
    count_index = 0;
    int object = vehicles[player_object].d3d;
    ((c_3dobject *)&d3d_objects[object])->update_lod();
    Matrix4 m = *(Matrix4 *)d3d_objects[object].matrix;
    float x = m.m[2][0] * 400.0f;
    float y = m.m[2][1] * 400.0f;
    float z = m.m[2][2] * 400.0f;
    count_dir.x = m.m[2][0];
    count_dir.z = m.m[2][2];
    count_dir.y = 0.0f;
    count_pos.x = x + m.m[3][0];
    count_pos.y = y + m.m[3][1] + 30.0f;
    count_pos.z = z + m.m[3][2];
}

// FUNCTION: SPEL 0x416bd0
int countdown_tick()
{
    if ((int)(GetTickCount() - count_last) >= 1000) {
        count_last = GetTickCount();
        if (count_index < 0 || count_index >= 4)
            fatal_error("%s (%d) Incorrect index:%d ", "C:\\work\\A2racII\\Game\\Ev_start.cpp", 116, count_index);
        new_text3d(count_texts[count_index].text, count_pos, count_dir, count_texts[count_index].style);
        sndfx_play(count_texts[count_index].sample);
        count_index++;
    }
    return count_index == 4;
}

// FUNCTION: SPEL 0x416cb0
void countdown_end()
{
    set_game_mode(0);
    set_view(1);
    if (f_4d9e0c)
        radio_message = 47;
}

// FUNCTION: SPEL 0x416fe0
void start_countdown()
{
    change_active_camera(0);
    add_sequence_ticked(1, countdown_begin, countdown_tick, countdown_end);
}

// GLOBAL: SPEL 0x4a76c8
extern int flight_start;
// GLOBAL: SPEL 0x4a7710
extern int flight_step;

// FUNCTION: SPEL 0x416ce0
void flight_begin()
{
    int camera = camera_ids[1];
    int object = vehicles[player_object].d3d;
    cameras[camera].lock_target(object, D3DVECTOR(0.0f, 20.0f, 0.0f));
    get_camera(camera).lock_target(object, cameras[camera_ids[0]].get_target_offset());
    cameras[camera].lock_position(object, D3DVECTOR(-120.0f, 100.0f, 200.0f));
    flight_step = 0;
    flight_start = GetTickCount();
    cameras[camera].update();
    change_active_camera(1);
}

// GLOBAL: SPEL 0x4a76d0
extern int flight_steps;
// GLOBAL: SPEL 0x4a76d4
extern int flight_count;
// GLOBAL: SPEL 0x4a76d8
extern D3DVECTOR flight_move;
// GLOBAL: SPEL 0x4a76fc
extern D3DVECTOR flight_pos;

// The camera waits a second and then flies to its place behind the car in two seconds; 1 when it is there.
// FUNCTION: SPEL 0x416e00
int flight_tick()
{
    int camera = camera_ids[1];
    switch (flight_step) {
    default:
        fatal_error("%s (%d) Illegal mode start camera!\nMode was:%d", "C:\\work\\A2racII\\Game\\ev_stcam.cpp", 150, flight_step);
        break;
    case 1:
        cameras[camera].set_position_offset(flight_pos);
        flight_pos.x += flight_move.x;
        flight_pos.y += flight_move.y;
        flight_pos.z += flight_move.z;
        flight_count++;
        if (flight_count >= flight_steps)
            return 1;
        break;
    case 0:
        if (GetTickCount() - flight_start >= 1000) {
            flight_steps = (int)(2.0f / game_timer.get_dt());
            flight_count = 0;
            cameras[camera_ids[0]].update();
            flight_move = (D3DVECTOR(0.0f, 20.0f, -60.0f) - cameras[camera_ids[1]].get_position_offset()) / (float)flight_steps;
            flight_pos = D3DVECTOR(-120.0f, 100.0f, 200.0f);
            flight_step = 1;
        }
        break;
    }
    return 0;
}
