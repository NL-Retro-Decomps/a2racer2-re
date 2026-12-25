// ai_car.cpp: the engine and the brakes of a computer car. The file's name is not known; this one and
// the function's name are ours.
#include <math.h>
#include "spel.h"

// FUNCTION: SPEL 0x40eae0
float ai_acceleration(int ai, float *part);

// Not matching yet.
// FUNCTION: SPEL 0x40ff90
void fn_40ff90(int ai)
{
    float throttle = ai_records[ai].control.throttle;
    float brake = ai_records[ai].control.brake;
    int gear = ai_records[ai].control.gear;
    int object = ai_records[ai].object;
    int top_gear = 4 + (gearbox_upgrade ? 1 : 0);
    float dt = game_timer.get_dt();
    if (throttle == 0.0f) {
        if (vehicles[object].speed < 0.0f) {
            vehicles[object].speed += car_tweaks[player_car].field[28] * dt;
            if (vehicles[object].speed > 0.0f)
                vehicles[object].speed = 0.0f;
        } else {
            vehicles[object].speed -= car_tweaks[player_car].field[28] * dt;
            if (vehicles[object].speed < 0.0f)
                vehicles[object].speed = 0.0f;
        }
    }
    if (throttle > 0.0f)
        ai_records[ai].control.stopped = 0;
    float speed = vehicles[object].speed;
    float part;
    float power = ai_acceleration(ai, &part);
    if (vehicles[object].speed > 1.0f) {
        if (part > car_tweaks[player_car].field[24] && gear < top_gear) {
            ai_records[ai].control.gear++;
            power = ai_acceleration(ai, &part);
        }
        if (part < car_tweaks[player_car].field[25] && gear > 0) {
            ai_records[ai].control.gear--;
            power = ai_acceleration(ai, &part);
        }
    }
    float stop = car_tweaks[player_car].field[27];
    if (stop > 0.0f)
        stop = -stop;
    if (ai_records[ai].control.coast) {
        power = 0.0f;
        stop = 0.0f;
    }
    vehicles[object].speed = (throttle * power + brake * stop) * dt + speed;
    if (brake > 0.0f) {
        if (fabs(vehicles[object].speed) < 0.4f && !ai_records[ai].control.stopped) {
            vehicles[object].speed = 0.0f;
            ai_records[ai].control.stopped = 1;
        }
        float dive = vehicles[object].speed * brake;
        if (dive > 1000.0f)
            dive = 1000.0f;
        vehicles[object].pitch_w -= game_timer.get_dt() * dive;
    }
    if (vehicles[object].speed < -13.333f)
        vehicles[object].speed = -13.333f;
}
