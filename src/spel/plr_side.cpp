// plr_side.cpp: how the car turns and slides, in the shipped driving model (plr_step.cpp has the rest): once
// for the player and once for the racers. The file's name and the functions' names are ours.
#include <math.h>
#include "spel.h"
#include "rceng.h"

// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4d9df8
extern int gear_button;
// GLOBAL: SPEL 0x4a63e4
extern char car_stopped;
// GLOBAL: SPEL 0x4d9ec4
extern int tyre_upgrade;
// How long the car slides, at most 1.
// GLOBAL: SPEL 0x4a6480
extern float slide_time;
// How long the coupling is held with the gas down.
// GLOBAL: SPEL 0x4a6484
extern float rev_time;
// GLOBAL: SPEL 0x4a6488
extern float slide_speed;
// GLOBAL: SPEL 0x4a648c
extern float f_4a648c;
// The heading at the start of a slide.
// GLOBAL: SPEL 0x4a6490
extern float slide_heading;
// GLOBAL: SPEL 0x4a6494
extern char sliding;
// GLOBAL: SPEL 0x484ad0
extern float step_angle;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;

#define TWO_PI 6.2831853f

inline float length(float x, float z) { return (float)sqrt(x * x + z * z); }

// Not matching yet.
// FUNCTION: SPEL 0x40f3c0
void drive_sideways(int object, float steering, float gas)
{
    float dt = game_timer.get_dt();
    float loss;
    if (!gear_button && rev_time == 0.0f) {
        loss = vehicles[object].yaw_rate;
        loss *= 10.0f;
        vehicles[object].yaw_rate -= loss * dt;
    }
    if (gear_button && vehicles[object].speed == 0.0f && gas > 80.0f) {
        float shake;
        float wave = sin(rev_time * TWO_PI);
        if (rev_time <= 4.0f) {
            float size = rev_time * 0.1f;
            shake = size * wave;
        } else
            shake = wave * 0.4f;
        rev_time += game_timer.get_dt();
        vehicles[object].yaw_rate += shake;
    } else {
        if (rev_time != 0.0f && gas > 0.0f) {
            float start = rev_time * 0.25f;
            vehicles[object].speed = start * car_tweaks[player_car].field[13 + gearbox_upgrade * 6] * gas * 0.01f;
            if (vehicles[object].speed > car_tweaks[player_car].field[13 + gearbox_upgrade * 6])
                vehicles[object].speed = car_tweaks[player_car].field[13 + gearbox_upgrade * 6];
        }
        rev_time = 0.0f;
    }
    if (!gear_button) {
        f_4a648c = 0.0f;
        slide_heading = 0.0f;
        slide_time = 0.0f;
        if (tyre_upgrade)
            loss = vehicles[object].lateral * 10.0f;
        else
            loss = vehicles[object].lateral * 5.0f;
        vehicles[object].lateral -= loss * dt;
    }
    float grip;
    if (fabs(vehicles[object].speed) < 2.0f && fabs(vehicles[object].lateral) < 2.0f)
        grip = sin(fabs(pi * vehicles[object].speed * 0.25f)) * car_tweaks[player_car].field[30];
    else
        grip = car_tweaks[player_car].field[30];
    float half = steering * 0.5;
    float along = vehicles[object].speed * 50.0f;
    float angle = half * TWO_PI;
    angle *= 1.0f / 360.0f;
    if (angle > TWO_PI)
        angle -= TWO_PI;
    else if (angle < 0.0f)
        angle += TWO_PI;
    float slip = grip * dt * steering * step_angle + step_angle * (dt * (along * sin(angle)));
    float turn = slip;
    if (slip > TWO_PI)
        slip -= TWO_PI;
    else if (slip < 0.0f)
        slip += TWO_PI;
    int steps = (int)d3d_objects[vehicles[object].d3d].yaw % 4096;
    if (steps < 0)
        steps += 4096;
    float heading = steps * (1.0f / 4096.0f);
    heading *= TWO_PI;
    if (!gear_button && slide_time == 0.0f) {
        if (sliding && fabs(vehicles[object].lateral) < 3.0f)
            sliding = 0;
        float factor = 10.0 - fabs(vehicles[object].speed) * 0.15f;
        if (factor < 2.5f)
            factor = 2.5f;
        if (slip > 0.0f && slip < TWO_PI) {
            skid = (int)fabs((float)sin(slip) * 20.0f);
            if (skid > 10)
                skid = 10;
            if (vehicles[object].speed < 10.0f && skid) {
                skid = 5;
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += factor * turn;
                else
                    vehicles[object].yaw_rate -= factor * turn;
                vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
                d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
            } else {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += factor * turn;
                else
                    vehicles[object].yaw_rate -= factor * turn;
                if (fabs(steering) > 20.0f)
                {
                    float drag = (0.25f - vehicles[object].speed * 0.003f) * vehicles[object].speed;
                    vehicles[object].speed -= drag * dt;
                }
                d3d_objects[vehicles[object].d3d].roll -= game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
            }
        } else {
            skid = 0;
            if (vehicles[object].speed < 0.0f)
            {
                float push = vehicles[object].speed * -0.05f;
                vehicles[object].yaw_rate += push * factor * turn;
            }
            else
                vehicles[object].yaw_rate -= factor * turn;
            d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * steering;
        }
        if (vehicles[object].speed < 1.0f)
            skid = 0;
        float turned = vehicles[object].yaw_rate * dt;
        float side = vehicles[object].lateral * cos(turned) - vehicles[object].speed * sin(turned);
        if (tyre_upgrade)
            vehicles[object].lateral = side;
        else
            vehicles[object].lateral = side * 0.8f;
    } else {
        sliding = 1;
        if (slide_heading == 0.0f)
            slide_heading = heading;
        float time = slide_time;
        time += dt;
        slide_time = time;
        if (slide_time > 1.0f)
            slide_time = 1.0f;
        slide_speed = length(vehicles[object].lateral, vehicles[object].speed);
        if (slide_speed > 1.0f) {
            float amount = slide_time * steering * 0.27f;
            float rate = sin(slide_speed * pi * 0.004f) * amount;
            rate *= 0.5f;
            if (vehicles[object].speed < 0.0f && car_stopped)
                vehicles[object].yaw_rate = rate;
            else
                vehicles[object].yaw_rate = -rate;
            if (steering == 0.0f) {
                vehicles[object].lateral -= (vehicles[object].lateral * 2.0f) * dt;
                vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
            } else {
                float loss = vehicles[object].lateral;
                vehicles[object].lateral -= loss * dt;
                loss = vehicles[object].speed;
                vehicles[object].speed -= loss * dt;
            }
            skid = (int)(slide_speed * 2.0f);
            if (skid > 10)
                skid = 10;
        } else {
            if (rev_time == 0.0f)
                skid = 0;
            vehicles[object].lateral = 0.0f;
            vehicles[object].speed = 0.0f;
            vehicles[object].yaw_rate = 0.0f;
        }
    }
}

