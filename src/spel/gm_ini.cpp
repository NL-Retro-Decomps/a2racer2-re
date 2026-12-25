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
