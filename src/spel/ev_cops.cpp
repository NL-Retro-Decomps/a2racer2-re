// ev_cops.cpp: the sequence shown when the police catch the player. The functions' names are ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <stdlib.h>
#include "spel.h"

#pragma auto_inline(off)

// The camera of cam_main.cpp and cameras.cpp, as far as it is used here.
class c_camera {
public:
    // FUNCTION: SPEL 0x4474f0
    void set_position(D3DVECTOR p);
    // FUNCTION: SPEL 0x4476f0
    void lock_position(int object, D3DVECTOR offset);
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
struct ChunkList {
    int *data;
    int count;
};
// GLOBAL: SPEL 0x4e5d2c
extern ChunkList chunk_list;
// GLOBAL: SPEL 0x4a70e8
extern int times_caught;
// GLOBAL: SPEL 0x486640
extern int current_view;
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// GLOBAL: SPEL 0x4a70dc
extern int saved_view;
// GLOBAL: SPEL 0x4a70e0
extern int saved_camera;
// GLOBAL: SPEL 0x4a70d8
extern int cop_sequence_mode;
// GLOBAL: SPEL 0x4a70e4
extern int cop_sequence_start;
// GLOBAL: SPEL 0x4867a4
extern int race_end;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// GLOBAL: SPEL 0x486648
extern int caught_once_voices[6];
// GLOBAL: SPEL 0x486660
extern int caught_twice_voices[5];
// GLOBAL: SPEL 0x486678
extern int caught_thrice_voices[5];
// FUNCTION: SPEL 0x420740
int get_config_489631();
// FUNCTION: SPEL 0x467950
int set_sample_volume(int sample, int volume);

// FUNCTION: SPEL 0x4151f0
void show_caught()
{
    int camera = camera_ids[6];
    cameras.data[camera].lock_target(vehicles.data[player_object].d3d, D3DVECTOR(0.0f, 20.0f, 0.0f));
    D3DVECTOR p = *(D3DVECTOR *)chunks.data[chunk_list.data[vehicles.data[player_object].chunk + 1]].pos;
    p.y += 20.0f;
    if (cameras.data[camera].position_locked)
        cameras.data[camera].unlock_position();
    cameras.data[camera].set_position(p);
    cameras.data[camera].update();
    change_active_camera(6);
}

// FUNCTION: SPEL 0x415300
void cops_begin()
{
    times_caught++;
    saved_view = current_view;
    saved_camera = active_camera;
    if (current_view == 3)
        vehicles.data[player_object].visible = 1;
    show_caught();
    switch (times_caught) {
    case 1:
        radio_message = 49;
        break;
    case 2:
        radio_message = 50;
        break;
    }
    cop_sequence_mode = 0;
    int volume = get_config_489631();
    if (volume) {
        int sample;
        switch (times_caught) {
        case 1:
            sample = sndfx_play(caught_once_voices[rand() % 6]);
            break;
        case 2:
            sample = sndfx_play(caught_twice_voices[rand() % 5]);
            break;
        case 3:
            sample = sndfx_play(caught_thrice_voices[rand() % 5]);
            break;
        default:
            fatal_error("%s (%d) Illegal value for g_times_caught: %d", "C:\\work\\A2racII\\Game\\ev_cops.cpp", 241, times_caught);
        }
        set_sample_volume(sample, -100 - volume);
    }
    cop_sequence_start = GetTickCount();
}

// FUNCTION: SPEL 0x415420
int cops_tick()
{
    if (game_mode != 8)
        return 1;
    if (times_caught >= 3) {
        race_end = 2;
        set_game_mode(6);
        return 1;
    }
    switch (cop_sequence_mode) {
    case 0:
        return GetTickCount() - cop_sequence_start >= 4000;
    default:
        fatal_error("%s (%d) Illegal mode for cop sequence! Mode was:%d", "C:\\work\\A2racII\\Game\\ev_cops.cpp", 379, cop_sequence_mode);
    }
    return 0;
}

// FUNCTION: SPEL 0x415490
void cops_end()
{
    if (game_mode == 8) {
        change_active_camera(saved_camera);
        set_view(saved_view);
        set_game_mode(0);
    }
}