// The same for a racer; it takes the grip of the player's car.
// Not matching yet.
// FUNCTION: SPEL 0x410280
void fn_410280(int racer)
{
    float dt = game_timer.get_dt();
    ai_records[racer].control.steer *= -1.0f;
    int object = ai_records[racer].object;
    float loss;
    if (!ai_records[racer].control.coast) {
        loss = vehicles[object].yaw_rate;
        loss *= 10.0f;
        vehicles[object].yaw_rate -= loss * dt;
    }
    if (!ai_records[racer].control.coast) {
        ai_records[racer].control.drift_sum = 0.0f;
        ai_records[racer].control.drift_start = 0.0f;
        ai_records[racer].control.drift_timer = 0.0f;
        if (tyre_upgrade)
            loss = vehicles[object].lateral * 10.0f;
        else
            loss = vehicles[object].lateral * 5.0f;
        vehicles[object].lateral -= loss * dt;
    }
    float grip;
    if (fabs(vehicles[object].speed) < 2.0f && fabs(vehicles[object].lateral) < 2.0f)
        grip = sin(fabs(pi * vehicles[object].speed * 0.25f)) * car_tweaks[player_car].field[30];
    else
        grip = car_tweaks[player_car].field[30];
    float half = ai_records[racer].control.steer * 0.5;
    float along = vehicles[object].speed * 50.0f;
    float angle = half * TWO_PI;
    angle *= 1.0f / 360.0f;
    if (angle > TWO_PI)
        angle -= TWO_PI;
    else if (angle < 0.0f)
        angle += TWO_PI;
    float slip = grip * dt * step_angle * ai_records[racer].control.steer + step_angle * (dt * (along * sin(angle)));
    float turn = slip;
    if (slip > TWO_PI)
        slip -= TWO_PI;
    else if (slip < 0.0f)
        slip += TWO_PI;
    int steps = (int)d3d_objects[vehicles[object].d3d].yaw % 4096;
    if (steps < 0)
        steps += 4096;
    float heading = steps * (1.0f / 4096.0f);
    heading *= TWO_PI;
    if (!ai_records[racer].control.coast && ai_records[racer].control.drift_timer == 0.0f) {
        float factor = 10.0 - fabs(vehicles[object].speed) * 0.15f;
        if (factor < 2.5f)
            factor = 2.5f;
        if (slip > 0.0f && slip < TWO_PI) {
            if (vehicles[object].speed < 10.0f && skid) {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += turn * factor;
                else
                    vehicles[object].yaw_rate -= turn * factor;
                d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            } else {
                if (vehicles[object].speed < 0.0f)
                    vehicles[object].yaw_rate += turn * factor;
                else
                    vehicles[object].yaw_rate -= turn * factor;
                d3d_objects[vehicles[object].d3d].roll -= game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            }
        } else {
            if (vehicles[object].speed < 0.0f)
                vehicles[object].yaw_rate -= ai_records[racer].control.steer * -0.004f;
            else
                vehicles[object].yaw_rate -= turn * factor;
            d3d_objects[vehicles[object].d3d].roll += game_timer.get_dt() * car_tweaks[player_car].field[29] * ai_records[racer].control.steer;
            vehicles[object].speed -= loss * dt * 0.5f;
        }
        float turned = vehicles[object].yaw_rate * dt;
        float side = vehicles[object].lateral * cos(turned) - vehicles[object].speed * sin(turned);
        if (tyre_upgrade)
            vehicles[object].lateral = side;
        else
            vehicles[object].lateral = side * 0.8f;
    } else {
        if (ai_records[racer].control.drift_start == 0.0f)
            ai_records[racer].control.drift_start = heading;
        ai_records[racer].control.drift_timer += dt;
        if (ai_records[racer].control.drift_timer > 1.0f)
            ai_records[racer].control.drift_timer = 1.0f;
        float speed = length(vehicles[object].lateral, vehicles[object].speed);
        if (speed > 1.0f) {
            float rate = sin(speed * pi * 0.004f) * (ai_records[racer].control.drift_timer * ai_records[racer].control.steer * 0.18f);
            if (racer < 3)
                rate *= 0.5f;
            else
                rate *= 1.25f;
            if (vehicles[object].speed < 0.0f && car_stopped)
                vehicles[object].yaw_rate = rate;
            else
                vehicles[object].yaw_rate = -rate;
            ai_records[racer].control.drift_sum += game_timer.get_dt() * rate;
            if (racer < 3) {
                if (ai_records[racer].control.steer == 0.0f) {
                    vehicles[object].lateral -= (vehicles[object].lateral * 2.0f) * dt;
                    vehicles[object].speed -= (vehicles[object].speed * 2.0f) * dt;
                } else {
                    float loss = vehicles[object].lateral;
                    vehicles[object].lateral -= loss * dt;
                    loss = vehicles[object].speed;
                    vehicles[object].speed -= loss * dt;
                }
            } else {
                vehicles[object].lateral -= (vehicles[object].lateral * 3.0f) * dt;
                vehicles[object].speed -= (vehicles[object].speed * 3.0f) * dt;
            }
        } else {
            vehicles[object].lateral = 0.0f;
            vehicles[object].speed = 0.0f;
            vehicles[object].yaw_rate = 0.0f;
        }
    }
    ai_records[racer].control.steer *= -1.0f;
}
