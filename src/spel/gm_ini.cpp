// gm_ini.cpp: the settings in RASER.INI. The file is named by its __FILE__, load_music_info by its
// message.
#include <stdio.h>
#include <string.h>

void fatal_error(const char *fmt, ...);
void trace(const char *fmt, ...);

// GLOBAL: SPEL 0x4d9950
extern int music_count;
// GLOBAL: SPEL 0x4d9954
extern char music_files[20][14];
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *name);
// FUNCTION: SPEL 0x46ab10
int read_ini_string_setting(const char *section, const char *key, char *out, int size);

// FUNCTION: SPEL 0x422b20
void load_music_info()
{
    char key[2];
    char name[50];
    trace("load_music_info\n");
    open_ini("RASER.INI");
    music_count = read_ini_value_setting("MUSIC", "COUNT");
    if (music_count <= 0 || music_count > 20)
        fatal_error("(load_music_info) %s(%d) : Invalid nmb of musics %d", "C:\\work\\A2racII\\Game\\Gm_ini.cpp", 712, music_count);
    for (int i = 0; i < music_count; i++) {
        sprintf(key, "%d", i);
        read_ini_string_setting("MUSIC", key, name, 13);
        if (strlen(name) == 0)
            fatal_error("(load_music_info) %s(%d) : No valid ini settings for music %d", "C:\\work\\A2racII\\Game\\Gm_ini.cpp", 728, i);
        sprintf(music_files[i], "%s.wav", name);
    }
}

// The GFX OPTIONS of GAME.INI.
// GLOBAL: SPEL 0x4d9ae0
extern int clouds_on;
// GLOBAL: SPEL 0x4d9ae4
extern int finish_flag_on;
// GLOBAL: SPEL 0x4d9ae8
extern int skidmarks_on;
// GLOBAL: SPEL 0x4d9aec
extern int skidmarks_fade;
// GLOBAL: SPEL 0x4d9af4
extern int particles_on;
// GLOBAL: SPEL 0x4d9af8
extern int particle_rain_on;
// GLOBAL: SPEL 0x4d9afc
extern int overlay_off;
// GLOBAL: SPEL 0x4d9b00
extern int overlay_detail;
// GLOBAL: SPEL 0x4d9b0c
extern int object_lights_on;
// GLOBAL: SPEL 0x4d9b14
extern int gamma_on;
// GLOBAL: SPEL 0x4d9b18
extern int f_4d9b18;

// It stands above load_settings, which calls it and does not take it in.
#pragma auto_inline(off)
// FUNCTION: SPEL 0x421fd0
void load_gfx_options()
{
    open_ini("GAME.INI");
    clouds_on = read_ini_value_setting("GFX OPTIONS", "clouds");
    finish_flag_on = read_ini_value_setting("GFX OPTIONS", "finish_flag");
    skidmarks_on = read_ini_value_setting("GFX OPTIONS", "skidmarks");
    skidmarks_fade = read_ini_value_setting("GFX OPTIONS", "fade_skmarks");
    particles_on = read_ini_value_setting("GFX OPTIONS", "particles");
    particle_rain_on = read_ini_value_setting("GFX OPTIONS", "part_rain");
    overlay_off = read_ini_value_setting("GFX OPTIONS", "disable_overlay");
    overlay_detail = read_ini_value_setting("GFX OPTIONS", "overlay_detail");
    object_lights_on = read_ini_value_setting("GFX OPTIONS", "object_lights");
    gamma_on = read_ini_value_setting("GFX OPTIONS", "gamma");
    f_4d9b18 = read_ini_value_setting("GFX OPTIONS", "alpha_blending");
}
#pragma auto_inline(on)

#define GM_INI "C:\\work\\A2racII\\Game\\Gm_ini.cpp"
// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4d9a74
extern int etappe;
// GLOBAL: SPEL 0x4d9e54
extern int f_4d9e54;
// The lap record and the race record, 0xfffffff when there is none.
// GLOBAL: SPEL 0x4d9ac8
extern int best_lap;
// GLOBAL: SPEL 0x4d9acc
extern int best_race;
// GLOBAL: SPEL 0x4dc9f0
extern int best_checks[10];
// GLOBAL: SPEL 0x48c88c
extern int last_time_checks;
// The pictures that are shown while a stage loads.
// GLOBAL: SPEL 0x4aa9b0
extern char wait_names[9][13];
// FUNCTION: SPEL 0x46aa70
void write_ini_value_setting(const char *section, const char *name, int value);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *to, const char *fmt, ...);

