// car_main.cpp: car shadows and vehicle constructor (discoveries, Car shadows).
#include "spel.h"

// The shadow object index (discoveries: init_car_shadow_object 0x410df0 keeps the index here).
// GLOBAL: SPEL 0x4d9a90
int shadow_object;

// The car's top-gear ceiling in m/s for the checkpoint clock: the upgraded 6th gear's ceiling
// (A[23]) when the gearbox upgrade is owned, else the stock 5th's (A[16]), plus 4.0 with the
// motor upgrade. Its only caller is the checkpoint clock at 0x42433f (discoveries, "The
// checkpoint clock on the highway stages"). The name is ours.
// FUNCTION: SPEL 0x410b00
float car_top_speed(int car)
{
    if (car < 0 || car >= 7)
#line 283 "C:\\work\\A2racII\\Game\\Car_main.cpp"
        fatal_error("%s (%d) Incorrect index car : %d", __FILE__, __LINE__, car);
    float top;
    if (gearbox_upgrade)
        top = car_tweaks[car].field[23];
    else
        top = car_tweaks[car].field[16];
    if (motor_upgrade)
        top -= -4.0f;
    return top;
}

// Fills the 16 vehicle records' anim ids from their names, then starts the player, traffic,
// grid, AI, cops and ADAC. The name is the game's own (the trace before the call in
// init_game).
// FUNCTION: SPEL 0x410b60
void init_game_cars()
{
    char *field = (char *)&car_table[0].anim;
    char *end = field + 16 * sizeof(CarRecord);
    do {
        *(int *)field = get_anim_name_index(field - 14);
        field += sizeof(CarRecord);
    } while ((int)field < (int)end);
    init_player_car();
    fn_40ca70();
    fn_411170();
    fn_4093b0();
    fn_40c8b0();
    fn_40c4f0();
}

// Calls 0x457060 (an accessor from object3d.cpp) with the shadow object index. The name is ours.
// FUNCTION: SPEL 0x410bb0
void fn_410bb0()
{
    extern void fn_457060(int);
    fn_457060(shadow_object);
}