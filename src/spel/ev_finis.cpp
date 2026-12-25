// ev_finis.cpp: the sequence shown at the finish, and the voices of the passenger. The file's name is
// not known; this one and the functions' names are ours.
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
// GLOBAL: SPEL 0x48676c
extern int finish_start;
// GLOBAL: SPEL 0x4a70ec
extern int finish_animated;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4dc964
extern int cops_hit;
// GLOBAL: SPEL 0x4d9e54
extern int f_4d9e54;
// GLOBAL: SPEL 0x4866dc
extern int hit_voice;
// GLOBAL: SPEL 0x4866e0
extern int cop_voice;
// GLOBAL: SPEL 0x486690
extern int hit_voices[13];
// GLOBAL: SPEL 0x4866c8
extern int cop_voices[5];
// FUNCTION: SPEL 0x41abc0
void anim_tick(int texture);
// FUNCTION: SPEL 0x419ad0
void draw_background();
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x428180
void add_score(int n);
// FUNCTION: SPEL 0x4280c0
int get_prize();
// FUNCTION: SPEL 0x420740
int get_config_489631();
// FUNCTION: SPEL 0x467950
int set_sample_volume(int sample, int volume);
// FUNCTION: SPEL 0x467050
int is_sample_playing(int sample);
// GLOBAL: SPEL 0x4a70d0
extern int finish_seen;
// GLOBAL: SPEL 0x4a70d4
extern int finish_passed;

// FUNCTION: SPEL 0x4150b0
void sequence_9_begin()
{
    finish_seen = 1;
    finish_passed = 0;
}

// FUNCTION: SPEL 0x4150d0
int sequence_9_done()
{
    return finish_passed;
}

// FUNCTION: SPEL 0x4150e0
void sequence_9_end()
{
    finish_seen = 0;
}

// FUNCTION: SPEL 0x4150f0
void play_hit_voice(int object)
{
    int volume = get_config_489631();
    if (volume && (object == player_object || rand() % 3 == 0) && (hit_voice == -1 || !is_sample_playing(hit_voice))) {
        hit_voice = sndfx_play(hit_voices[rand() % 13]);
        set_sample_volume(hit_voice, -500 - volume);
    }
}

// FUNCTION: SPEL 0x415170
void play_cop_voice(int object)
{
    int volume = get_config_489631();
    if (volume && (object == player_object || rand() % 3 == 0) && (cop_voice == -1 || !is_sample_playing(cop_voice))) {
        cop_voice = sndfx_play(cop_voices[rand() % 5]);
        set_sample_volume(cop_voice, -500 - volume);
    }
}

// FUNCTION: SPEL 0x4154d0
void finish_begin()
{
    int camera = camera_ids[5];
    cameras.data[camera].lock_target(vehicles.data[player_object].d3d, D3DVECTOR(0.0f, 20.0f, 0.0f));
    D3DVECTOR p = *(D3DVECTOR *)chunks.data[chunk_list.data[vehicles.data[player_object].chunk + 3]].pos;
    p.y += 40.0f;
    cameras.data[camera].set_position(p);
    cameras.data[camera].update();
    change_active_camera(5);
    sndfx_play(21);
}

// FUNCTION: SPEL 0x4155d0
int finish_tick()
{
    if (finish_start == -1)
        finish_start = GetTickCount();
    if (GetTickCount() - finish_start < 1500)
        return 0;
    if (f_4d9aac && !finish_animated) {
        anim_tick(1);
        finish_animated = 1;
    }
    draw_background();
    if (is_key_down(27) || is_key_down(13) || is_key_down(32)) {
        while (is_key_down(27) || is_key_down(13) || is_key_down(32))
            ;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x415690
void finish_end()
{
    add_score(get_prize());
    add_score(cops_hit * 2000);
    f_4d9e54 = 1;
    set_game_mode(4);
}