// FUNCTION: SPEL 0x4220e0
void load_wait_names()
{
    const char *sections[2] = {"wait_lo", "wait_hi"};
    char key[12];
    char name[256];
    open_ini("RASER.INI");
    if (display_size != 0 && display_size != 1)
        fatal_error("%s (%d) Unknown resolution! \n Resolution was %d", GM_INI, 142, display_size);
    for (int i = 0; i < 9; i++) {
        sprintf(key, "%d", i);
        read_ini_string_setting(sections[!lores], key, name, 199);
        if (strlen(name) == 0)
            fatal_error("%s (%d) No fname found for PCX! \n Etappe:%d Resolution: %d", GM_INI, 155, i, display_size);
        if ((int)strlen(name) >= 13)
            fatal_error("%s (%d) Filename too long in ini-file! Length: %d", GM_INI, 160, strlen(name));
        strcpy(wait_names[i], name);
    }
}

// FUNCTION: SPEL 0x422220
void load_records()
{
    char key[64];
    open_ini("GAME.INI");
    wsprintfA(key, "LAP_RECORD_E%d", etappe);
    best_lap = read_ini_value_setting("BEST TIMES", key);
    if (best_lap == 0)
        best_lap = 0xfffffff;
    wsprintfA(key, "RACE_RECORD_E%d", etappe);
    best_race = read_ini_value_setting("BEST TIMES", key);
    if (best_race == 0)
        best_race = 0xfffffff;
    sprintf(key, "TIME_CHECK_COUNT_E%d", etappe);
    int count = read_ini_value_setting("BEST TIMES", key);
    if (count < 0 || count >= 10)
        fatal_error("%s (%d) Incorrect nr of time checks! Time checks: %d", GM_INI, 223, count);
    for (int i = 0; i < count; i++) {
        wsprintfA(key, "TIME_CHECK_E%d_C%d", etappe, i);
        best_checks[i] = read_ini_value_setting("BEST TIMES", key);
        if (best_checks[i] == 0)
            fatal_error("%s (%d) Value not found for checkpoint! Track: %d, Checkpoint: %d", GM_INI, 234, etappe, i);
    }
}

// FUNCTION: SPEL 0x422c10
void save_records()
{
    char key[64];
    if (f_4d9e54) {
        open_ini("GAME.INI");
        wsprintfA(key, "LAP_RECORD_E%d", etappe);
        write_ini_value_setting("BEST TIMES", key, best_lap);
        wsprintfA(key, "RACE_RECORD_E%d", etappe);
        write_ini_value_setting("BEST TIMES", key, best_race);
        if (last_time_checks < 0 || last_time_checks >= 10)
            last_time_checks = 0;
        sprintf(key, "TIME_CHECK_COUNT_E%d", etappe);
        write_ini_value_setting("BEST TIMES", key, last_time_checks);
        for (int i = 0; i < last_time_checks; i++) {
            wsprintfA(key, "TIME_CHECK_E%d_C%d", etappe, i);
            write_ini_value_setting("BEST TIMES", key, best_checks[i]);
        }
    }
}

struct RacerSlot {
    int car;                 // +0x00
    int time;                // +0x04
    int position;            // +0x08
    int object;              // +0x0c
    int finished;            // +0x10
    int f14;                 // +0x14
    float values[8];         // +0x18 GAME.INI writes them as VAL%d
    int parts[8];            // +0x38 GAME.INI writes them as DAM%d
};
// GLOBAL: SPEL 0x485b20
extern RacerSlot racer_slots[3];
// FUNCTION: SPEL 0x4114a0
void rank_racers();
// FUNCTION: SPEL 0x415990
int sequence_none();
// FUNCTION: SPEL 0x46aa30
void write_ini_string_setting(const char *section, const char *key, const char *value);

