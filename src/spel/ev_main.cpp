// ev_main.cpp: the list of sequences. The file is named by its __FILE__; the names are ours.
#include "spel.h"

typedef void (*sequence_step)();
// A running sequence: what begins it, what is called every frame and what ends it.
struct GameAction {
    sequence_step begin;     // +0x00
    sequence_step tick;      // +0x04
    sequence_step end;       // +0x08
    int f0c;                 // +0x0c 1 while the place is free
};
// GLOBAL: SPEL 0x4a75c8
extern GameAction game_actions[13];
// GLOBAL: SPEL 0x4a7698
extern int game_actions_ready;

inline int check_action(int index, int line)
{
    if (index < 0 || index >= 13)
        fatal_error("%s (%d) Illegal game action index:%d!", "C:\\work\\A2racII\\Game\\ev_main.cpp", line, index);
    return index;
}

// FUNCTION: SPEL 0x4164c0
void init_game_actions()
{
    for (int i = 0; i < 13; i++) {
        game_actions[check_action(i, 39)].f0c = 1;
        game_actions[check_action(i, 40)].tick = 0;
        game_actions[check_action(i, 41)].begin = 0;
        game_actions[check_action(i, 42)].end = 0;
    }
    game_actions_ready = 1;
}

inline void begin_action(int index)
{
    if (game_actions[check_action(index, 79)].begin)
        game_actions[check_action(index, 81)].begin();
}

// FUNCTION: SPEL 0x416760
void add_sequence(int index, sequence_step begin, sequence_step tick, sequence_step end)
{
    if (!game_actions_ready)
        fatal_error("%s (%d) Game Actions not initted!", "C:\\work\\A2racII\\Game\\ev_main.cpp", 199);
    if (game_actions[check_action(index, 203)].f0c) {
        game_actions[check_action(index, 209)].tick = tick;
        game_actions[check_action(index, 210)].begin = begin;
        game_actions[check_action(index, 211)].end = end;
        begin_action(index);
        game_actions[check_action(index, 217)].f0c = 0;
    }
}
