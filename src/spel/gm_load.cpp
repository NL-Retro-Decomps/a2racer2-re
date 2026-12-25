// gm_load.cpp: loads everything for a race. The messages name gm_init.cpp; it is in a file of its own here
// for its headers. The names that are not in the messages are ours.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#define ARRAY_NO_CHECKS
#include "lib3d.h"
#include "com.h"

#define GM_INIT "C:\\work\\A2racII\\Game\\gm_init.cpp"

struct LoadDevice : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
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
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall SetTransform(int state, const Matrix *m) = 0;         // +0x68
};
class DeviceStates {
public:
    void set_shade_mode(int mode)
    {
        if (shade_mode != mode) {
            shade_mode = mode;
            long result = device->SetRenderState(9, mode);
            if (result)
                fatal_error(" %s(%d) : *SHADE MODE* error setting light state <%s>\n", D3DEV_INL, 442, d3d_error(result));
        }
    }
    void set_blending(int mode)
    {
        if (blending != mode) {
            blending = mode;
            long result = device->SetRenderState(21, mode);
            if (result)
                fatal_error(" %s(%d) : *BLENDING* error setting render state <%s>\n", D3DEV_INL, 565, d3d_error(result));
        }
    }
    void set_filtering(int linear)
    {
        long result;
        if (filtering != linear) {
            filtering = linear;
            if (linear == 0) {
                result = device->SetRenderState(17, 1);
                if (result)
                    fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 354, d3d_error(result));
                result = device->SetRenderState(18, 1);
                if (result)
                    fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 357, d3d_error(result));
            } else {
                result = device->SetRenderState(17, 2);
                if (result)
                    fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 361, d3d_error(result));
                result = device->SetRenderState(18, 2);
                if (result)
                    fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 364, d3d_error(result));
            }
        }
    }
    void set_projection(const Matrix &m)
    {
        projection = m;
        long result = device->SetTransform(3, &projection);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 89, d3d_error(result));
    }

    char pad00[0x19c];
    Matrix projection;           // +0x19c
    char pad1dc[0x80];
    LoadDevice *device;          // +0x25c
    char pad260[0x44];
    int blending;                // +0x2a4
    char pad2a8[0xc];
    int filtering;               // +0x2b4
    char pad2b8[8];
    int shade_mode;              // +0x2c0
};
struct TextureInfo {
    unsigned long handle;    // +0x00
    int surface;             // +0x04
    char pad08[0x40];
};
// GLOBAL: SPEL 0x4ea5a0
extern DeviceStates d3_device;
// GLOBAL: SPEL 0x4eaa28
extern T_ARRAY<TextureInfo> d3d_texture_list;
struct LoadColourKey {
    unsigned long low, high;
};
struct LoadSurface : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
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
    virtual void __stdcall m58() = 0;
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual long __stdcall SetColorKey(unsigned long flags, LoadColourKey *key) = 0; // +0x74
};

// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9ab0
extern int difficulty;
// GLOBAL: SPEL 0x484aa8
extern int cars_along;
// GLOBAL: SPEL 0x484aac
extern int cars_against;
// GLOBAL: SPEL 0x4d9ad4
extern int laps_done;
// GLOBAL: SPEL 0x4eabc0
extern LoadSurface *third_surface;
// GLOBAL: SPEL 0x4d9aa4
extern int f_4d9aa4;
// GLOBAL: SPEL 0x4d9a74
extern int etappe;
// GLOBAL: SPEL 0x4d9a88
extern int grid_chunk;
// GLOBAL: SPEL 0x4d9aa8
extern int collision_off;
// GLOBAL: SPEL 0x4d9e2c
extern int player_car;
// GLOBAL: SPEL 0x4dcaa4
extern int check_bonus;
// GLOBAL: SPEL 0x47fc6c
extern const float pi;
// FUNCTION: SPEL 0x420730
int get_config_4895b0();
// FUNCTION: SPEL 0x441e90
void rceng_set_f9a(int v);
// FUNCTION: SPEL 0x421b70
void load_settings();
// FUNCTION: SPEL 0x4234e0
void init_race_3d();
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *name);
// FUNCTION: SPEL 0x423910
void set_game_input();
// FUNCTION: SPEL 0x45d860
Matrix projection_matrix(float near_plane, float far_plane, float fov);
// FUNCTION: SPEL 0x41bd50
int load_anims();
// FUNCTION: SPEL 0x41c410
void progress_step();
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x418330
void load_fonts();
// FUNCTION: SPEL 0x41e740
void init_moving_sky();
// FUNCTION: SPEL 0x4164c0
void init_game_actions();
// FUNCTION: SPEL 0x428590
void init_sounds();
// FUNCTION: SPEL 0x4236d0
void load_anim_config();
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);
// FUNCTION: SPEL 0x465690
LoadSurface *create_surface(int width, int height);
// FUNCTION: SPEL 0x469a20
int blt_surf_2_surf(LoadSurface *source, LoadSurface *dest);
// FUNCTION: SPEL 0x441de0
void rceng_init(int p1, int p2, int p3, int p4, int p5);
// FUNCTION: SPEL 0x429310
void init_static_handlers();
// FUNCTION: SPEL 0x42a2b0
void init_trigger_handlers();
// FUNCTION: SPEL 0x411100
void clear_car_list();
// FUNCTION: SPEL 0x410df0
void init_car_shadow_object();
// FUNCTION: SPEL 0x41d810
void init_shadows();
// FUNCTION: SPEL 0x405bc0
void init_ai_states(int n);
// FUNCTION: SPEL 0x4025c0
void init_cop_ai_states(int n);
// FUNCTION: SPEL 0x441ea0
void rceng_load_etappe(const char *name);
// FUNCTION: SPEL 0x42a460
int find_start_chunk();
// FUNCTION: SPEL 0x441e80
void rceng_set_4e65d0(int v);
// FUNCTION: SPEL 0x417720
void init_text3d();
// FUNCTION: SPEL 0x433a00
void init_paths();
// FUNCTION: SPEL 0x431f20
void init_emitters();
// FUNCTION: SPEL 0x41b330
void init_object_lights();
// FUNCTION: SPEL 0x41cf20
void init_radar();
// FUNCTION: SPEL 0x41f300
void init_sparks();
// FUNCTION: SPEL 0x4201a0
void init_clouds();
// FUNCTION: SPEL 0x41aea0
void init_anim_tick();
// FUNCTION: SPEL 0x41e130
void init_skids();
// FUNCTION: SPEL 0x418da0
void init_background();
// FUNCTION: SPEL 0x410b60
void init_game_cars();
// FUNCTION: SPEL 0x421770
void set_timer(int timer, int ms, int a);
// FUNCTION: SPEL 0x410b00
float car_top_speed(int car);
// FUNCTION: SPEL 0x413ed0
void init_all_cameras();
// FUNCTION: SPEL 0x42b060
void load_special_textures();

// Parts of init_game by the log's texts; the compiler takes them in (LIKELY: set_game_render_states tells its
// name twice, and only there the device's functions are called out of line).
inline void set_game_display()
{
    switch (get_config_4895b0()) {
    case 0:
        display_size = 0;
        lores = 1;
        f_4d9aac = 0;
        break;
    case 1:
        display_size = 1;
        lores = 1;
        f_4d9aac = 0;
        break;
    case 2:
    case 3:
        display_size = 1;
        lores = 0;
        f_4d9aac = 1;
        break;
    case 5:
        display_size = 0;
        lores = 0;
        f_4d9aac = 0;
        break;
    default:
        fatal_error("(set_game_display) %s(%d) : Invalid resolution GAME supports only 320x200 OR 640x480", GM_INIT, 568);
    }
}

inline void set_game_render_states()
{
    trace("set_game_render_states\n");
    if (f_4d9aac)
        d3_device.set_blending(2);
    else
        d3_device.set_blending(7);
    open_ini("game.ini");
    if (read_ini_value_setting("OPTIONS", "FILTER") == 2) {
        if (f_4d9aac)
            d3_device.set_filtering(2);
    } else
        d3_device.set_filtering(0);
    if (f_4d9aac)
        d3_device.set_shade_mode(2);
}

inline void init_color_key_bufferscreen()
{
    LoadColourKey key;
    key.low = 0;
    key.high = 0;
    long result = third_surface->SetColorKey(8, &key);
    if (result)
        fatal_error("Error setting color key %s!", dd_error(result));
}