// FUNCTION: SPEL 0x422d40
void save_racers()
{
    char key[32];
    char value[100];
    open_ini("GAME.INI");
    if (f_4d9e54) {
        rank_racers();
        sequence_none();
        for (int i = 0; i < 3; i++) {
            sprintf(key, "%d", i);
            sprintf(value, "%d,%d,%d", racer_slots[i].car, racer_slots[i].position, racer_slots[i].time);
            write_ini_string_setting("RACERS", key, value);
            sprintf(key, "DAM%d", i);
            sprintf(value, "%d,%d,%d,%d,%d,%d,%d,%d", racer_slots[i].parts[0], racer_slots[i].parts[1], racer_slots[i].parts[2], racer_slots[i].parts[3],
                racer_slots[i].parts[4], racer_slots[i].parts[5], racer_slots[i].parts[6], racer_slots[i].parts[7]);
            write_ini_string_setting("RACERS", key, value);
            sprintf(key, "VAL%d", i);
            sprintf(value, "%f,%f,%f,%f,%f,%f,%f,%f", racer_slots[i].values[0], racer_slots[i].values[1], racer_slots[i].values[2], racer_slots[i].values[3],
                racer_slots[i].values[4], racer_slots[i].values[5], racer_slots[i].values[6], racer_slots[i].values[7]);
            write_ini_string_setting("RACERS", key, value);
        }
    }
}

// GLOBAL: SPEL 0x4d9e5c
extern int race_time;
// GLOBAL: SPEL 0x4d9e60
extern int player_position;
// The damage of the player's car: the meshes of its parts and a value for each.
// GLOBAL: SPEL 0x4d9e94
extern int player_parts[8];
// GLOBAL: SPEL 0x4d9e74
extern float player_part_values[8];
// FUNCTION: SPEL 0x428140
int get_score();
// FUNCTION: SPEL 0x4281b0
int get_damage();

// FUNCTION: SPEL 0x422ec0
void write_player_info()
{
    char key[32];
    char value[1024];
    trace("Entry write_player_info\n");
    open_ini("GAME.INI");
    write_ini_value_setting("PLAYER", "finished", f_4d9e54);
    if (f_4d9e54) {
        write_ini_value_setting("PLAYER", "money", get_score());
        write_ini_value_setting("PLAYER", "damage", get_damage());
        write_ini_value_setting("PLAYER", "tracktime", race_time);
        write_ini_value_setting("PLAYER", "position", player_position);
        sprintf(key, "DAMAGE_MESH");
        sprintf(value, "%d,%d,%d,%d,%d,%d,%d,%d", player_parts[0], player_parts[1], player_parts[2], player_parts[3],
            player_parts[4], player_parts[5], player_parts[6], player_parts[7]);
        write_ini_string_setting("PLAYER", key, value);
        sprintf(key, "DAMAGE_VALUE");
        sprintf(value, "%f,%f,%f,%f,%f,%f,%f,%f", player_part_values[0], player_part_values[1], player_part_values[2], player_part_values[3],
            player_part_values[4], player_part_values[5], player_part_values[6], player_part_values[7]);
        write_ini_string_setting("PLAYER", key, value);
    }
}

// FUNCTION: SPEL 0x46ab60
int get_ini_arguments_online(const char *line, const char *separators);
// FUNCTION: SPEL 0x46acc0
int get_ini_argument_value(int index);

