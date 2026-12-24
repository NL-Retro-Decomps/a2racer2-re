// plr_car.cpp: small functions of the player's car. The file is named by its __FILE__; the names
// are ours.
#include "spel.h"

// GLOBAL: SPEL 0x48b438
extern int player_ai;
// GLOBAL: SPEL 0x4d9e64
extern int player_on_ai;
// GLOBAL: SPEL 0x4e6760
extern int contact;
// GLOBAL: SPEL 0x4e6768
extern int contact_a;
// GLOBAL: SPEL 0x4e676c
extern int contact_b;
// FUNCTION: SPEL 0x406800
void init_ai(int object, int a, int waypoint, int b);
// FUNCTION: SPEL 0x427de0
void player_hit(int object);

// FUNCTION: SPEL 0x4258f0
void player_to_ai()
{
    int waypoint = vehicles.data[player_object].waypoint;
    if (player_ai == -1) {
        init_ai(player_object, 0, waypoint, 0);
        player_ai = vehicles.data[player_object].ai;
    }
    ai_instances.data[vehicles.data[player_object].ai].waypoint = waypoint;
    vehicles.data[player_object].f38 = 0;
    player_on_ai = 1;
}

// FUNCTION: SPEL 0x425980
void player_from_ai()
{
    vehicles.data[player_object].f38 = 0;
    player_on_ai = 0;
}

// FUNCTION: SPEL 0x427c70
int handle_player_contact()
{
    if (!contact)
        fatal_error("%s(%d) :collision not active error\n", "C:\\work\\A2racII\\Game\\plr_car.cpp", 1954);
    if (contact_a == player_object || contact_b == player_object)
        player_hit(player_object);
    return 1;
}
