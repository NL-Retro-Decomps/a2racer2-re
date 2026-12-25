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

// FUNCTION: SPEL 0x47d580
char *_getcwd(char *to, int size);
// GLOBAL: SPEL 0x4efc5c
extern int ini_file_set;

// FUNCTION: SPEL 0x46a960
void set_ini_filename(const char *name)
{
    if (strlen(name) == 0 || strlen(name) > 15)
        fatal_error("(set_ini_filename) %s(%d) : filename has incorrect lenght.", "C:\\work\\winlib\\Inifile.cpp", 64);
    _getcwd(ini_filename, 280);
    if (ini_filename[strlen(ini_filename) - 1] != '\\')
        strcat(ini_filename, "\\");
    strcat(ini_filename, name);
    ini_file_set = 1;
}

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

// Splits a line at each of the separators (",=:" and more when none are given). The name is in the
// messages.
// FUNCTION: SPEL 0x46ab60
int get_ini_arguments_online(const char *line, const char *separators)
{
    char one[2] = " ";
    int n = 0;
    int i = 0;
    char usual[] = ",=:";
    char text[200];
    if (!separators)
        separators = usual;
    while (*line) {
        one[0] = *line;
        one[1] = 0;
        if (strstr(separators, one)) {
            text[i] = 0;
            strcpy(ini_arguments[n].text, text);
            line++;
            n++;
            if (n > 100)
                fatal_error("(get_ini_arguments_online) %s(%d) : to many arguments on a line (max. %d).", "C:\\work\\winlib\\Inifile.cpp", 231, 100);
            i = 0;
        } else {
            text[i] = *line;
            line++;
            i++;
            if (i > 198)
                fatal_error("(get_ini_arguments_online) %s(%d) : the lenght of an argument is to big (max. %d).", "C:\\work\\winlib\\Inifile.cpp", 245, 198);
        }
    }
    text[i] = 0;
    strcpy(ini_arguments[n].text, text);
    n++;
    ini_argument_count = n;
    return n;
}
