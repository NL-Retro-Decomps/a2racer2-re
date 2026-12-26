// plr_tick.cpp: what the player's car does each frame. The message names plr_car.cpp; it is in a file of its
// own here for its headers. The names are ours.
#include <math.h>
#include "spel.h"
#undef ARRAY_FILE
#include "di_list.h"

#define PLR_CAR "C:\\work\\A2racII\\Game\\plr_car.cpp"

// As Vehicle in spel.h.
class c_obj_main {
public:
    // FUNCTION: SPEL 0x43fb90
    void clear_forces();
};
// The sounds of a damaged engine.
struct DamageSound {
    int sample;              // +0x00 -1 when it is off
    int damage;              // +0x04 from this damage on
    int sound;               // +0x08
};
// GLOBAL: SPEL 0x48b440
extern DamageSound damage_sounds[2];
// GLOBAL: SPEL 0x4d9e70
extern int player_progress;
// GLOBAL: SPEL 0x4d9e34
extern int player_speed;
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// GLOBAL: SPEL 0x4d9e48
extern D3DVECTOR player_place;
// GLOBAL: SPEL 0x4a63cc
extern int against;
// GLOBAL: SPEL 0x4d9df4
extern int throttle_held;
// GLOBAL: SPEL 0x4d9e10
extern int brake_lights;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9b0c
extern int object_lights_on;
// GLOBAL: SPEL 0x48b458
extern int left_light;
// GLOBAL: SPEL 0x48b45c
extern int right_light;
// GLOBAL: SPEL 0x4d9e64
extern int player_on_ai;
// GLOBAL: SPEL 0x4a63d8
extern float engine_volume;
// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4d9e58
extern int f_4d9e58;
// GLOBAL: SPEL 0x4d9a9c
extern int race_running;
// GLOBAL: SPEL 0x4d8e80
extern int input_device;
// GLOBAL: SPEL 0x4d9df0
extern float steer_power;
// GLOBAL: SPEL 0x4a5dc8
extern float steer_help;
// GLOBAL: SPEL 0x4a5d48
extern float steer_most;
// GLOBAL: SPEL 0x4d9af0
extern int f_4d9af0;
// GLOBAL: SPEL 0x4d9cdc
extern float throttle;
// GLOBAL: SPEL 0x4d9cd8
extern float steering;
// GLOBAL: SPEL 0x4d9e08
extern int brake;
// GLOBAL: SPEL 0x4d9e68
extern float player_top_speed;
// GLOBAL: SPEL 0x4d8e8c
extern int force_feedback;
// GLOBAL: SPEL 0x4d8e4c
extern int steer_effect_x;
// GLOBAL: SPEL 0x4d8e48
extern int steer_effect_z;
// GLOBAL: SPEL 0x4d8e58
extern int road_effect;
// GLOBAL: SPEL 0x4d9dfc
extern int skidding;
// GLOBAL: SPEL 0x4d9df8
extern int gear_button;
// GLOBAL: SPEL 0x4e4810
extern DIInput di_input;
// GLOBAL: SPEL 0x4e47c8
extern T_ARRAY<DIEffect *> di_effects;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
// FUNCTION: SPEL 0x407660
int chunk_after(int a, int b);
// FUNCTION: SPEL 0x442700
int chunk_distance(int from, int to);
// FUNCTION: SPEL 0x427070
void update_engine_sound();
// FUNCTION: SPEL 0x41b560
void set_object_light(int index, int on);
// FUNCTION: SPEL 0x42b100
void set_brake_lights(int on);
// FUNCTION: SPEL 0x428090
void turbo_tick();
// FUNCTION: SPEL 0x4281b0
int get_damage();
// FUNCTION: SPEL 0x428700
int sndfx_loop(int n);
// FUNCTION: SPEL 0x428760
void stop_if_playing(int sample);
// FUNCTION: SPEL 0x442590
void rceng_check_chunk_triggers(int object);
// FUNCTION: SPEL 0x413900
void move_wheels(int object);
// FUNCTION: SPEL 0x40ede0
float keep_above_road(int object);
// FUNCTION: SPEL 0x4265b0
void drive_by_keyboard(int object);
// FUNCTION: SPEL 0x4269c0
void drive_by_joypad(int object);
// FUNCTION: SPEL 0x426e00
void drive_by_input_module(int object);
// FUNCTION: SPEL 0x426f50
void drive_by_joystick(int object);
// FUNCTION: SPEL 0x41eac0
void turn_sky(float direction);
// FUNCTION: SPEL 0x40fc30
void drive_player(int object, float steering, float gas, float brake);
// FUNCTION: SPEL 0x40cfd0
void drive_player_2(int object, float steer, float gas);
// FUNCTION: SPEL 0x466420
void draw_font_text(int font, int x, int y, const char *text, ...);

inline float cosine(int angle) { angle &= angle_mask; return cos_table[angle]; }

inline float size_of(float v) { return fabs(v); }
inline float power(float a, float b) { return pow(a, b); }

inline void light_brakes(int on)
{
    if (f_4d9aac && object_lights_on) {
        set_object_light(left_light, on);
        set_object_light(right_light, on);
    } else
        set_brake_lights(on);
}

inline void joystick_axes(int *x, int *y, int *z)
{
    int joystick = di_input.joystick1;
    di_input.get_joystick(joystick, x, y, z);
}

