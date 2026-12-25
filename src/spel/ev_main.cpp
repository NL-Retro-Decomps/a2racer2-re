// ev_main.cpp: the list of sequences. The file is named by its __FILE__; the names are ours.
#include "spel.h"

typedef void (*sequence_step)();
// A running sequence: what begins it, what is called every frame and what ends it.
typedef int (*sequence_done)();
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

inline void clear_action(int i)
{
    game_actions[check_action(i, 39)].f0c = 1;
    game_actions[check_action(i, 40)].tick = 0;
    game_actions[check_action(i, 41)].begin = 0;
    game_actions[check_action(i, 42)].end = 0;
}

// FUNCTION: SPEL 0x4164c0
void init_game_actions()
{
    for (int i = 0; i < 13; i++) {
        clear_action(i);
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

inline void end_action(int index)
{
    if (!game_actions_ready)
        fatal_error("%s (%d) Game Actions not initted!", "C:\\work\\A2racII\\Game\\ev_main.cpp", 235);
    if (game_actions[check_action(index, 239)].f0c)
        fatal_error("%s (%d) Trying to delete a free game action slot! Index=%d", "C:\\work\\A2racII\\Game\\ev_main.cpp", 241, index);
    if (game_actions[check_action(index, 98)].end)
        game_actions[check_action(index, 100)].end();
    clear_action(index);
}

// FUNCTION: SPEL 0x416590
void exit_game_actions()
{
    if (!game_actions_ready)
        fatal_error("%s (%d) Game actions not initted!", "C:\\work\\A2racII\\Game\\ev_main.cpp", 165);
    for (int i = 0; i < 13; i++)
        if (!game_actions[check_action(i, 172)].f0c)
            end_action(i);
    game_actions_ready = 0;
}

inline int tick_action(int index)
{
    if (!game_actions[check_action(index, 58)].tick)
        fatal_error("%s (%d) NULL pointer for command function. Index=%d", "C:\\work\\A2racII\\Game\\ev_main.cpp", 60, index);
    return ((sequence_done)game_actions[check_action(index, 63)].tick)();
}

// Every frame: an action whose function returns not 0 is done.
// FUNCTION: SPEL 0x4168c0
void run_game_actions()
{
    if (!game_actions_ready)
        fatal_error("%s (%d) Game actions not initted!", "C:\\work\\A2racII\\Game\\ev_main.cpp", 268);
    for (int i = 0; i < 13; i++)
        if (!game_actions[check_action(i, 275)].f0c)
            if (tick_action(i))
                end_action(i);
}
