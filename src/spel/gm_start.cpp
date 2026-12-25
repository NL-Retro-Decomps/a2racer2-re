// gm_start.cpp: the start of a race, the keys and the window's messages. The file's name is not known;
// this one is ours. "Calling 'start_game'" gives that name, notes of the project the others.
#include "spel.h"

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x4d9e54
extern int f_4d9e54;

// FUNCTION: SPEL 0x427fd0
void init_player();
// GLOBAL: SPEL 0x4d9e58
extern int f_4d9e58;
// GLOBAL: SPEL 0x4d9e94
extern int player_parts[8];
// GLOBAL: SPEL 0x4d9e6c
extern int f_4d9e6c;

// FUNCTION: SPEL 0x424e30
void start_game()
{
    int i, j;
    set_game_mode(1);
    init_player();
    int object = player_object;
    f_4d9e54 = 0;
    race_running = 0;
    f_4d9e58 = 0;
    flag_4d9a78 = 1;
    for (i = 0; i < 8; i++)
        if (player_parts[i] != -1)
            vehicles[object].set_part(i, player_parts[i]);
    for (i = 0; i < 3; i++) {
        object = racer_slots[i].object;
        for (j = 0; j < 8; j++)
            if (racer_slots[i].parts[j] != -1)
                vehicles[object].set_part(j, racer_slots[i].parts[j]);
    }
}

// The trigger ZERO_CHUNK_MARKER.
// FUNCTION: SPEL 0x42ae20
void car_at_zero_chunk(int object)
{
    if (object == player_object)
        f_4d9e6c = 1;
    if (racer_slots[0].object == object)
        racer_slots[0].f14 = !racer_slots[0].f14;
    if (racer_slots[1].object == object)
        racer_slots[1].f14 = !racer_slots[1].f14;
    if (racer_slots[2].object == object)
        racer_slots[2].f14 = !racer_slots[2].f14;
}

// The keys of Game.ini's [INPUT].
// GLOBAL: SPEL 0x4d8e60
extern int input_left;
// GLOBAL: SPEL 0x4d8e64
extern int input_right;
// GLOBAL: SPEL 0x4d8e68
extern int input_up;
// GLOBAL: SPEL 0x4d8e6c
extern int input_down;
// GLOBAL: SPEL 0x4d8e70
extern int input_extra1;
// GLOBAL: SPEL 0x4d8e74
extern int input_extra2;
// GLOBAL: SPEL 0x4d8e78
extern int input_7;
// GLOBAL: SPEL 0x4d8e7c
extern int input_8;
// GLOBAL: SPEL 0x4d8e80
extern int input_device;
// GLOBAL: SPEL 0x4d8e84
extern int input_source;
// GLOBAL: SPEL 0x4d8e88
extern int input_sensitivity;
// GLOBAL: SPEL 0x4d8e90
extern int input_inited;
// FUNCTION: SPEL 0x46ec80
void set_joystick_key(int joystick, int slot, int key);
// FUNCTION: SPEL 0x46ed90
int read_joystick(int joystick, int width, int height, int *x, int *y, int *buttons);

// FUNCTION: SPEL 0x424490
void init_input_module(int left, int right, int up, int down, int extra1, int extra2, int k7, int k8, int sensitivity)
{
    input_left = left;
    input_right = right;
    input_up = up;
    input_down = down;
    input_extra1 = extra1;
    input_extra2 = extra2;
    input_7 = k7;
    input_8 = k8;
    set_joystick_key(1, 0, input_left);
    set_joystick_key(1, 1, input_right);
    set_joystick_key(1, 2, input_up);
    set_joystick_key(1, 3, input_down);
    set_joystick_key(1, 4, input_extra1);
    set_joystick_key(1, 5, input_extra2);
    set_joystick_key(1, 6, input_7);
    set_joystick_key(1, 7, input_8);
    input_source = 1;
    input_sensitivity = sensitivity;
    input_inited = 1;
}

// FUNCTION: SPEL 0x424590
void set_input_devices(int device)
{
    if (!input_inited)
        fatal_error("(set_input_devices) input module not inited (call init_input_module)");
    switch (device) {
    case 1:
        input_device = 1;
        input_source = 1;
        break;
    case 2:
        input_device = 2;
        input_source = 2;
        set_joystick_key(1, 0, input_left);
        set_joystick_key(1, 1, input_right);
        set_joystick_key(1, 2, 0);
        set_joystick_key(1, 3, input_down);
        set_joystick_key(1, 4, input_up);
        set_joystick_key(1, 6, input_7);
        set_joystick_key(1, 5, input_extra1);
        set_joystick_key(1, 7, input_8);
        break;
    case 3:
        input_device = 3;
        input_source = 2;
        break;
    case 4:
        input_device = 4;
        input_source = 2;
        break;
    default:
        fatal_error("(set_input_devices) invalid device (%d)", device);
    }
}

// FUNCTION: SPEL 0x46ebc0
void poll_joysticks();
// FUNCTION: SPEL 0x466960
int key_is_pressed(int key, int device);