inline void check_texture_copy()
{
    int texture;
    switch (display_size) {
    case 0:
        texture = get_texture("LORADAR.PCX");
        break;
    case 1:
        texture = get_texture("HIRADAR.PCX");
        break;
    }
    LoadSurface *test = create_surface(16, 16);
    if (!blt_surf_2_surf(test, (LoadSurface *)d3d_texture_list[texture].surface))
        f_4d9aa4 = 0;
    test->Release();
}

inline void rceng_init_engine()
{
    int t0 = get_texture(tracks[etappe].pictures[0]);
    int t1 = get_texture(tracks[etappe].pictures[1]);
    int t3 = get_texture(tracks[etappe].pictures[3]);
    int t2 = get_texture(tracks[etappe].pictures[2]);
    rceng_init(2500, t0, t1, t3, t2);
}

inline void init_etappe_timer()
{
    int lengths[7] = {0, 142, 0, 110, 0, 142, 0};
    set_timer(0, tracks[etappe].seconds * 1000, 0);
    float speed = car_top_speed(player_car);
    int distance = (int)(lengths[etappe] * 10.0f);
    int seconds;
    if (!difficulty)
        seconds = (int)(distance / (speed * 0.4f));
    else
        seconds = (int)(distance / (speed * 0.65f));
    check_bonus = seconds * 1000;
    set_timer(11, check_bonus, 1);
}

// Loads everything for a race. The name is the game's own.
// FUNCTION: SPEL 0x423d20
void init_game()
{
    trace("==== Entry init_game ====\n");
    trace("set_game_display ( )\n");
    set_game_display();
    rceng_set_f9a(f_4d9aac);
    trace("ini_load_all ( )\n");
    load_settings();
    trace("init_3d_library ( )\n");
    init_race_3d();
    if (difficulty) {
        cars_along = 10;
        cars_against = 14;
    } else {
        cars_along = 5;
        cars_against = 7;
    }
    trace("set_game_render_states ( )\n");
    set_game_render_states();
    trace("set_game_input ( )\n");
    set_game_input();
    d3_device.set_projection(projection_matrix(10.0f, 12500.0f, pi * 0.45f));
    trace("init_game_info()\n");
    laps_done = 0;
    trace("init_2d_graphics ( )\n");
    load_anims();
    progress_step();
    trace("init_color_key_bufferscreen()\n");
    init_color_key_bufferscreen();
    trace("init_ascii_fonts()\n");
    load_fonts();
    trace("init_moving_sky( )\n");
    init_moving_sky();
    trace("init_game_actions()\n");
    init_game_actions();
    trace("init_sndfx_engine()\n");
    init_sounds();
    progress_step();
    trace("init_3d_anim_config ( )\n");
    load_anim_config();
    trace("check_texture_copy ( )\n");
    check_texture_copy();
    trace("rceng_init_engine ( )\n");
    rceng_init_engine();
    progress_step();
    trace("init_track_object_types()\n");
    init_static_handlers();
    trace("init_all_triggers()\n");
    init_trigger_handlers();
    trace("clear_car_list ( )\n");
    clear_car_list();
    trace("init_car_shadow_object ( )\n");
    init_car_shadow_object();
    init_shadows();
    trace("init_ai_states(  )\n");
    init_ai_states(50);
    trace("init_cop_ai_states( )\n");
    init_cop_ai_states(40);
    trace("rceng_load_etappe ( )\n");
    rceng_load_etappe(tracks[etappe].map);
    if (!grid_chunk)
        grid_chunk = find_start_chunk();
    if (!collision_off)
        rceng_set_4e65d0(1);
    else
        rceng_set_4e65d0(0);
    trace("init_3dfont()\n");
    init_text3d();
    trace("init_3d_paths()\n");
    init_paths();
    trace("init_particle_emitters()\n");
    init_emitters();
    trace("init_object_lights()\n");
    init_object_lights();
    if (f_4d9aa4) {
        trace("init_radar()\n");
        init_radar();
    }
    trace("init_sparks()\n");
    init_sparks();
    trace("init_clouds()\n");
    init_clouds();
    trace("init_finish_flag()\n");
    init_anim_tick();
    trace("init_skidmarks()\n");
    init_skids();
    progress_step();
    trace("init_bkg ()\n");
    init_background();
    trace("init_game_cars ( )\n");
    init_game_cars();
    trace("init_etappe_timer()\n");
    init_etappe_timer();
    progress_step();
    trace("init_game_cameras ( )\n");
    init_all_cameras();
    trace("init_all_config_textures\n");
    load_special_textures();
}
