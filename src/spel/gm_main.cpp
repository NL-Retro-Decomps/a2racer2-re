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
