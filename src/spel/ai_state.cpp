// ai_state.cpp: the numbers of the computer's drivers. The file's name and the function's are ours; that it
// stands between ai_race.cpp and ai_main.cpp in the program is known by its address.
#include "spel.h"

// GLOBAL: SPEL 0x49b014
extern float angle_units;

#define PI 3.1415927f
// A yaw rate's gain, from degrees.
#define TURN(degrees) ((degrees) * 120.0f * PI / angle_units)

// Allocates the states of n drivers and fills the table of behaviours: 0 to 6 of ordinary cars, 7 to 13 of
// racers, by their skill, 14 and 15 of others. With the easiest difficulty the racers are slower.
// FUNCTION: SPEL 0x405bc0
void init_ai_states(int n)
{
    float speed1 = 0.98f;
    float speed2 = 0.96f;
    float speed3 = 0.94f;
    float speed4 = 0.92f;
    float speed5 = 0.9f;
    float speed6 = 0.88f;
    if (!difficulty) {
        speed1 -= 0.02f;
        speed2 -= 0.05f;
        speed3 -= 0.07f;
        speed4 -= 0.09f;
        speed5 -= 0.12f;
        speed6 -= 0.14f;
    }
    ai_instances.init(n);
    ai_behaviours.init_used(16);

    ai_behaviours[0].look_ahead = 6;
    ai_behaviours[0].range = 2.0f;
    ai_behaviours[0].brake_speed = 45.0f;
    ai_behaviours[0].turn = TURN(36.0f);
    ai_behaviours[0].acceleration = 2.0f;
    ai_behaviours[0].preferred_speed = 50.0f;
    ai_behaviours[0].deceleration = 12.5f;
    ai_behaviours[0].f1c = 200.0f;
    ai_behaviours[0].f20 = 200.0f;
    ai_behaviours[0].f24 = 300.0f;
    ai_behaviours[0].f28 = 2.0f;

    ai_behaviours[1].look_ahead = 5;
    ai_behaviours[1].range = 2.0f;
    ai_behaviours[1].brake_speed = 15.0f;
    ai_behaviours[1].turn = TURN(30.0f);
    ai_behaviours[1].acceleration = 3.75f;
    ai_behaviours[1].preferred_speed = 25.0f;
    ai_behaviours[1].deceleration = 14.0f;
    ai_behaviours[1].f1c = 200.0f;
    ai_behaviours[1].f20 = 200.0f;
    ai_behaviours[1].f24 = 300.0f;
    ai_behaviours[1].f28 = 2.0f;

    ai_behaviours[2].look_ahead = 8;
    ai_behaviours[2].range = 1.0f;
    ai_behaviours[2].brake_speed = 11.5f;
    ai_behaviours[2].turn = TURN(16.0f);
    ai_behaviours[2].acceleration = 2.55f;
    ai_behaviours[2].preferred_speed = 25.0f;
    ai_behaviours[2].deceleration = 13.0f;
    ai_behaviours[2].f1c = 200.0f;
    ai_behaviours[2].f20 = 200.0f;
    ai_behaviours[2].f24 = 300.0f;
    ai_behaviours[2].f28 = 2.0f;

    ai_behaviours[3].look_ahead = 4;
    ai_behaviours[3].range = 1.2f;
    ai_behaviours[3].brake_speed = 21.0f;
    ai_behaviours[3].turn = TURN(22.0f);
    ai_behaviours[3].acceleration = 3.9f;
    ai_behaviours[3].preferred_speed = 25.0f;
    ai_behaviours[3].deceleration = 14.5f;
    ai_behaviours[3].f1c = 200.0f;
    ai_behaviours[3].f20 = 200.0f;
    ai_behaviours[3].f24 = 300.0f;
    ai_behaviours[3].f28 = 2.0f;

    ai_behaviours[4].look_ahead = 4;
    ai_behaviours[4].range = 1.3f;
    ai_behaviours[4].brake_speed = 25.0f;
    ai_behaviours[4].turn = TURN(20.0f);
    ai_behaviours[4].acceleration = 4.8f;
    ai_behaviours[4].preferred_speed = 25.0f;
    ai_behaviours[4].deceleration = 15.8f;
    ai_behaviours[4].f1c = 200.0f;
    ai_behaviours[4].f20 = 200.0f;
    ai_behaviours[4].f24 = 300.0f;
    ai_behaviours[4].f28 = 2.0f;

    ai_behaviours[5].look_ahead = 5;
    ai_behaviours[5].range = 1.25f;
    ai_behaviours[5].brake_speed = 32.0f;
    ai_behaviours[5].turn = TURN(32.0f);
    ai_behaviours[5].acceleration = 9.0f;
    ai_behaviours[5].preferred_speed = 40.0f;
    ai_behaviours[5].deceleration = 14.0f;
    ai_behaviours[5].f1c = 200.0f;
    ai_behaviours[5].f20 = 200.0f;
    ai_behaviours[5].f24 = 400.0f;
    ai_behaviours[5].f28 = 2.0f;

    ai_behaviours[6].look_ahead = 4;
    ai_behaviours[6].range = 1.25f;
    ai_behaviours[6].brake_speed = 32.0f;
    ai_behaviours[6].turn = TURN(27.0f);
    ai_behaviours[6].acceleration = 6.3f;
    ai_behaviours[6].preferred_speed = 40.0f;
    ai_behaviours[6].deceleration = 16.2f;
    ai_behaviours[6].f1c = 125.0f;
    ai_behaviours[6].f20 = 100.0f;
    ai_behaviours[6].f24 = 150.0f;
    ai_behaviours[6].f28 = 2.0f;

    ai_behaviours[14].look_ahead = 6;
    ai_behaviours[14].range = 1.23f;
    ai_behaviours[14].brake_speed = 58.0f;
    ai_behaviours[14].turn = TURN(37.0f);
    ai_behaviours[14].acceleration = 12.0f;
    ai_behaviours[14].preferred_speed = 70.0f;
    ai_behaviours[14].deceleration = 18.0f;
    ai_behaviours[14].f1c = 115.0f;
    ai_behaviours[14].f20 = 70.0f;
    ai_behaviours[14].f24 = 80.0f;
    ai_behaviours[14].f28 = 2.0f;

    ai_behaviours[15].look_ahead = 4;
    ai_behaviours[15].range = 1.2f;
    ai_behaviours[15].brake_speed = 19.0f;
    ai_behaviours[15].turn = TURN(30.0f);
    ai_behaviours[15].acceleration = 3.5f;
    ai_behaviours[15].preferred_speed = 24.0f;
    ai_behaviours[15].deceleration = 15.0f;
    ai_behaviours[15].f1c = 200.0f;
    ai_behaviours[15].f20 = 100.0f;
    ai_behaviours[15].f24 = 120.0f;
    ai_behaviours[15].f28 = 2.0f;

    ai_behaviours[7].look_ahead = 7;
    ai_behaviours[7].range = 1.25f;
    ai_behaviours[7].brake_speed = 33.0f;
    ai_behaviours[7].turn = TURN(35.0f);
    ai_behaviours[7].acceleration = 2.5f;
    ai_behaviours[7].preferred_speed = 37.0f;
    ai_behaviours[7].deceleration = 15.0f;
    ai_behaviours[7].f1c = 80.0f;
    ai_behaviours[7].f20 = 75.0f;
    ai_behaviours[7].f24 = 85.0f;
    ai_behaviours[7].f28 = 2.0f;

    ai_behaviours[8].look_ahead = 7;
    ai_behaviours[8].range = 1.25f;
    ai_behaviours[8].brake_speed = 47.0f * speed2;
    ai_behaviours[8].turn = TURN(35.0f);
    ai_behaviours[8].acceleration = 4.1f * speed2;
    ai_behaviours[8].preferred_speed = 52.0f * speed2;
    ai_behaviours[8].deceleration = 14.8f;
    ai_behaviours[8].f1c = 80.0f;
    ai_behaviours[8].f20 = 75.0f;
    ai_behaviours[8].f24 = 85.0f;
    ai_behaviours[8].f28 = 2.0f;

    ai_behaviours[9].look_ahead = 7;
    ai_behaviours[9].range = 1.25f;
    ai_behaviours[9].brake_speed = 49.0f * speed1;
    ai_behaviours[9].turn = TURN(35.0f);
    ai_behaviours[9].acceleration = 4.7f * speed1;
    ai_behaviours[9].preferred_speed = 55.0f * speed1;
    ai_behaviours[9].deceleration = 14.8f;
    ai_behaviours[9].f1c = 80.0f;
    ai_behaviours[9].f20 = 75.0f;
    ai_behaviours[9].f24 = 85.0f;
    ai_behaviours[9].f28 = 2.0f;

    ai_behaviours[10].look_ahead = 7;
    ai_behaviours[10].range = 1.25f;
    ai_behaviours[10].brake_speed = 62.0f * speed3;
    ai_behaviours[10].turn = TURN(35.0f);
    ai_behaviours[10].acceleration = 7.5f * speed3;
    ai_behaviours[10].preferred_speed = 68.0f * speed3;
    ai_behaviours[10].deceleration = 14.8f;
    ai_behaviours[10].f1c = 80.0f;
    ai_behaviours[10].f20 = 75.0f;
    ai_behaviours[10].f24 = 85.0f;
    ai_behaviours[10].f28 = 2.0f;

    ai_behaviours[11].look_ahead = 7;
    ai_behaviours[11].range = 1.25f;
    ai_behaviours[11].brake_speed = 72.0f * speed4;
    ai_behaviours[11].turn = TURN(35.2f);
    ai_behaviours[11].acceleration = 9.5f * speed4;
    ai_behaviours[11].preferred_speed = 80.0f * speed4;
    ai_behaviours[11].deceleration = 14.8f;
    ai_behaviours[11].f1c = 80.0f;
    ai_behaviours[11].f20 = 75.0f;
    ai_behaviours[11].f24 = 85.0f;
    ai_behaviours[11].f28 = 2.0f;

    ai_behaviours[12].look_ahead = 7;
    ai_behaviours[12].range = 1.25f;
    ai_behaviours[12].brake_speed = 80.0f * speed5;
    ai_behaviours[12].turn = TURN(35.6f);
    ai_behaviours[12].acceleration = 9.0f * speed5;
    ai_behaviours[12].preferred_speed = 90.0f * speed5;
    ai_behaviours[12].deceleration = 14.8f;
    ai_behaviours[12].f1c = 80.0f;
    ai_behaviours[12].f20 = 75.0f;
    ai_behaviours[12].f24 = 85.0f;
    ai_behaviours[12].f28 = 2.0f;

    ai_behaviours[13].look_ahead = 7;
    ai_behaviours[13].range = 1.25f;
    ai_behaviours[13].brake_speed = 90.0f * speed6;
    ai_behaviours[13].turn = TURN(36.0f);
    ai_behaviours[13].acceleration = 10.5f * speed6;
    ai_behaviours[13].preferred_speed = 100.0f * speed6;
    ai_behaviours[13].deceleration = 14.8f;
    ai_behaviours[13].f1c = 80.0f;
    ai_behaviours[13].f20 = 75.0f;
    ai_behaviours[13].f24 = 85.0f;
    ai_behaviours[13].f28 = 2.0f;
}
