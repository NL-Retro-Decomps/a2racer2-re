// gm_main.cpp: the modes of the game. The names are ours.
#include "spel.h"

typedef void (*sequence_step)();
// FUNCTION: SPEL 0x416760
void add_sequence(int index, sequence_step begin, sequence_step tick, sequence_step end);
// 1 in the modes after the race.
// GLOBAL: SPEL 0x4d9aa0
extern int race_over;
// GLOBAL: SPEL 0x4d9e58
extern int f_4d9e58;
// FUNCTION: SPEL 0x416ce0
void flight_begin();
// FUNCTION: SPEL 0x416e00
void flight_tick();
// FUNCTION: SPEL 0x416fe0
void start_countdown();
// FUNCTION: SPEL 0x4154d0
void finish_begin();
// FUNCTION: SPEL 0x4155d0
void finish_tick();
// FUNCTION: SPEL 0x415690
void finish_end();
// FUNCTION: SPEL 0x416060
void game_over_begin();
// FUNCTION: SPEL 0x4162e0
void game_over_tick();
// FUNCTION: SPEL 0x416440
void game_over_end();
// FUNCTION: SPEL 0x415300
void cops_begin();
// FUNCTION: SPEL 0x415420
void cops_tick();
// FUNCTION: SPEL 0x415490
void cops_end();

#pragma auto_inline(off)
// FUNCTION: SPEL 0x424d20
void set_game_mode(int mode)
{
    game_mode = mode;
    switch (mode) {
    case 1:
        race_over = 0;
        add_sequence(2, flight_begin, flight_tick, start_countdown);
        break;
    case 2:
        race_over = 0;
        break;
    case 0:
        race_over = 0;
        race_running = 1;
        f_4d9e58 = 1;
        break;
    case 3:
        race_over = 1;
        add_sequence(4, finish_begin, finish_tick, finish_end);
        break;
    case 4:
        race_running = 0;
        f_4d9e58 = 0;
        flag_4d9a78 = 0;
        break;
    case 6:
        race_over = 1;
        add_sequence(12, game_over_begin, game_over_tick, game_over_end);
        break;
    case 8:
        race_over = 1;
        add_sequence(11, cops_begin, cops_tick, cops_end);
        break;
    }
}

// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x46faa0
int get_volume(int device);
// FUNCTION: SPEL 0x46fa00
int set_volume(int device, int volume);
// FUNCTION: SPEL 0x421300
void pause_timer(int timer);
// FUNCTION: SPEL 0x4213a0
void resume_timer(int timer);
// FUNCTION: SPEL 0x421680
void restart_timer(int timer, int milliseconds);
// 1 the game is paused, 2 it asks whether to stop.
// GLOBAL: SPEL 0x4d9ab4
extern int pause_mode;

// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);

inline void wait_key_up(int key)
{
    while (is_key_down(key))
        ;
}

// FUNCTION: SPEL 0x4248d0
void pause_game()
{
    int i;
    int timers[6] = { 8, 9, 10, 0, 3, 11 };
    int volume = get_volume(4);
    set_volume(4, 0);
    for (i = 0; i < 6; i++)
        pause_timer(timers[i]);
    switch (pause_mode) {
    case 1: {
        int pressed = 0;
        wait_key_up('P');
        while (!pressed) {
            for (int key = 0; key < 256; key++)
                if (is_key_down(key)) {
                    pressed = 1;
                    wait_key_up(key);
                }
        }
        break;
    }
    case 2: {
        int stop = 0;
        wait_key_up(27);
        while (!stop) {
            if (is_key_down('J') || is_key_down('Y')) {
                stop = 1;
                set_game_mode(4);
            }
            if (is_key_down(27) || is_key_down('N')) {
                wait_key_up(27);
                break;
            }
        }
        break;
    }
    }
    for (i = 0; i < 6; i++)
        resume_timer(timers[i]);
    set_volume(4, volume);
    game_timer.reset();
}

// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
// GLOBAL: SPEL 0x4d9b2c
extern int followed;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// GLOBAL: SPEL 0x4d9eb8
extern int invulnerable;
// GLOBAL: SPEL 0x4d9b00
extern int overlay_detail;
// FUNCTION: SPEL 0x4149b0
void follow_object(int object);

