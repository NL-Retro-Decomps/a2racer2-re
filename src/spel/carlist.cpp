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
// GLOBAL: SPEL 0x4d9a88
extern int grid_chunk;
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

// FUNCTION: SPEL 0x4420f0
D3DVECTOR rceng_get_waypoint_position(int chunk, int lane, int side);
// FUNCTION: SPEL 0x43f770
int add_object(D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, int (*on_tick)(int), int (*on_collision)(int), int f10, int sample);
// FUNCTION: SPEL 0x43f8a0
void init_physics(int object, D3DVECTOR velocity, float yaw_rate, float mass, float e, float width, float length);
// FUNCTION: SPEL 0x442230
void rceng_set_object_to_chunk_angle(int object, int chunk, int direction);
// FUNCTION: SPEL 0x4424b0
void rceng_add_object_in_waypoint_obstacle_list(int object, int is_player);
// FUNCTION: SPEL 0x4426c0
void add_to_physics_list(int object);

inline float car_mass(int type)
{
    return car_table[type].field[1];
}
inline float car_width(int type)
{
    return car_table[type].field[2];
}
inline float car_length(int type)
{
    return car_table[type].field[3];
}

// Puts a car on the road; gives its object.
// FUNCTION: SPEL 0x410bc0
int add_car(int cartype, int chunk, int lane, int side, int dir, int (*handler)(int), int (*collision)(int), int kind)
{
    D3DVECTOR angles(0.0f, 0.0f, 0.0f);
    D3DVECTOR velocity(0.0f, 0.0f, 0.0f);
    if (cartype < 0 || cartype > 16)
        fatal_error("(add_car) tryimg to add an invalid car type (%d) max. (%d)\n", cartype, 16);
    chunk = wrap_chunk(chunk);
    int object = add_object(rceng_get_waypoint_position(chunk, lane, side), angles, car_table[cartype].anim, 0, handler, collision, 0, *(int *)&car_table[cartype].field[54]);
    init_physics(object, velocity, 0.0f, car_mass(cartype), 0.2f, car_width(cartype), car_length(cartype));
    rceng_set_object_to_chunk_angle(object, chunk, dir);
    vehicles[object].prev_chunk = chunk;
    vehicles[object].chunk = chunk;
    vehicles[object].side = side;
    if (kind == 1 || kind == 3 || kind == 4)
        vehicles[object].f04 = 1;
    vehicles[object].waypoint = waypoint_at(chunk, lane, side);
    rceng_add_object_in_waypoint_obstacle_list(object, 0);
    set_shadow(object);
    add_to_car_list(object, kind);
    add_to_physics_list(object);
    d3d_objects[vehicles[object].d3d].update_lod();
    return object;
}

// FUNCTION: SPEL 0x421770
void set_timer(int timer, int milliseconds, int down);
// FUNCTION: SPEL 0x40ac90
int racer_tick(int object);
// FUNCTION: SPEL 0x4136c0
void add_wheels(int car, int object);

int choose_car_above(int slot);
int choose_car_below(int slot);

// Gives the other three racers a place at the start, a car and a driver.
// FUNCTION: SPEL 0x411170
void place_racers()
{
    int taken[4] = {0, 0, 0, 0};
    int side = !reversed;
    int i;
    taken[player_position] = 1;
    for (i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            if (!taken[j]) {
                racer_slots[i].position = j;
                taken[j] = 1;
                break;
            }
        }
    }
    set_timer(8, 0xfffffff, 0);
    set_timer(9, 0xfffffff, 0);
    set_timer(10, 0xfffffff, 0);
    memset(car_taken, 0, sizeof(car_taken));
    car_taken[player_car] = 1;
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            int found = 0;
            int j;
            for (j = player_car; j >= 0; j--) {
                if (!car_taken[j]) {
                    racer_slots[i].car = j;
                    car_taken[j] = 1;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                for (j = player_car; j < 7; j++) {
                    if (!car_taken[j]) {
                        racer_slots[i].car = j;
                        car_taken[j] = 1;
                        break;
                    }
                }
            }
        } else {
            if (!choose_car_above(i))
                choose_car_below(i);
        }
    }
    for (i = 0; i < 3; i++) {
        int chunk = wrap_chunk(grid_chunk - racer_slots[i].position);
        int lane = rceng_get_valid_lane(chunk, side, 4);
        int car = racer_slots[i].car;
        int behavior;
        switch (car) {
        case 0:
            behavior = 7;
            break;
        case 1:
            behavior = 9;
            break;
        case 2:
            behavior = 8;
            break;
        case 5:
            behavior = 12;
            break;
        case 4:
            behavior = 11;
            break;
        case 6:
            behavior = 13;
            break;
        default:
            behavior = 10;
            break;
        }
        int object = add_car(car, chunk, lane, side, 1, racer_tick, mesh_damage_collision_func, 3);
        add_ai(object, behavior, waypoint_at(chunk, lane, side), lane);
        vehicles[object].f38 = 0;
        add_wheels(car, object);
        vehicles[object].always = 1;
        racer_slots[i].object = object;
        ai_records[i].object = object;
        racer_slots[i].finished = 0;
        ai_records[i].control.car_type = car;
        racer_slots[i].f14 = 0;
        trace("racer car added, object nr. = %d.\n", object);
    }
}

// place_racers calls these two; without this /Ob2 takes them in.
#pragma auto_inline(off)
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

#pragma auto_inline(on)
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
