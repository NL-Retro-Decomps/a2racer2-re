// txt_reml.cpp: the brake lights of the player's car. The file is named by its __FILE__; the
// function's name is ours.
#include "spel.h"

// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int anim, int frame);

// FUNCTION: SPEL 0x42b100
void set_brake_lights(int on)
{
    int car = player_car;
    int cars[7] = { 0, 1, 2, 3, 4, 5, 6 };
    if (car < 0 || car >= 7)
        fatal_error("%s (%d) Illegal car! \nCar was: %d", "C:\\work\\A2racII\\Game\\txt_reml.cpp", 59, car);
    blit_anim_frame_to_texture(cars[car], on ? car * 2 : car * 2 + 1);
}