// The keys of the race.
// FUNCTION: SPEL 0x424ee0
void handle_keys()
{
    if (is_key_down('T'))
        sndfx_play(41);
    if (follow_allowed && is_key_down('M')) {
        wait_key_up('M');
        if (++followed > 3)
            followed = 0;
        if (followed == 3)
            follow_object(player_object);
        else
            follow_object(ai_records[followed].object);
    }
    if (is_key_down(17) && is_key_down(' ') && is_key_down('T') && !tracks[etappe].city) {
        radio_message = 44;
        restart_timer(11, 180000);
    }
    if (is_key_down(17) && is_key_down(' ') && is_key_down('I')) {
        radio_message = 46;
        invulnerable = 1;
    }
    if (is_key_down('D')) {
        if (++overlay_detail > 3)
            overlay_detail = 0;
        wait_key_up('D');
    }
    if (is_key_down(27) && game_mode != 6 && game_mode != 3)
        pause_mode = 2;
    if (is_key_down('P') && game_mode != 6 && game_mode != 3)
        pause_mode = 1;
}

// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// GLOBAL: SPEL 0x4a63dc
extern int skid;
// GLOBAL: SPEL 0x4867a4
extern int race_end;
// The seconds left when the clock last ticked.
// GLOBAL: SPEL 0x4d9b28
extern int last_second;
// GLOBAL: SPEL 0x4d9afc
extern int overlay_off;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// FUNCTION: SPEL 0x440850
void update_objects(int chunk, int n, int player);
// FUNCTION: SPEL 0x40b2d0
void move_cars(int object);
// FUNCTION: SPEL 0x4144b0
void handle_game_cameras();
// FUNCTION: SPEL 0x425a90
void smoke_from_tyres();
// FUNCTION: SPEL 0x41dd00
void make_skid(int object, int skid);
// FUNCTION: SPEL 0x425090
void render_game();
// FUNCTION: SPEL 0x424ee0
void handle_keys();
// FUNCTION: SPEL 0x434460
void start_paths();
// FUNCTION: SPEL 0x434380
void move_paths();
// FUNCTION: SPEL 0x4168c0
void run_game_actions();
// FUNCTION: SPEL 0x421870
int timer_done(int timer);
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
// FUNCTION: SPEL 0x4281b0
int get_damage();
// FUNCTION: SPEL 0x403340
void ai_fsm_update();
// FUNCTION: SPEL 0x408ed0
void ai_run();
// FUNCTION: SPEL 0x41bdd0
int fn_41bdd0();
// FUNCTION: SPEL 0x420760
int get_config_489629();
// FUNCTION: SPEL 0x4689f0
void fn_4689f0(int to, int from, int x, int y, int width, int height, int to_x, int to_y, int to_width, int to_height, int f);
// FUNCTION: SPEL 0x464ef0
void flip();

inline void check_player_time()
{
    if (!tracks[etappe].city && !game_mode) {
        if (timer_done(11)) {
            race_end = 1;
            set_game_mode(6);
        } else {
            int seconds = read_timer(11) / 1000;
            if (seconds < 6 && seconds != last_second) {
                last_second = seconds;
                sndfx_play(10);
            }
        }
    }
}

// One frame of the race. The name is the game's own, as are those it puts in the log.
// FUNCTION: SPEL 0x424a70
void handle_game()
{
    trace("handle_game()\n");
    trace("calling -> gt_update_timer()\n");
    game_timer.update();
    trace("calling -> rceng_handle_objects()\n");
    update_objects(vehicles[player_object].chunk, chunks_visible * 2, player_object);
    trace("calling -> ai_check_cars_outside_handling_range()\n");
    move_cars(player_object);
    trace("calling -> handle_game_cameras()\n");
    handle_game_cameras();
    smoke_from_tyres();
    make_skid(player_object, skid);
    trace("calling -> render_game()\n");
    render_game();
    trace("calling -> check_game_keys()\n");
    handle_keys();
    start_paths();
    move_paths();
    trace("calling -> handle_game_actions()\n");
    run_game_actions();
    trace("calling -> check_player_time()\n");
    check_player_time();
    trace("calling -> check_player_damage()\n");
    if (get_damage() >= 99 && !game_mode) {
        race_end = 0;
        set_game_mode(6);
    }
    if (!ai_model) {
        ai_fsm_update();
        ai_run();
    }
    if (!overlay_off) {
        trace("calling -> draw_2d_display()\n");
        fn_41bdd0();
    }
    trace("calling -> update_game_screen()\n");
    switch (get_config_489629()) {
    default:
        fatal_error("%s(%d) - (winmain) - Illegal renderfocus.\n", "C:\\work\\A2racII\\Game\\Gm_main.cpp", 624);
        break;
    case 2:
        fn_4689f0(2, 1, 0, 0, display_width, display_height, 0, 0, display_width, display_height, 0);
    case 1:
        flip();
        break;
    }
    if (!game_mode) {
        int least = f_4d9aac ? 25 : 15;
        if (1.0f / game_timer.get_dt() < 10.0f && chunks_visible > least)
            chunks_visible--;
    }
    if (pause_mode) {
        pause_game();
        pause_mode = 0;
    }
    frame++;
    trace("end of handle_game()\n");
}

// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

// Two more methods of the interfaces of d3dev.h and com.h.
struct ISceneDevice {
    virtual void __stdcall m00() = 0;
    virtual void __stdcall m04() = 0;
    virtual void __stdcall m08() = 0;
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual long __stdcall BeginScene() = 0;     // +0x28
    virtual long __stdcall EndScene() = 0;       // +0x2c
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual long __stdcall WaitForVerticalBlank(unsigned long flags, void *event) = 0; // +0x58 of direct_draw
};
class RoadEngine {
public:
    // FUNCTION: SPEL 0x4454f0
    void draw(int chunk, int n);
};
// GLOBAL: SPEL 0x4e5d28
extern RoadEngine road_engine;
// GLOBAL: SPEL 0x4d9ac0
extern int wait_blank;
// GLOBAL: SPEL 0x4eabc4
extern ISceneDevice *direct_draw;
// GLOBAL: SPEL 0x4d9a90
extern int shadow_object;
// GLOBAL: SPEL 0x4d9aa4
extern int f_4d9aa4;
// FUNCTION: SPEL 0x41e850
void draw_sky();
// FUNCTION: SPEL 0x44cb70
int clear_viewport_flags(unsigned long what);
// FUNCTION: SPEL 0x4252b0
int first_visible_chunk(int behind);
// FUNCTION: SPEL 0x440990
void draw_objects(int a, int b, int c, int d);
// FUNCTION: SPEL 0x41d360
void draw_radar();
// FUNCTION: SPEL 0x41b720
void draw_object_lights();
// FUNCTION: SPEL 0x41f420
void draw_sparks();
// FUNCTION: SPEL 0x4190d0
void draw_landscape();
// FUNCTION: SPEL 0x41e3a0
void draw_skids();
// FUNCTION: SPEL 0x4203d0
void draw_clouds();
// FUNCTION: SPEL 0x431f60
void move_emitters();
// FUNCTION: SPEL 0x41aee0
void draw_finish_flag();
// FUNCTION: SPEL 0x417870
void draw_text3d();
// FUNCTION: SPEL 0x466420
void draw_font_text(int font, int x, int y, const char *text, ...);

// Draws the road, the cars and all else in 3D. The name is the game's own.
// FUNCTION: SPEL 0x425090
void render_game()
{
    if (wait_blank)
        direct_draw->WaitForVerticalBlank(4, 0);
    if (!f_4d9aac)
        draw_sky();
    clear_viewport_flags(0);
    if (!f_4d9aac) {
        material_ptr[current_material]->set_texture_index(0);
        d3_device.set_texture(0);
    }
    long result = ((ISceneDevice *)d3_device.device)->BeginScene();
    if (result)
        fatal_error(" %s(%d) : D3DError Begin Scene : %s\n", "C:\\work\\A2racII\\Game\\Gm_main.cpp", 565, d3d_error(result));
    road_engine.draw(first_visible_chunk(2), chunks_visible);
    draw_objects(first_visible_chunk(2), chunks_visible, shadow_object, 1);
    if (!race_over && f_4d9aa4 && !overlay_off && overlay_detail > 0)
        draw_radar();
    draw_object_lights();
    draw_sparks();
    draw_landscape();
    draw_skids();
    draw_clouds();
    move_emitters();
    draw_finish_flag();
    draw_text3d();
    result = ((ISceneDevice *)d3_device.device)->EndScene();
    if (result)
        fatal_error(" %s(%d) : D3DError End Scene : %s\n", "C:\\work\\A2racII\\Game\\Gm_main.cpp", 592, d3d_error(result));
    if (follow_allowed && is_key_down(123)) {
        draw_font_text(get_config_489629(), 10, 80, "frameRate: %f", 1.0f / game_timer.get_dt());
        draw_font_text(get_config_489629(), 10, 100, "vchunks: %d", chunks_visible);
    }
}