// The tick of the player: its place, lights, sounds and driving, and the push of a steering wheel.
// FUNCTION: SPEL 0x425e20
int player_tick(int object)
{
    if (vehicles[object].chunk != vehicles[object].prev_chunk) {
        if (chunk_after(vehicles[object].chunk, vehicles[object].prev_chunk) == 1)
        {
            int before = vehicles[object].prev_chunk;
            player_progress += chunk_distance(vehicles[object].chunk, before);
        }
        else
            player_progress -= chunk_distance(vehicles[object].chunk, vehicles[object].prev_chunk);
    }
    player_speed = (int)(vehicles[player_object].speed * 3.6f);
    player_chunk = vehicles[object].chunk;
    player_place = d3d_objects[vehicles[object].d3d].pos;
    ((c_obj_main *)&vehicles[object])->clear_forces();
    update_engine_sound();
    if (against != 1 && throttle_held != 1) {
        if (brake_lights) {
            brake_lights = 0;
            light_brakes(0);
        }
    } else if (!brake_lights) {
        brake_lights = 1;
        light_brakes(1);
    }
    turbo_tick();
    int damage = get_damage();
    for (int i = 0; i < 2; i++) {
        if (damage >= damage_sounds[i].damage) {
            if (damage_sounds[i].sample == -1)
                damage_sounds[i].sample = sndfx_loop(damage_sounds[i].sound);
        } else if (damage_sounds[i].sample != -1)
            stop_if_playing(damage_sounds[i].sample);
    }
    rceng_check_chunk_triggers(object);
    if (player_on_ai) {
        handle_basic_ai(player_object);
        move_wheels(player_object);
        d3d_objects[vehicles[player_object].d3d].pos.y = keep_above_road(player_object);
        vehicles[player_object].lateral = 0.0f;
        vehicles[player_object].f70 = 0.0f;
        engine_volume = 0.0f;
        skid = 0;
        d3d_objects[vehicles[object].d3d].roll = 0.0f;
        return 1;
    }
    if (!f_4d9e58) {
        engine_volume = 0.0f;
        skid = 0;
        vehicles[player_object].lateral = 0.0f;
        vehicles[player_object].f70 = 0.0f;
        vehicles[player_object].speed = 0.0f;
        vehicles[player_object].yaw_rate = 0.0f;
        return 1;
    }
    if (race_running) {
        switch (input_device) {
        case 1:
            drive_by_keyboard(object);
            break;
        case 2:
            drive_by_joypad(object);
            break;
        case 3:
            drive_by_input_module(object);
            break;
        case 4:
            drive_by_joystick(object);
            break;
        default:
            fatal_error("(handle_player_car) %s(%d) : Invalid input device", PLR_CAR, 659);
        }
        turn_sky(cosine((int)d3d_objects[vehicles[object].d3d].yaw));
        switch (input_device) {
        case 1:
        case 2:
            steer_power = 3.0f;
            steer_help = 5.0f;
            steer_most = 25.0f;
            break;
        case 3:
        case 4:
            steer_power = 3.0f;
            steer_help = 3.0f;
            steer_most = 20.0f;
            break;
        }
        if (!f_4d9af0) {
            float steer = steering;
            float gas = throttle;
            drive_player(object, steer, gas, brake);
        } else {
            float steer, gas;
            int speed = abs((int)vehicles[object].speed);
            steer = (power(2.71828f, -(speed * (steer_power / player_top_speed))));
            steer = (steering - 30.0f) * ((steer_most - steer_help) * steer + steer_help) * 0.00058177643f;
            gas = ((throttle - 20.0f) * 0.05f);
            draw_font_text(0, 10, 430, "%3.3f", steer);
            drive_player_2(object, steer, gas);
        }
        if (input_device == 4 && force_feedback) {
            int x, y, z;
            float force;
            joystick_axes(&x, &y, &z);
            if (steer_effect_x != -1) {
                float push = x;
                float size = size_of(push);
                if (size > 50.0)
                    force = ((size - 50.0f) / 950.0f) * 4000.0f + 4000.0f;
                else
                    force = (float)(size / 50.0f) * 4000.0f;
                if (push < 0.0f)
                    di_effects[steer_effect_x]->set_direction(1, 0, 0);
                else
                    di_effects[steer_effect_x]->set_direction(-1, 0, 0);
                force = size_of(force);
                if (force > 10000.0f)
                    force = 10000.0f;
                ((DIConstantEffect *)di_effects[steer_effect_x])->set_magnitude(-(int)force);
            }
            if (steer_effect_z != -1) {
                float push = y;
                float size = size_of(push);
                if (size > 50.0)
                    force = ((size - 50.0f) / 950.0f) * 5000.0f + 3000.0f;
                else
                    force = (float)(size / 50.0f) * 3000.0f;
                if (push < 0.0f)
                    di_effects[steer_effect_z]->set_direction(0, 1, 0);
                else
                    di_effects[steer_effect_z]->set_direction(0, -1, 0);
                force = size_of(force);
                if (force > 10000.0f)
                    force = 10000.0f;
                ((DIConstantEffect *)di_effects[steer_effect_z])->set_magnitude(-(int)force);
            }
            if (road_effect != -1) {
                force = 0.0f;
                if (skidding || gear_button) {
                    if (vehicles[object].speed >= 0.0f)
                        di_effects[road_effect]->set_direction(0, 1, 0);
                    else
                        di_effects[road_effect]->set_direction(0, -1, 0);
                    if (gear_button) {
                        if (fabs(vehicles[object].speed) > 3.6f)
                            force = -10000.0f;
                    } else
                        force = 10000.0f;
                }
                ((DIConstantEffect *)di_effects[road_effect])->set_magnitude((int)force);
            }
        }
        move_wheels(object);
    }
    return 1;
}
