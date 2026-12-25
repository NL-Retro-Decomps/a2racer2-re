// str.h: the 3D library's string, "c:\visual~1\dplib\str.h" by the __FILE__ of its check. The
// names of the class and its members are ours.
#ifndef STR_H
#define STR_H

void fatal_error(const char *fmt, ...);

// " %s(%d) : string is not initialised\n", one copy for the whole program.
// GLOBAL: SPEL 0x48aa3c
extern const char string_not_initialised[];

// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// The input library was built with an older copy of the file.
#ifndef STR_FILE
#define STR_FILE "c:\\visual~1\\dplib\\str.h"
#define STR_LINE 28
#endif

class String {
public:
    String();
    String(const char *s);
#ifdef STRING_IN_CLASS
    // As the classes that hold one see it: their destructors call clear themselves (0x43a610).
    ~String() { clear(); }
#else
    ~String();
#endif
    void clear();
    String &operator=(const char *s);
    String &operator=(String &s);
    char operator[](int i);
    String &operator+=(String &s);
    String &operator+=(const char *s);

    char *get()
    {
#line STR_LINE STR_FILE
        if (!state) fatal_error(string_not_initialised, __FILE__, __LINE__);
        return data;
    }

    int operator==(const char *s)
    {
#line 58 STR_FILE
        if (!state) fatal_error(string_not_initialised, __FILE__, __LINE__);
        return !compare_names(data, s);
    }

    char *data;              // +0x00
    int state;               // +0x04 0 empty, 1 allocated
    int size;                // +0x08 with the NUL
};

#endif
