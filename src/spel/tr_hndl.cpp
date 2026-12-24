// tr_hndl.cpp: the trigger handlers for speed limits and the start of the race. The file's name
// is not known; this one and the functions' names are ours.
#include "spel.h"

typedef void (*trigger_handler)();
typedef void (*sequence_step)();
// GLOBAL: SPEL 0x48c488
extern trigger_handler trigger_table[49];
// GLOBAL: SPEL 0x48c480
extern int posted_limit;
// GLOBAL: SPEL 0x4a70d0
extern int finish_seen;
// GLOBAL: SPEL 0x4a70d4
extern int finish_passed;
// GLOBAL: SPEL 0x48c888
extern int before_start;

// FUNCTION: SPEL 0x441fc0
void rceng_set_trigger_handler(int index, trigger_handler handler);
// FUNCTION: SPEL 0x429ab0
void start_sequence_5();
// FUNCTION: SPEL 0x42b190
void show_limit_sign(int sign);
// FUNCTION: SPEL 0x416760
void add_sequence(int steps, sequence_step begin, sequence_step tick, sequence_step end);
// FUNCTION: SPEL 0x4150b0
void sequence_9_begin();
// FUNCTION: SPEL 0x4150d0
void sequence_9_tick();
// FUNCTION: SPEL 0x4150e0
void sequence_9_end();
// FUNCTION: SPEL 0x421260
void start_timer(int timer);
// FUNCTION: SPEL 0x4283d0
void start_race_timer();
// FUNCTION: SPEL 0x411630
void fn_411630();

// FUNCTION: SPEL 0x42a2b0
void init_trigger_handlers()
{
    for (int i = 0; i < 49; i++)
        rceng_set_trigger_handler(i, trigger_table[i]);
    start_sequence_5();
}

// FUNCTION: SPEL 0x42a340
void trigger_limit_50()
{
    posted_limit = 50;
    if (tracks[etappe].city == 0)
        show_limit_sign(0);
}

// FUNCTION: SPEL 0x42a370
void trigger_limit_70()
{
    posted_limit = 70;
    if (tracks[etappe].city == 0)
        show_limit_sign(1);
}

// FUNCTION: SPEL 0x42a3a0
void trigger_limit_100()
{
    posted_limit = 100;
    if (tracks[etappe].city == 0)
        show_limit_sign(2);
}

// FUNCTION: SPEL 0x42a3d0
void trigger_limit_120()
{
    posted_limit = 120;
    show_limit_sign(3);
}

// FUNCTION: SPEL 0x42a3f0
void trigger_7()
{
    if (finish_seen) {
        finish_passed = 1;
        return;
    }
    add_sequence(9, sequence_9_begin, sequence_9_tick, sequence_9_end);
}

// FUNCTION: SPEL 0x42a420
void trigger_start_line()
{
    if (before_start) {
        start_timer(0);
        start_timer(11);
        start_race_timer();
        fn_411630();
        before_start = 0;
    }
}
