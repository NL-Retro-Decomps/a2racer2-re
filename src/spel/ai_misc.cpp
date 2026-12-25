// ai_misc.cpp: the racers' progress, their triggers and their cars' tuning. The file's name is not
// known; this one and the functions' names are ours.
#include "spel.h"

// GLOBAL: SPEL 0x4d9ed4
extern int tyre_upgrade;
// GLOBAL: SPEL 0x4d9b1c
extern int difficulty_modifier;
// FUNCTION: SPEL 0x40b030
void check_trigger(int trigger, int ai, int object);
// FUNCTION: SPEL 0x408780
int point_in_front(int object, const D3DVECTOR *p);

// FUNCTION: SPEL 0x40af90
void check_racer_trigger(int object, int chunk)
{
    trace("\ncheck_racer_trigger(%d, %d).\n", object, chunk);
    int c;
    if (chunk == -1)
        c = vehicles.data[object].chunk;
    else
        c = chunk;
    int ai = vehicles.data[object].ai;
    for (int i = 0; i < 2; i++)
        check_trigger(chunks.data[c].trigger[i], ai, object);
    check_trigger(((int *)&waypoints.data[vehicles.data[object].waypoint])[1], ai, object);
}

// FUNCTION: SPEL 0x409540
void track_racer_progress(int ai)
{
    AIRecord &r = ai_records[ai];
    if (vehicles.data[ai_records[ai].object].chunk != ai_records[ai].chunk) {
        ai_records[ai].prev_chunk = ai_records[ai].chunk;
        ai_records[ai].chunk = vehicles.data[ai_records[ai].object].chunk;
        ai_records[ai].chunk_time = 0;
        if (ai < 3) {
            if (chunk_after(ai_records[ai].chunk, ai_records[ai].prev_chunk) == 1)
                ai_instances.data[vehicles.data[racer_slots[ai].object].ai].progress += chunk_distance(ai_records[ai].prev_chunk, ai_records[ai].chunk);
            else
                ai_instances.data[vehicles.data[racer_slots[ai].object].ai].progress -= chunk_distance(ai_records[ai].prev_chunk, ai_records[ai].chunk);
        }
    } else
        ai_records[ai].chunk_time += game_timer.get_dt();
}

// FUNCTION: SPEL 0x408c00
int racers_ahead()
{
    int n = 0;
    for (int i = 0; i < 3; i++) {
        int progress = ai_instances.data[vehicles.data[racer_slots[i].object].ai].progress;
        if (player_progress < progress)
            n++;
        else if (player_progress == progress) {
            D3DVECTOR p;
            p.x = pos_x(ai_records[i].object);
            p.z = pos_z(ai_records[i].object);
            if (!point_in_front(player_object, &p))
                n++;
        }
    }
    return n;
}

// FUNCTION: SPEL 0x4108d0
void tune_racers()
{
    float factors[10] = {0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.1f, 1.2f, 1.3f, 1.4f, 1.5f};
    int upgrades = 0;
    if (motor_upgrade)
        upgrades = 1;
    if (gearbox_upgrade)
        upgrades++;
    if (tyre_upgrade)
        upgrades++;
    for (int i = 0; i < 3; i++) {
        int n = player_car + upgrades - ai_records[i].control.car_type;
        if (n < 0)
            n = 0;
        if (n > 3)
            n = 3;
        if (difficulty_modifier > 9)
            fatal_error("Difficulty modifier has invalid value");
        *(float *)&ai_records[i].control.f2c = n * 4.0f;
        if (gearbox_upgrade) {
            for (int g = 0; g < 6; g++)
                car_tweaks[ai_records[i].control.car_type].field[18 + g] *= factors[difficulty_modifier];
        } else {
            for (int g = 0; g < 5; g++)
                car_tweaks[ai_records[i].control.car_type].field[12 + g] *= factors[difficulty_modifier];
        }
    }
}