// The keys that are pressed, a bit for each.
// FUNCTION: SPEL 0x4246c0
int read_input_keys()
{
    int keys = 0;
    if (!input_inited)
        fatal_error("(handle_input_module) input module not inited (call init_input_module)");
    if (input_device == 3)
        fatal_error("(handle_input_module) trying to read wrong input device (device is STEAR)");
    if (input_device == 2)
        poll_joysticks();
    if (key_is_pressed(input_left, input_source))
        keys |= 1;
    if (key_is_pressed(input_right, input_source))
        keys |= 2;
    if (key_is_pressed(input_up, input_source))
        keys |= 4;
    if (key_is_pressed(input_down, input_source))
        keys |= 8;
    if (key_is_pressed(input_extra1, input_source))
        keys |= 16;
    if (key_is_pressed(input_extra2, input_source))
        keys |= 32;
    if (key_is_pressed(input_7, input_source))
        keys |= 64;
    if (key_is_pressed(input_8, input_source))
        keys |= 128;
    return keys;
}

// FUNCTION: SPEL 0x4247f0
int handle_input_module(int width, int height, int *x_out, int *y_out)
{
    int result = 0;
    int x = 0;
    int y = 0;
    int buttons = 0;
    if (!input_inited)
        fatal_error("(handle_input_module) input module not inited (call init_input_module)");
    if (input_device != 3)
        fatal_error("(handle_input_module) trying to read wrong input device (device is not STEAR)");
    read_joystick(1, width, height, &x, &y, &buttons);
    if (x > width)
        x = width;
    if (x < 0)
        x = 0;
    if (y > height)
        y = height;
    if (y < 0)
        y = 0;
    *x_out = x;
    *y_out = y;
    if (buttons & 4)
        result = 1;
    if (buttons & 8)
        result |= 2;
    if (buttons & 1)
        result |= 4;
    if (buttons & 2)
        result |= 8;
    if (buttons & 0x10)
        result |= 0x10;
    if (buttons & 0x20)
        result |= 0x20;
    if (buttons & 0x40)
        result |= 0x40;
    if (buttons & 0x80)
        result |= 0x80;
    return result;
}

// FUNCTION: SPEL 0x420740
int get_config_489631();
// FUNCTION: SPEL 0x428700
int sndfx_loop(int n);
// FUNCTION: SPEL 0x428760
void stop_if_playing(int sample);
// FUNCTION: SPEL 0x467950
void set_sample_volume(int sample, int volume);
// FUNCTION: SPEL 0x467800
void set_sample_frequency(int sample, int frequency);
// How much the tyres slip.
// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x48b460
extern int skid_sample;

// FUNCTION: SPEL 0x4259a0
void update_skid_sound()
{
    int volume = get_config_489631();
    if (volume) {
        int v = (skid - 11) * 100;
        if (v > -100)
            v = -100;
        if (v < -1100)
            v = -1100;
        int frequency = skid * 700 + 15000;
        if (frequency > 28000)
            frequency = 28000;
        if (frequency < 15000)
            frequency = 15000;
        if (skid < 4) {
            if (skid_sample != -1) {
                stop_if_playing(skid_sample);
                skid_sample = -1;
            }
        } else if (skid_sample != -1) {
            set_sample_volume(skid_sample, v - volume - 100);
            set_sample_frequency(skid_sample, frequency);
        } else {
            skid_sample = sndfx_loop(39);
            set_sample_volume(skid_sample, v - volume - 100);
            set_sample_frequency(skid_sample, frequency);
        }
    }
}

// USER32's, through the import table.
struct MSG {
    void *hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned long time;
    long x, y;
};
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(MSG *msg, void *window, unsigned int first, unsigned int last, unsigned int remove);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const MSG *msg);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const MSG *msg);
extern "C" __declspec(dllimport) int __stdcall WaitMessage();
struct Surface;
// GLOBAL: SPEL 0x4f01e4
extern int window_active;
// GLOBAL: SPEL 0x4eabd8
extern Surface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern Surface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern Surface *third_surface;
// FUNCTION: SPEL 0x465670
void restore_surface(Surface *s);
// FUNCTION: SPEL 0x45a220
void restore_textures();
// FUNCTION: SPEL 0x44cc50
void restore_zbuffer();
struct DIInput {
    // FUNCTION: SPEL 0x439f80
    int acquire_all();
};
// GLOBAL: SPEL 0x4e4810
extern DIInput di_input;

// 1 when the program has to stop.
// FUNCTION: SPEL 0x431540
int my_handle_win_msg()
{
    MSG msg;
    int waited = 0;
    int got;
    do {
        got = 0;
        if (PeekMessageA(&msg, 0, 0, 0, 1)) {
            got = 1;
            if (msg.message == 18)
                return 1;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (!window_active) {
            WaitMessage();
            waited = 1;
        }
    } while (got || !window_active);
    if (waited) {
        restore_surface(back_buffer);
        restore_surface(front_buffer);
        restore_surface(third_surface);
        restore_textures();
        restore_zbuffer();
        if (input_device == 4)
            di_input.acquire_all();
    }
    return 0;
}
