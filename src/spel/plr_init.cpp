// plr_init.cpp: the player's values at the start and the prize at the end. The second one's file is
// plr_main.cpp by its __FILE__; this file's name and the functions' names are ours.
#include "spel.h"

// GLOBAL: SPEL 0x4d9e40
extern int f_4d9e40;
// GLOBAL: SPEL 0x4d9ec8
extern int has_turbo;
// GLOBAL: SPEL 0x4d9e3c
extern int turbo_tank;
// GLOBAL: SPEL 0x4a63d0
extern int easy;
// GLOBAL: SPEL 0x483850
extern int start_chunk;
// GLOBAL: SPEL 0x4d9e60
extern int player_position;
// FUNCTION: SPEL 0x421770
void set_timer(int timer, int ms, int a);

// FUNCTION: SPEL 0x427fd0
void init_player()
{
    f_4d9e40 = 100;
    turbo_tank = has_turbo ? 100 : 0;
    set_timer(3, 0xfffffff, 0);
    easy = difficulty == 0;
    if (start_chunk == -1)
        fatal_error("GEORGE: Init order bad!");
    player_progress = vehicles[player_object].chunk - start_chunk;
}

// FUNCTION: SPEL 0x4280c0
int get_prize()
{
    int prizes[4] = { 55000, 35000, 15000, 0 };
    if (player_position < 0 || player_position >= 4)
        fatal_error("%s (%d) Illegal index player position! \n Index was: %d", "C:\\work\\A2racII\\Game\\plr_main.cpp", 204, player_position);
    int prize = prizes[player_position];
    if (etappe == 6)
        prize *= 4;
    if (player_position == 3 && difficulty == 0)
        prize = 5000;
    return prize;
}

// The other upgrades of the shop. The names are ours.
// GLOBAL: SPEL 0x4d9ec4
extern int tyre_upgrade;
// GLOBAL: SPEL 0x4d9ecc
extern int abs_upgrade;
// GLOBAL: SPEL 0x4a63c8
extern int abs_on;
// GLOBAL: SPEL 0x4d9cf0
extern float f_4d9cf0;

inline float tuning(int i) { return car_table[player_car].field[i]; }

// FUNCTION: SPEL 0x428400
void apply_upgrades()
{
    abs_on = 0;
    car_table[player_car].field[50] = 1.0f;
    if (motor_upgrade) {
        car_table[player_car].field[23] *= 1.3;
        car_table[player_car].field[24] *= 1.1;
        car_table[player_car].field[22] *= 1.1;
    }
    if (tyre_upgrade) {
        car_table[player_car].field[14] *= 1.2;
        car_table[player_car].field[16] *= 1.2;
        car_table[player_car].field[17] *= 1.2;
        car_table[player_car].field[19] *= 1.2;
    }
    if (abs_upgrade)
        abs_on = 1;
    if (gearbox_upgrade) {
        car_table[player_car].field[26] = tuning(38);
        car_table[player_car].field[27] = tuning(39);
        car_table[player_car].field[28] = tuning(40);
        car_table[player_car].field[29] = tuning(41);
        car_table[player_car].field[30] = tuning(42);
        car_table[player_car].field[31] = tuning(43);
        car_table[player_car].field[32] = tuning(44);
        car_table[player_car].field[33] = tuning(45);
        car_table[player_car].field[33] = tuning(45);
        car_table[player_car].field[34] = tuning(46);
        car_table[player_car].field[35] = tuning(47);
    }
    if (has_turbo)
        turbo_tank = 100;
    f_4d9cf0 = tuning(50);
}
