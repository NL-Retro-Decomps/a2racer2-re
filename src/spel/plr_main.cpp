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
// The import of timeGetTime.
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
