// gm_main.cpp: the modes of the game. The names are ours.
#include "spel.h"

typedef void (*sequence_step)();
// FUNCTION: SPEL 0x416760
void add_sequence(int index, sequence_step begin, sequence_step tick, sequence_step end);
// 1 in the modes after the race.
// GLOBAL: SPEL 0x4d9aa0
extern int race_over;
// GLOBAL: SPEL 0x4d9e58
extern int f_4d9e58;
// FUNCTION: SPEL 0x416ce0
void flight_begin();
// FUNCTION: SPEL 0x416e00
void flight_tick();
// FUNCTION: SPEL 0x416fe0
void start_countdown();
// FUNCTION: SPEL 0x4154d0
void finish_begin();
// FUNCTION: SPEL 0x4155d0
void finish_tick();
// FUNCTION: SPEL 0x415690
void finish_end();
// FUNCTION: SPEL 0x416060
void game_over_begin();
// FUNCTION: SPEL 0x4162e0
void game_over_tick();
// FUNCTION: SPEL 0x416440
void game_over_end();
// FUNCTION: SPEL 0x415300
void cops_begin();
// FUNCTION: SPEL 0x415420
void cops_tick();
// FUNCTION: SPEL 0x415490
void cops_end();

#pragma auto_inline(off)
// FUNCTION: SPEL 0x424d20
void set_game_mode(int mode)
{
    game_mode = mode;
    switch (mode) {
    case 1:
        race_over = 0;
        add_sequence(2, flight_begin, flight_tick, start_countdown);
        break;
    case 2:
        race_over = 0;
        break;
    case 0:
        race_over = 0;
        race_running = 1;
        f_4d9e58 = 1;
        break;
    case 3:
        race_over = 1;
        add_sequence(4, finish_begin, finish_tick, finish_end);
        break;
    case 4:
        race_running = 0;
        f_4d9e58 = 0;
        flag_4d9a78 = 0;
        break;
    case 6:
        race_over = 1;
        add_sequence(12, game_over_begin, game_over_tick, game_over_end);
        break;
    case 8:
        race_over = 1;
        add_sequence(11, cops_begin, cops_tick, cops_end);
        break;
    }
}

// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x46faa0
int get_volume(int device);
// FUNCTION: SPEL 0x46fa00
int set_volume(int device, int volume);
// FUNCTION: SPEL 0x421300
void pause_timer(int timer);
// FUNCTION: SPEL 0x4213a0
void resume_timer(int timer);
// FUNCTION: SPEL 0x421680
void restart_timer(int timer, int milliseconds);
// 1 the game is paused, 2 it asks whether to stop.
// GLOBAL: SPEL 0x4d9ab4
extern int pause_mode;

// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);

inline void wait_key_up(int key)
{
    while (is_key_down(key))
        ;
}

// FUNCTION: SPEL 0x4248d0
void pause_game()
{
    int i;
    int timers[6] = { 8, 9, 10, 0, 3, 11 };
    int volume = get_volume(4);
    set_volume(4, 0);
    for (i = 0; i < 6; i++)
        pause_timer(timers[i]);
    switch (pause_mode) {
    case 1: {
        int pressed = 0;
        wait_key_up('P');
        while (!pressed) {
            for (int key = 0; key < 256; key++)
                if (is_key_down(key)) {
                    pressed = 1;
                    wait_key_up(key);
                }
        }
        break;
    }
    case 2: {
        int stop = 0;
        wait_key_up(27);
        while (!stop) {
            if (is_key_down('J') || is_key_down('Y')) {
                stop = 1;
                set_game_mode(4);
            }
            if (is_key_down(27) || is_key_down('N')) {
                wait_key_up(27);
                break;
            }
        }
        break;
    }
    }
    for (i = 0; i < 6; i++)
        resume_timer(timers[i]);
    set_volume(4, volume);
    game_timer.reset();
}

// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
// GLOBAL: SPEL 0x4d9b2c
extern int followed;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// GLOBAL: SPEL 0x4d9eb8
extern int invulnerable;
// GLOBAL: SPEL 0x4d9b00
extern int overlay_detail;
// FUNCTION: SPEL 0x4149b0
void follow_object(int object);

// The keys of the race.
// FUNCTION: SPEL 0x424ee0
void handle_keys()
{
    if (is_key_down('T'))
        sndfx_play(41);
    if (follow_allowed && is_key_down('M')) {
        wait_key_up('M');
        if (++followed > 3)
            followed = 0;
        if (followed == 3)
            follow_object(player_object);
        else
            follow_object(ai_records[followed].object);
    }
    if (is_key_down(17) && is_key_down(' ') && is_key_down('T') && !tracks[etappe].city) {
        radio_message = 44;
        restart_timer(11, 180000);
    }
    if (is_key_down(17) && is_key_down(' ') && is_key_down('I')) {
        radio_message = 46;
        invulnerable = 1;
    }
    if (is_key_down('D')) {
        if (++overlay_detail > 3)
            overlay_detail = 0;
        wait_key_up('D');
    }
    if (is_key_down(27) && game_mode != 6 && game_mode != 3)
        pause_mode = 2;
    if (is_key_down('P') && game_mode != 6 && game_mode != 3)
        pause_mode = 1;
}
