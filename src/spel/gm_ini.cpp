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
