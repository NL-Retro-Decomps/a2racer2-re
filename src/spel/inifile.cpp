// inifile.cpp: the settings in Game.ini and the ones on the command line.
// The file is named by its __FILE__, "C:\work\winlib\Inifile.cpp". The function names are
// the game's own, from its messages; the globals' are ours.
void fatal_error(const char *fmt, ...);

#include <stdlib.h>
#include <string.h>

// KERNEL32's, through the import table.
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char *section, const char *key, const char *value, const char *file);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char *section, const char *key, int value, const char *file);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char *section, const char *key, const char *value, char *out, unsigned long size, const char *file);

struct IniArgument {
    char text[200];
};

// GLOBAL: SPEL 0x4d8d50
extern char ini_default[];
// GLOBAL: SPEL 0x4ead10
extern IniArgument ini_arguments[];
// GLOBAL: SPEL 0x4efb30
extern char ini_filename[];
// GLOBAL: SPEL 0x4efc5c
extern int ini_file_set;
// GLOBAL: SPEL 0x4efc60
extern int ini_argument_count;

// FUNCTION: SPEL 0x46aa30
void write_ini_string_setting(const char *section, const char *key, const char *value)
{
    if (!ini_file_set)
        fatal_error("(write_ini_string_setting) %s(%d) : No ini file set, use set_ini_filename .", "C:\\work\\winlib\\Inifile.cpp", 116);
    WritePrivateProfileStringA(section, key, value, ini_filename);
}

// FUNCTION: SPEL 0x46aa70
void write_ini_value_setting(const char *section, const char *key, int value)
{
    char text[36];
    if (!ini_file_set)
        fatal_error("(write_ini_value_setting) %s(%d) : No ini file set, use set_ini_filename .", "C:\\work\\winlib\\Inifile.cpp", 140);
    _itoa(value, text, 10);
    WritePrivateProfileStringA(section, key, text, ini_filename);
}

// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *key)
{
    if (!ini_file_set)
        fatal_error("(read_ini_value_setting) %s(%d) : No ini file set, use set_ini_filename .", "C:\\work\\winlib\\Inifile.cpp", 164);
    return GetPrivateProfileIntA(section, key, 0, ini_filename);
}

// FUNCTION: SPEL 0x46ab10
int read_ini_string_setting(const char *section, const char *key, char *out, int size)
{
    if (!ini_file_set)
        fatal_error("(read_ini_string_setting) %s(%d) : No ini file set, use set_ini_filename .", "C:\\work\\winlib\\Inifile.cpp", 186);
    return GetPrivateProfileStringA(section, key, ini_default, out, size, ini_filename);
}

// The check lets the count itself through, one past the last argument.
// FUNCTION: SPEL 0x46acc0
int get_ini_argument_value(int index)
{
    if (index < 0 || index > ini_argument_count)
        fatal_error("(get_ini_argument_value) %s(%d) : index is invalid (%d) (max.%d).", "C:\\work\\winlib\\Inifile.cpp", 271, index, ini_argument_count);
    return atoi(ini_arguments[index].text);
}

// The name is ours: the message is 0x46acc0's.
// FUNCTION: SPEL 0x46ad10
void get_ini_argument_string(int index, char *out, int size)
{
    if (index < 0 || index > ini_argument_count)
        fatal_error("(get_ini_argument_value) %s(%d) : index is invalid (%d) (max.%d).", "C:\\work\\winlib\\Inifile.cpp", 291, index, ini_argument_count);
    strncpy(out, ini_arguments[index].text, size);
}
