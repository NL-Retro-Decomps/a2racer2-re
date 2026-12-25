// plr_main.cpp: the player's money, damage and turbo tank. The file is named by its __FILE__;
// the names are ours.
#include "spel.h"

// The turbo tank, 0..100.
// GLOBAL: SPEL 0x4d9e3c
extern int turbo_tank;
// The turbo is on the car.
// GLOBAL: SPEL 0x4d9ec8
extern int has_turbo;
// GLOBAL: SPEL 0x4d9eb4
extern int turbo_time;
// The import of GetTickCount.
typedef int (__stdcall *time_function)();
// GLOBAL: SPEL 0x4fd408
extern time_function get_milliseconds;
// GLOBAL: SPEL 0x4d9e38
extern int player_score;
// The damage, 0..100.
// GLOBAL: SPEL 0x4d9e30
extern int player_damage;
// Ctrl + Space + I: no damage.
// GLOBAL: SPEL 0x4d9eb8
extern int invulnerable;
// GLOBAL: SPEL 0x4d9e5c
extern int race_time;

// FUNCTION: SPEL 0x421260
void start_timer(int timer);
// FUNCTION: SPEL 0x421300
void pause_timer(int timer);
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);

// FUNCTION: SPEL 0x428050
int get_turbo_tank()
{
    return turbo_tank;
}

// FUNCTION: SPEL 0x428060
void set_turbo_tank(int n)
{
    turbo_tank = n;
    if (turbo_tank < 0)
        turbo_tank = 0;
    else if (turbo_tank > 100)
        turbo_tank = 100;
}

// FUNCTION: SPEL 0x428090
void turbo_tick()
{
    if (has_turbo) {
        int now = get_milliseconds();
        if (now - turbo_time >= 10000)
            turbo_time = now;
    }
}

// FUNCTION: SPEL 0x428140
int get_score()
{
    return player_score;
}

// FUNCTION: SPEL 0x428150
void set_score(int n)
{
    player_score = n;
    if (player_score < 0)
        player_score = 0;
    else if (player_score > 999999)
        player_score = 999999;
}

// FUNCTION: SPEL 0x428180
void add_score(int n)
{
    player_score += n;
    if (player_score < 0)
        player_score = 0;
    else if (player_score > 999999)
        player_score = 999999;
}

// FUNCTION: SPEL 0x4281b0
int get_damage()
{
    return player_damage;
}

// FUNCTION: SPEL 0x4281c0
void set_damage(int n)
{
    player_damage = n;
    if (player_damage < 0)
        player_damage = 0;
    else if (player_damage > 100)
        player_damage = 100;
}

// FUNCTION: SPEL 0x428390
void add_damage(int n)
{
    if (game_mode == 0 && invulnerable == 0) {
        player_damage += n;
        if (player_damage < 0)
            player_damage = 0;
        else if (player_damage > 100)
            player_damage = 100;
    }
}

// FUNCTION: SPEL 0x4283d0
void start_race_timer()
{
    start_timer(3);
}

// FUNCTION: SPEL 0x4283e0
void stop_race_timer()
{
    race_time = read_timer(3);
    pause_timer(3);
}

struct Contact {
    int hit;                 // +0x00
    int type;                // +0x04
    int a;                   // +0x08
    int b;                   // +0x0c
    D3DVECTOR at;            // +0x10 seen from the car
};
// GLOBAL: SPEL 0x4e6760
extern Contact contact_record;
// Where the player's car is. The name is ours.
// GLOBAL: SPEL 0x4d9e48
extern D3DVECTOR player_place;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }
// FUNCTION: SPEL 0x41f150
void add_sparks(D3DVECTOR pos, D3DVECTOR direction);

inline D3DVECTOR turn(const D3DVECTOR &v, int angle)
{
    return D3DVECTOR(cosine(angle) * v.x - sine(angle) * v.z, 0.0f, sine(angle) * v.x + cosine(angle) * v.z);
}

// FUNCTION: SPEL 0x4281f0
void spark_at_hit()
{
    if (!contact_record.hit)
        fatal_error("%s(%d) :collision not active error\n", "C:\\work\\A2racII\\Game\\plr_main.cpp", 388);
    D3DVECTOR pos = player_place;
    D3DVECTOR at = contact_record.at;
    at = turn(at, (int)d3d_objects[vehicles[player_object].d3d].yaw);
    D3DVECTOR direction = Normalize(at);
    pos.x += at.x;
    pos.y += 3.0f;
    pos.z += at.z;
    add_sparks(pos, direction);
}