// The other racers as the menu left them: car, position and time, and the damage.
// FUNCTION: SPEL 0x422360
void load_racer_info()
{
    char key[32];
    char line[200];
    open_ini("GAME.INI");
    int count = read_ini_value_setting("RACERS", "COUNT");
    if (count != 3)
        fatal_error("(load_racer_info) %s(%d) : Invalid nmb of racers %d (3)", GM_INI, 337, count);
    for (int i = 0; i < count; i++) {
        sprintf(key, "%d", i);
        read_ini_string_setting("RACERS", key, line, 199);
        if (strlen(line) == 0)
            fatal_error("(load_racer_info) %s(%d) : No valid ini settings for racer %d", GM_INI, 351, i);
        if (get_ini_arguments_online(line, 0) != 3)
            fatal_error("(load_racer_info) %s(%d) : Invalid number of arguments for racer %d", GM_INI, 360, i);
        racer_slots[i].car = get_ini_argument_value(0);
        racer_slots[i].position = get_ini_argument_value(1);
        racer_slots[i].time = get_ini_argument_value(2);
        sprintf(key, "DAM%d", i);
        read_ini_string_setting("RACERS", key, line, 199);
        if (strlen(line) == 0)
            fatal_error("(load_racer_info) %s(%d) : No valid ini settings for racer %d", GM_INI, 372, i);
        if (get_ini_arguments_online(line, 0) != 8)
            fatal_error("(load_racer_info) %s(%d) : Invalid number of arguments for racer %d", GM_INI, 379, i);
        for (int j = 0; j < 8; j++)
            racer_slots[i].parts[j] = get_ini_argument_value(j);
        sprintf(key, "VAL%d", i);
        read_ini_string_setting("RACERS", key, line, 199);
        if (strlen(line) == 0)
            fatal_error("(load_racer_info) %s(%d) : No valid ini settings for racer %d", GM_INI, 394, i);
        if (get_ini_arguments_online(line, 0) != 8)
            fatal_error("(load_racer_info) %s(%d) : Invalid number of arguments for racer %d", GM_INI, 401, i);
        for (j = 0; j < 8; j++)
            racer_slots[i].values[j] = (float)get_ini_argument_value(j);
    }
}

