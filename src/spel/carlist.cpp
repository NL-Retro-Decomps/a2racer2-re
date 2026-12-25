// carlist.cpp: the list of the cars on the road, the racers' choice of cars and their times, and a
// blinking light. The file's name is not known; this one and the functions' names are ours.
#include "spel.h"

struct CarEntry {
    int used;                // +0x00
    int object;              // +0x04
    int kind;                // +0x08 4 = police
};
// GLOBAL: SPEL 0x4a64a0
extern CarEntry car_list[250];
// GLOBAL: SPEL 0x4a7058
extern int car_taken[7];
// GLOBAL: SPEL 0x4a5d30
extern int blinker_enable;
// GLOBAL: SPEL 0x4a5d3c
extern int blinker_frame;
// GLOBAL: SPEL 0x4a5d40
extern int blinker_last;
// GLOBAL: SPEL 0x4a5d34
extern int f_4a5d34;
// GLOBAL: SPEL 0x4d9a90
extern int shadow_object;
// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int anim, int frame);
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
// FUNCTION: SPEL 0x421300
void pause_timer(int timer);
// FUNCTION: SPEL 0x421260
void start_timer(int timer);
// FUNCTION: SPEL 0x466420
void draw_font_text(int font, int x, int y, const char *text);

// FUNCTION: SPEL 0x40c860
void tick_blinker()
{
    if (blinker_enable) {
        int now = GetTickCount();
        if (GetTickCount() - blinker_last >= 200) {
            blinker_last = now;
            blit_anim_frame_to_texture(14, blinker_frame);
            blinker_frame = !blinker_frame;
        }
    }
}

// FUNCTION: SPEL 0x40c8b0
void cops_chase_player()
{
    for (int i = 0; i < 250; i++) {
        if (car_list[i].used && car_list[i].kind == 4)
            cop_states[ai_instances[vehicles[car_list[i].object].ai].cop].suspect = player_object;
    }
    f_4a5d34 = 1;
    memset(siren_list, -1, sizeof(siren_list));
}

// FUNCTION: SPEL 0x4110e0
void set_shadow(int object)
{
    vehicles[object].shadow = shadow_object;
}

// FUNCTION: SPEL 0x411100
void clear_car_list()
{
    for (int i = 0; i < 250; i++) {
        car_list[i].used = 0;
        car_list[i].kind = 0;
        car_list[i].object = 0;
    }
}

inline int get_free_car_list_entry()
{
    for (int i = 0; i < 250; i++)
        if (!car_list[i].used)
            return i;
    fatal_error("(get_free_car_list_entry) no more free entry's");
    return -1;
}

// FUNCTION: SPEL 0x411120
void add_to_car_list(int object, int kind)
{
    int i = get_free_car_list_entry();
    car_list[i].used = 1;
    car_list[i].object = object;
    car_list[i].kind = kind;
}

// FUNCTION: SPEL 0x411410
int choose_car_above(int slot)
{
    int found = 0;
    for (int i = player_car; i < 7; i++) {
        if (!car_taken[i]) {
            racer_slots[slot].car = i;
            car_taken[i] = 1;
            found = 1;
            break;
        }
    }
    return found;
}

// FUNCTION: SPEL 0x411460
int choose_car_below(int slot)
{
    int found = 0;
    for (int i = player_car; i >= 0; i--) {
        if (!car_taken[i]) {
            racer_slots[slot].car = i;
            car_taken[i] = 1;
            found = 1;
            break;
        }
    }
    return found;
}

// FUNCTION: SPEL 0x411630
void start_racer_timers()
{
    start_timer(8);
    start_timer(9);
    start_timer(10);
}

// FUNCTION: SPEL 0x411650
void racer_finished(int object)
{
    if (racer_slots[0].object == object) {
        racer_slots[0].time = read_timer(8);
        pause_timer(8);
        racer_slots[0].finished = 1;
    }
    if (racer_slots[1].object == object) {
        racer_slots[1].time = read_timer(9);
        pause_timer(9);
        racer_slots[1].finished = 1;
    }
    if (racer_slots[2].object == object) {
        racer_slots[2].time = read_timer(10);
        pause_timer(10);
        racer_slots[2].finished = 1;
    }
}

// FUNCTION: SPEL 0x4116e0
void clear_text_lines()
{
    for (int y = 10; y <= 270; y += 20)
        draw_font_text(0, 10, y, "                                                              ");
}

// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// GLOBAL: SPEL 0x4e65e4
extern int chunks_used;
// GLOBAL: SPEL 0x4d9e60
extern int player_position;

// The times and places of the racers. For one who is still on the road the time is worked out from how
// far behind the player it is.
// FUNCTION: SPEL 0x4114a0
void rank_racers()
{
    int i, j;
    for (i = 0; i < 3; i++) {
        if (!racer_slots[i].finished) {
            racer_finished(ai_records[i].object);
            int length = chunks_used * nr_laps;
            int behind = player_progress - ai_instances[vehicles[ai_records[i].object].ai].progress;
            racer_slots[i].time += racer_slots[i].time / (length - behind) * behind;
        }
    }
    if (racer_slots[0].time == racer_slots[1].time)
        racer_slots[0].time = racer_slots[1].time + 1;
    if (racer_slots[0].time == racer_slots[2].time)
        racer_slots[0].time = racer_slots[2].time + 1;
    if (racer_slots[1].time == racer_slots[2].time)
        racer_slots[1].time = racer_slots[2].time + 1;
    for (i = 0; i < 3; i++) {
        racer_slots[i].position = 0;
        for (j = 0; j < 3; j++)
            if (j != i && racer_slots[i].time > racer_slots[j].time)
                racer_slots[i].position++;
    }
    for (i = 0; i < 3; i++)
        if (racer_slots[i].position >= player_position)
            racer_slots[i].position++;
}
