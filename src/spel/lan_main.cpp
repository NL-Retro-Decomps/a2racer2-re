// lan_main.cpp: the game's texts in one language. The file is named by its __FILE__.
#include <string.h>

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x4dcc58
extern int text_count;

// The names are ours.
// FUNCTION: SPEL 0x431d30
int check_text(int index)
{
    if (index < 0 || index >= text_count)
        fatal_error("%s (%d) Text index incorrect! \nIndex :%d, texts read: %d", "C:\\work\\A2racII\\Game\\lan_main.cpp", 42, index, text_count);
    return index;
}

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *to, const char *fmt, ...);
// FUNCTION: SPEL 0x46a960
void set_ini_filename(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *key);
// FUNCTION: SPEL 0x46ab10
int read_ini_string_setting(const char *section, const char *key, char *out, int size);
// The language: 0 Dutch, 1 English, 2 German.
// GLOBAL: SPEL 0x4dcc54
extern int language;
// GLOBAL: SPEL 0x4dcc50
extern int texts_read;
// GLOBAL: SPEL 0x4dcc5c
extern char game_texts[][256];
#define LAN_MAIN "C:\\work\\A2racII\\Game\\lan_main.cpp"

// Reads the texts of the language that LANGUAGE.INI gives.
// FUNCTION: SPEL 0x431d60
void read_texts()
{
    char key[20];
    char section[64];
    char text[256];
    int count;
    set_ini_filename("LANGUAGE.INI");
    language = read_ini_value_setting("SETTINGS", "language");
    switch (language) {
    default:
        fatal_error("%s (%d) Illegal language set in language.ini \n Setting was: %d", LAN_MAIN, 84, language);
        break;
    case 2:
        strcpy(section, "DUITS");
        break;
    case 1:
        strcpy(section, "ENGELS");
        break;
    case 0:
        strcpy(section, "NEDERLANDS");
        break;
    }
    count = read_ini_value_setting("SETTINGS", "text_count");
    if (count < 0 || count > 56)
        fatal_error("%s (%d) Illegal value for nr. of texts! Value was: %d", LAN_MAIN, 93, count);
    text_count = count;
    for (int i = 0; i < count; i++) {
        wsprintfA(key, "%d", i);
        read_ini_string_setting(section, key, text, 255);
        if (strlen(text) == 0)
            fatal_error("%s (%d) Couldn't find text for index %d, language: %s", LAN_MAIN, 109, i, section);
        strcpy(game_texts[check_text(i)], text);
    }
    texts_read = 1;
}
