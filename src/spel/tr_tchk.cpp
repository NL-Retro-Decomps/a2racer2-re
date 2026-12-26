// tr_tchk.cpp: the time checks along the road. The file is named by its __FILE__; the names are ours.
#include "spel.h"

#define TR_TCHK "C:\\work\\A2racII\\Game\\tr_tchk.cpp"

// The lap record, 0xfffffff when there is none.
// GLOBAL: SPEL 0x4d9ac8
extern int best_lap;
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// The time checks of this lap and those of the record.
// GLOBAL: SPEL 0x4dc9c8
extern int time_checks[10];
// GLOBAL: SPEL 0x4dc9f0
extern int best_checks[10];
// The chunks of the checks that were passed.
// GLOBAL: SPEL 0x4dca18
extern int passed_checks[32];
// GLOBAL: SPEL 0x4dca98
extern int lap_time_difference;
// GLOBAL: SPEL 0x4dca9c
extern int nr_time_checks;
// GLOBAL: SPEL 0x4dcaa0
extern int lap_time_new;
// The time a check gives on the stages from town to town.
// GLOBAL: SPEL 0x4dcaa4
extern int check_bonus;
// GLOBAL: SPEL 0x4dcaa8
extern int nr_passed_checks;
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
// FUNCTION: SPEL 0x421680
void restart_timer(int timer, int ms);
// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);

// A check counts once: not again on its chunk or one beside it.
// FUNCTION: SPEL 0x42a530
void time_check()
{
    for (int i = 0; i < nr_passed_checks; i++)
        if (player_chunk >= passed_checks[i] - 1 && player_chunk <= passed_checks[i] + 1)
            return;
    passed_checks[nr_passed_checks] = player_chunk;
    nr_passed_checks++;
    if (!tracks[etappe].city) {
        int left = read_timer(11);
        restart_timer(11, left + check_bonus);
        sndfx_play(83);
    } else {
        int time = read_timer(0);
        if (best_lap == 0xfffffff)
            lap_time_difference = 0;
        else {
            if (nr_time_checks < 0 || nr_time_checks >= 10)
                fatal_error("%s (%d) Index current time check incorrect!\nIndex: %d", TR_TCHK, 67, nr_time_checks);
            lap_time_difference = time - best_checks[nr_time_checks];
        }
        time_checks[nr_time_checks] = time;
        nr_time_checks++;
    }
    radio_message = 44;
    lap_time_new = 1;
}