// A row of the track table, 137 bytes; spel.h has the same one with fewer names.
#pragma pack(push, 1)
struct TrackInfo {
    int city;                // +0x00
    char map[14];            // +0x04 LIKELY
    char pictures[6][14];    // +0x12 the fifth and the sixth are the sky's
    char name[30];           // +0x66 LIKELY
    char f84;                // +0x84
    int f85;                 // +0x85
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4d8e98
extern int map_count;
// GLOBAL: SPEL 0x4d8e9c
extern TrackInfo tracks[20];
// FUNCTION: SPEL 0x46ad10
void get_ini_argument_string(int index, char *out, int size);

// FUNCTION: SPEL 0x4225d0
void load_track_info()
{
    char key[4];
    char line[200];
    trace("load_track_info\n");
    open_ini("RASER.INI");
    map_count = read_ini_value_setting("MAPS", "COUNT");
    if (map_count <= 0 || map_count > 20)
        fatal_error("(load_track_info) %s(%d) : Invalid nmb of tracks %d", GM_INI, 519, map_count);
    for (int i = 0; i < map_count; i++) {
        sprintf(key, "%d", i);
        read_ini_string_setting("MAPS", key, line, 199);
        if (strlen(line) == 0)
            fatal_error("(load_track_info) %s(%d) : No valid ini settings for track %d", GM_INI, 533, i);
        if (get_ini_arguments_online(line, 0) != 11)
            fatal_error("(load_track_info) %s(%d) : Invalid number of arguments for track %d", GM_INI, 542, i);
        tracks[i].city = get_ini_argument_value(0);
        get_ini_argument_string(1, line, 13);
        strcpy(tracks[i].map, _strupr(line));
        get_ini_argument_string(2, line, 13);
        sprintf(tracks[i].pictures[0], "%s.pcx", _strupr(line));
        get_ini_argument_string(3, line, 13);
        sprintf(tracks[i].pictures[1], "%s.pcx", _strupr(line));
        get_ini_argument_string(4, line, 13);
        sprintf(tracks[i].pictures[2], "%s.pcx", _strupr(line));
        get_ini_argument_string(5, line, 13);
        sprintf(tracks[i].pictures[3], "%s.pcx", _strupr(line));
        get_ini_argument_string(6, line, 13);
        sprintf(tracks[i].pictures[4], "%s.pcx", _strupr(line));
        get_ini_argument_string(7, line, 13);
        sprintf(tracks[i].pictures[5], "%s.pcx", _strupr(line));
        get_ini_argument_string(8, line, 30);
        strcpy(tracks[i].name, _strupr(line));
        tracks[i].f84 = get_ini_argument_value(9);
        tracks[i].f85 = get_ini_argument_value(10);
    }
}

// GLOBAL: SPEL 0x4d9e2c
extern int player_car;
// GLOBAL: SPEL 0x4d9e0c
extern int f_4d9e0c;
// FUNCTION: SPEL 0x4281c0
void set_damage(int n);
// FUNCTION: SPEL 0x428150
void set_score(int n);

// The player as the menu left him: the car, the money, the race position and the damage. The name is
// the game's own.
// FUNCTION: SPEL 0x4228b0
void load_player_info()
{
    char key[32];
    char line[200];
    trace("Entry load_player_info\n");
    open_ini("GAME.INI");
    set_score(read_ini_value_setting("PLAYER", "money"));
    trace("set_game_playercar\n");
    player_car = read_ini_value_setting("PLAYER", "CAR");
    if (player_car < 0 || player_car > 7)
        fatal_error("(set_player_info) %s(%d) : Invalid car %d", GM_INI, 609, player_car);
    f_4d9e0c = read_ini_value_setting("PLAYER", "copland");
    player_position = read_ini_value_setting("PLAYER", "position");
    set_damage(read_ini_value_setting("PLAYER", "DAMAGE"));
    sprintf(key, "DAMAGE_MESH");
    read_ini_string_setting("PLAYER", key, line, 199);
    trace("Buffer read: %s.\n", line);
    if (strlen(line) == 0)
        fatal_error("(load_player_info) %s(%d) : No valid ini settings for damage", GM_INI, 633);
    if (get_ini_arguments_online(line, 0) != 8)
        fatal_error("(load_player_info) %s(%d) : Invalid number of arguments for player damage", GM_INI, 640);
    for (int i = 0; i < 8; i++) {
        player_parts[i] = get_ini_argument_value(i);
        trace("Region %d: value %d.\n", i, get_ini_argument_value(i));
    }
    sprintf(key, "DAMAGE_VALUE");
    read_ini_string_setting("PLAYER", key, line, 199);
    trace("Buffer read: %s.\n", line);
    if (strlen(line) == 0)
        fatal_error("(load_player_info) %s(%d) : No valid ini settings for damage", GM_INI, 654);
    if (get_ini_arguments_online(line, 0) != 8)
        fatal_error("(load_player_info) %s(%d) : Invalid number of arguments for player damage", GM_INI, 661);
    for (i = 0; i < 8; i++) {
        player_part_values[i] = (float)get_ini_argument_value(i);
        trace("Region %d: value %f.\n", i, get_ini_argument_value(i));
    }
}

// GLOBAL: SPEL 0x4d9ac4
extern int reversed;
// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// GLOBAL: SPEL 0x4d9a84
extern int f_4d9a84;
// GLOBAL: SPEL 0x4d9a88
extern int grid_chunk;
// GLOBAL: SPEL 0x4d9a8c
extern int chunks_visible;
// GLOBAL: SPEL 0x4d9a94
extern int sound_3d;
// GLOBAL: SPEL 0x4d9a98
extern int fuel_price;
// GLOBAL: SPEL 0x4d9aa4
extern int f_4d9aa4;
// GLOBAL: SPEL 0x4d9aa8
extern int collision_off;
// GLOBAL: SPEL 0x4d9ec0
extern int motor_upgrade;
// GLOBAL: SPEL 0x4d9ec4
extern int tyre_upgrade;
// GLOBAL: SPEL 0x4d9ec8
extern int has_turbo;
// GLOBAL: SPEL 0x4d9ecc
extern int abs_upgrade;
// GLOBAL: SPEL 0x4d9ed0
extern int gearbox_upgrade;
// GLOBAL: SPEL 0x4d9ed4
extern int injection_upgrade;
// GLOBAL: SPEL 0x4d9ab0
extern int difficulty;
// GLOBAL: SPEL 0x4d9abc
extern int weather;
// GLOBAL: SPEL 0x4d9ac0
extern int wait_blank;
// GLOBAL: SPEL 0x4d9adc
extern int texture_filter;
// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// GLOBAL: SPEL 0x4d9af0
extern int f_4d9af0;
// GLOBAL: SPEL 0x4d9b10
extern int ai_model;
// GLOBAL: SPEL 0x4d9b1c
extern int difficulty_modifier;
// GLOBAL: SPEL 0x4d9b20
extern int f_4d9b20;
// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;

// Reads all the settings of a race. The name is ours.
// FUNCTION: SPEL 0x421b70
void load_settings()
{
    load_track_info();
    load_player_info();
    trace("set_game_etappe\n");
    open_ini("GAME.INI");
    etappe = read_ini_value_setting("ETAPPE", "ETAPPE");
    if (etappe < 0 || etappe > map_count)
        fatal_error("(load_etappe_info) %s(%d) : Invalid etappe %d", GM_INI, 687, etappe);
    reversed = read_ini_value_setting("ETAPPE", "DIRECTION");
    load_music_info();
    trace("set_game_background_onoff\n");
    open_ini("GAME.INI");
    no_sky = read_ini_value_setting("OPTIONS", "BACKGROUND");
    trace("set_resize_texture_onoff\n");
    open_ini("GAME.INI");
    f_4d9a84 = read_ini_value_setting("OPTIONS", "RESIZETEXTURE");
    trace("set_starting_chunk\n");
    open_ini("GAME.INI");
    grid_chunk = read_ini_value_setting("OPTIONS", "STARTCHUNK");
    trace("set_visible_chunks\n");
    open_ini("GAME.INI");
    chunks_visible = read_ini_value_setting("OPTIONS", "VISIBLECHUNKS");
    if (chunks_visible < 10)
        chunks_visible = 10;
    if (chunks_visible > 50)
        chunks_visible = 50;
    trace("set_3dsound_onoff\n");
    open_ini("GAME.INI");
    sound_3d = read_ini_value_setting("OPTIONS", "3DSOUND");
    trace("set_benzine_prijs\n");
    open_ini("GAME.INI");
    fuel_price = read_ini_value_setting("OPTIONS", "BENZINEPRIJS");
    load_racer_info();
    open_ini("GAME.INI");
    f_4d9aa4 = read_ini_value_setting("OPTIONS", "texturecopy");
    open_ini("GAME.INI");
    collision_off = read_ini_value_setting("OPTIONS", "collisionoff");
    open_ini("GAME.INI");
    motor_upgrade = read_ini_value_setting("PLAYER", "motor");
    tyre_upgrade = read_ini_value_setting("PLAYER", "banden");
    has_turbo = read_ini_value_setting("PLAYER", "turbo");
    abs_upgrade = read_ini_value_setting("PLAYER", "abs");
    gearbox_upgrade = read_ini_value_setting("PLAYER", "versnellingsbak");
    injection_upgrade = read_ini_value_setting("PLAYER", "injectie");
    open_ini("GAME.INI");
    difficulty = read_ini_value_setting("OPTIONS", "difficulty");
    open_ini("GAME.INI");
    weather = read_ini_value_setting("OPTIONS", "FOG");
    open_ini("GAME.INI");
    wait_blank = read_ini_value_setting("OPTIONS", "WAITVBL");
    open_ini("GAME.INI");
    texture_filter = read_ini_value_setting("OPTIONS", "filter");
    load_records();
    open_ini("GAME.INI");
    nr_laps = read_ini_value_setting("OPTIONS", "NRLAPS");
    if (nr_laps < 1 || nr_laps > 999)
        fatal_error("%s (%d) Incorrect value for nr of laps!\nValue %d", GM_INI, 178, nr_laps);
    if (!tracks[etappe].city)
        nr_laps = 1;
    load_wait_names();
    load_gfx_options();
    open_ini("GAME.INI");
    f_4d9af0 = read_ini_value_setting("OPTIONS", "stuur_model");
    open_ini("GAME.INI");
    ai_model = read_ini_value_setting("OPTIONS", "ai_model");
    open_ini("GAME.INI");
    difficulty_modifier = read_ini_value_setting("OPTIONS", "dif_mod");
    open_ini("GAME.INI");
    f_4d9b20 = read_ini_value_setting("OPTIONS", "demo");
    open_ini("raser.ini");
    follow_allowed = read_ini_value_setting("helpdesk", "tweak_mode");
}
