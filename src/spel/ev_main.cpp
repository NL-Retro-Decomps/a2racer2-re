// ev_main.cpp: the list of sequences. The file is named by its __FILE__; the names are ours.
#include "spel.h"

struct GameAction {
    int f00;
    int f04;
    int f08;
    int f0c;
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
        game_actions[check_action(i, 40)].f04 = 0;
        game_actions[check_action(i, 41)].f00 = 0;
        game_actions[check_action(i, 42)].f08 = 0;
    }
    game_actions_ready = 1;
}
