// tr_finis.cpp: the finish line. The file is named by its __FILE__; the names are ours.
#include "spel.h"
#include <string.h>

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4d9e54
extern int f_4d9e54;

#define TR_FINIS "C:\\work\\A2racII\\Game\\Tr_finis.cpp"

// GLOBAL: SPEL 0x4dc970
extern int lap_times[10];
// GLOBAL: SPEL 0x4d9ad4
extern int laps_done;
// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// GLOBAL: SPEL 0x4d9ad0
extern int lap_time;
// The lap record.
// GLOBAL: SPEL 0x4d9ac8
extern int best_lap;
// GLOBAL: SPEL 0x4d9acc
extern int best_race;
// GLOBAL: SPEL 0x4d9e5c
extern int race_time;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// The time checks of this lap and those of the record.
// GLOBAL: SPEL 0x4dc9c8
extern int time_checks[10];
// GLOBAL: SPEL 0x4dc9f0
extern int best_checks[10];
// GLOBAL: SPEL 0x4dca9c
extern int nr_time_checks;
// GLOBAL: SPEL 0x48c88c
extern int last_time_checks;
// GLOBAL: SPEL 0x4dc998
extern int finish_valid;
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
// FUNCTION: SPEL 0x421260
void start_timer(int timer);
// FUNCTION: SPEL 0x4283e0
void stop_race_timer();

// FUNCTION: SPEL 0x429860
void lap_finished()
{
    int time = read_timer(0);
    lap_time = time;
    if (laps_done < 0 || laps_done >= 10)
        fatal_error("%s (%d) Illegal index for nr of laps! \nIndex was: %d", TR_FINIS, 45, laps_done);
    lap_times[laps_done] = time;
    laps_done++;
    if (laps_done > nr_laps)
        laps_done = nr_laps;
    if (laps_done < 0)
        laps_done = 0;
    if (time < best_lap) {
        radio_message = 31;
        best_lap = time;
        if (nr_time_checks < 0 || nr_time_checks >= 10)
            fatal_error("%s (%d) Incorrect nr of time checks! Time checks: %d", TR_FINIS, 75, nr_time_checks);
        for (int i = 0; i < nr_time_checks; i++)
            best_checks[i] = time_checks[i];
    } else
        radio_message = 45;
    last_time_checks = nr_time_checks;
    nr_time_checks = 0;
    start_timer(0);
}

// FUNCTION: SPEL 0x429950
void car_at_finish(int object)
{
    if (game_mode == 0 || game_mode == 7 || game_mode == 8) {
        if (finish_valid) {
            if (vehicles.data[object].chunk > vehicles.data[object].prev_chunk) {
                lap_finished();
                if (laps_done >= nr_laps) {
                    trace("car is finished\n");
                    stop_race_timer();
                    if (race_time < best_race)
                        best_race = race_time;
                    set_game_mode(3);
                    vehicles.data[player_object].visible = 1;
                    f_4d9e54 = 1;
                }
            } else {
                trace("car is trying to finish illegal\n");
                finish_valid = 0;
            }
        }
    }
}
