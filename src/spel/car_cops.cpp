// car_cops.cpp: the sirens. The file is named by its __FILE__; the names in it are ours.
#include "spel.h"

#define CAR_COPS "C:\\work\\A2racII\\Game\\Car_cops.cpp"
#define SNDFX_POLITIE_SIRENE 40

// GLOBAL: SPEL 0x4a5d38
extern int sirens_on;
// GLOBAL: SPEL 0x4a5d34
extern int f_4a5d34;
// GLOBAL: SPEL 0x4a5d30
extern int blinker_enable;
// FUNCTION: SPEL 0x4289e0
void sndfx_set_object_sample(int object, int sample);

inline int siren_slot(int object)
{
    if (!f_4a5d34)
        fatal_error("\n%s (%d) Array of active cops not initted yet!", CAR_COPS, 114);
    for (int i = 0; i < 20; i++)
        if (siren_list[i] == object)
            return i;
    return -1;
}
inline int free_siren_slot()
{
    if (!f_4a5d34)
        fatal_error("\n%s (%d) Array of active cops not initted yet!", CAR_COPS, 82);
    for (int i = 0; i < 20; i++)
        if (siren_list[i] == -1)
            return i;
    return -1;
}
inline void add_siren(int object)
{
    if (siren_slot(object) == -1) {
        int slot = free_siren_slot();
        if (slot != -1)
            siren_list[slot] = object;
    }
}
inline void remove_siren(int object)
{
    int slot = siren_slot(object);
}
inline void set_siren(int object, int on)
{
    if (!f_4a5d34)
        fatal_error("\n%s (%d) Array of active cops not initted yet!", CAR_COPS, 147);
    if (on)
        add_siren(object);
    else
        remove_siren(object);
}

// Turns a police car's siren on or off.
// Not matching yet.
// FUNCTION: SPEL 0x40c640
void siren(int object, int on)
{
    int ai = vehicles[object].ai;
    trace("COP: object = %d. ai = %d. ON/OFF = %d.\n", object, ai, on);
    if (on) {
        trace("obj_sample(%d) = %d. SNDFX_POLITIE_SIRENE = %d.\n", object, vehicles[object].sample, SNDFX_POLITIE_SIRENE);
        if (vehicles[object].sample != SNDFX_POLITIE_SIRENE) {
            ai_instances[ai].old_sample = vehicles[object].sample;
            trace("Changing to SIRENE, ai_old_smaple(%d) = %d.\n", ai, ai_instances[ai].old_sample);
            sndfx_set_object_sample(object, SNDFX_POLITIE_SIRENE);
            sirens_on++;
        } else {
            trace("SIRENE already on!\n");
            sirens_on++;
        }
    } else {
        trace("obj_sample(obj_index) = %d. SNDFX_POLITIE_SIRENE = %d.\n", vehicles[object].sample, SNDFX_POLITIE_SIRENE);
        if (vehicles[object].sample == SNDFX_POLITIE_SIRENE) {
            trace("Changing to ai_old_sample(%d) = %d.\n", ai, ai_instances[ai].old_sample);
            sndfx_set_object_sample(object, ai_instances[ai].old_sample);
        }
        sirens_on--;
        if (sirens_on < 0)
            sirens_on = 0;
        if (sirens_on == 0)
            blit_anim_frame_to_texture(14, 0);
    }
    set_siren(object, on);
    blinker_enable = sirens_on != 0;
}
