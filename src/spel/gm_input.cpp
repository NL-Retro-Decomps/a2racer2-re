// gm_input.cpp: takes the player's keys and joystick from GAME.INI. The game has it in gm_init.cpp, by
// its __FILE__; it stands apart here because its headers clash with that file's. The names of the effects
// are ours, the function's is the game's own.
#include "spel.h"
#undef ARRAY_FILE
#include "di_list.h"

// GLOBAL: SPEL 0x4e4810
extern DIInput di_input;
// GLOBAL: SPEL 0x4e47c8
extern T_ARRAY<DIEffect *> di_effects;
// GLOBAL: SPEL 0x4d8d4c
extern void *program_instance;
// GLOBAL: SPEL 0x4d8e8c
extern int force_feedback;
// GLOBAL: SPEL 0x4d8e4c
extern int steer_effect_x;
// GLOBAL: SPEL 0x4d8e48
extern int steer_effect_z;
// GLOBAL: SPEL 0x4d8e54
extern int hit_effect_x;
// GLOBAL: SPEL 0x4d8e50
extern int hit_effect_z;
// GLOBAL: SPEL 0x4d8e58
extern int road_effect;
// The number of a joystick that was added, from 0.
inline int joystick_index(int i) { return *(&di_input.joystick1 + i); }
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *name);
// FUNCTION: SPEL 0x424490
void init_input_module(int left, int right, int up, int down, int extra1, int extra2, int k7, int k8, int sensitivity);
// FUNCTION: SPEL 0x424590
void set_input_devices(int device);
// FUNCTION: SPEL 0x4363c0
void init_input(void *window);
// FUNCTION: SPEL 0x435290
void init_di_effects(int n);

// FUNCTION: SPEL 0x423910
void set_game_input()
{
    trace("set_game_input\n");
    open_ini("GAME.INI");
    int device = read_ini_value_setting("INPUT", "DEVICE");
    int left = read_ini_value_setting("INPUT", "LEFT");
    int right = read_ini_value_setting("INPUT", "RIGHT");
    int up = read_ini_value_setting("INPUT", "UP");
    int down = read_ini_value_setting("INPUT", "DOWN");
    int extra1 = read_ini_value_setting("INPUT", "EXTRA1");
    int extra2 = read_ini_value_setting("INPUT", "EXTRA2");
    int sensitivity = read_ini_value_setting("INPUT", "SENSITIVITY");
    init_input_module(left, right, up, down, extra1, extra2, 0, 0, sensitivity);
    set_input_devices(device);
    if (device == 4) {
        init_input(program_instance);
        init_di_effects(40);
        if (di_input.add_device(3))
            fatal_error("%s(%d) Unable to add joystick device (no joystick found).\n", "C:\\work\\A2racII\\Game\\gm_init.cpp", 445);
        di_input.set_joystick_range(joystick_index(0), -1000, 1000, -1000, 1000);
        di_input.set_joystick_deadzone(joystick_index(0), 500);
        di_input.set_joystick_autocenter(joystick_index(0), 0);
        force_feedback = 0;
        if (di_input.has_force_feedback(joystick_index(0))) {
            force_feedback = 1;
            steer_effect_x = di_input.create_effect(joystick_index(0), "Constant Force");
            steer_effect_z = di_input.create_effect(joystick_index(0), "Constant Force");
            hit_effect_x = di_input.create_effect(joystick_index(0), "Constant Force");
            hit_effect_z = di_input.create_effect(joystick_index(0), "Constant Force");
            road_effect = di_input.create_effect(joystick_index(0), "Constant Force");
            if (steer_effect_x != -1) {
                di_effects[steer_effect_x]->set_duration(-1);
                di_effects[steer_effect_x]->set_direction(1, 0, 0);
                ((DIConstantEffect *)di_effects[steer_effect_x])->set_magnitude(0);
                di_effects[steer_effect_x]->start();
            }
            if (steer_effect_z != -1) {
                di_effects[steer_effect_z]->set_duration(-1);
                di_effects[steer_effect_z]->set_direction(0, 1, 0);
                ((DIConstantEffect *)di_effects[steer_effect_z])->set_magnitude(0);
                di_effects[steer_effect_z]->start();
            }
            if (hit_effect_x != -1) {
                di_effects[hit_effect_x]->set_duration(500);
                di_effects[hit_effect_x]->set_direction(1, 0, 0);
                ((DIConstantEffect *)di_effects[hit_effect_x])->set_magnitude(0);
                di_effects[hit_effect_x]->start();
            }
            if (hit_effect_z != -1) {
                di_effects[hit_effect_z]->set_duration(500);
                di_effects[hit_effect_z]->set_direction(0, 1, 0);
                ((DIConstantEffect *)di_effects[hit_effect_z])->set_magnitude(0);
                di_effects[hit_effect_z]->start();
            }
            if (road_effect != -1) {
                di_effects[road_effect]->set_duration(-1);
                di_effects[road_effect]->set_direction(0, 1, 0);
                ((DIConstantEffect *)di_effects[road_effect])->set_magnitude(0);
                di_effects[road_effect]->start();
            }
        }
    }
}
