// str.cpp: the 3D library's string. The file is named by its __FILE__, "STR.CPP".
// COMPILED AS: STR.CPP
// COMPILED WITH: /Ox /Ob2 /Gy
#include <string.h>
#include "str.h"

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x45f0e0
String::~String()
{
    if (state == 1)
        delete data;
    state = 0;
    data = 0;
    size = 0;
}

// SYNTHETIC: SPEL 0x45f100
// ??0String@@QAE@XZ
String::String()
{
    state = 0;
    data = 0;
    size = 0;
}

// SYNTHETIC: SPEL 0x45f110
// ??0String@@QAE@PBD@Z
String::String(const char *s)
{
    int n = strlen(s) + 1;
    if (n > 0) {
        data = new char[n];
        memset(data, 0, n);
        strcpy(data, s);
        size = n;
        state = 1;
    }
}

// FUNCTION: SPEL 0x45f180
void String::clear()
{
    if (state == 1) {
        delete data;
        state = 0;
        data = 0;
        size = 0;
    }
}

// SYNTHETIC: SPEL 0x45f1a0
// ??4String@@QAEAAV0@PBD@Z
String &String::operator=(const char *s)
{
    int n = strlen(s) + 1;
    if (n <= 0)
        fatal_error(" %s(%d) : assignment to a nul size string\n", "STR.CPP", 69);
    switch (state) {
        case 0:
            data = new char[n];
            memset(data, 0, n);
            strcpy(data, s);
            size = n;
            state = 1;
            break;
        case 1:
            delete data;
            data = new char[n];
            memset(data, 0, n);
            strcpy(data, s);
            size = n;
            state = 1;
            break;
        default:
            fatal_error(" %s(%d) : unknown string status\n", "STR.CPP", 94);
    }
    return *this;
}

// SYNTHETIC: SPEL 0x45f260
// ??4String@@QAEAAV0@AAV0@@Z
String &String::operator=(String &s)
{
    char *from = s.get();
    int n = strlen(from) + 1;
    if (this != &s) {
        if (n <= 0)
            fatal_error(" %s(%d) : error assignment to a nul size string\n", "STR.CPP", 111);
        switch (state) {
            case 0:
                data = new char[n];
                memset(data, 0, n);
                strcpy(data, from);
                size = n;
                state = 1;
                break;
            case 1:
                delete data;
                data = new char[n];
                memset(data, 0, n);
                strcpy(data, from);
                size = n;
                state = 1;
                break;
            default:
                fatal_error(" %s(%d) : unknown string status\n", "STR.CPP", 136);
        }
    }
    return *this;
}

// SYNTHETIC: SPEL 0x45f350
// ??AString@@QAEDH@Z
char String::operator[](int i)
{
    if (!state)
        fatal_error(" %s(%d) : this string has not been initialised\n", "STR.CPP", 146);
    if (i < 0 || i >= size)
        fatal_error(" %s(%d) : out of bounds error %d [0..%d]\n", "STR.CPP", 150, i, size);
    return data[i];
}

// SYNTHETIC: SPEL 0x45f3b0
// ??YString@@QAEAAV0@AAV0@@Z
String &String::operator+=(String &s)
{
    char *p;
    char *old = data;
    char *add = s.get();
    int length = strlen(old) + 1;
    int more = strlen(add) + 1;
    int n = length + more;
    if (!(n > 0))
        fatal_error(" %s(%d) : error assignment to a nul size string\n", "STR.CPP", 166);
    switch (state) {
        case 0:
            p = new char[n];
            memset(p, 0, n);
            strcpy(p, old);
            strcpy(p + length, add);
            data = p;
            size = n;
            state = 1;
            break;
        case 1:
            p = new char[n];
            memset(p, 0, n);
            strcpy(p, old);
            strcpy(p + length, add);
            delete data;
            data = p;
            size = n;
            state = 1;
            break;
        default:
            fatal_error(" %s(%d) : unknown string status\n", "STR.CPP", 203);
    }
    return *this;
}

// SYNTHETIC: SPEL 0x45f550
// ??YString@@QAEAAV0@PBD@Z
String &String::operator+=(const char *add)
{
    char *p;
    char *old = data;
    int length = strlen(old) + 1;
    int more = strlen(add) + 1;
    int n = length + more;
    if (!(n > 0))
        fatal_error(" %s(%d) : error assignment to a nul size string\n", "STR.CPP", 218);
    switch (state) {
        case 0:
            p = new char[n];
            memset(p, 0, n);
            strcpy(p, old);
            strcpy(p + length, add);
            data = p;
            size = n;
            state = 1;
            break;
        case 1:
            p = new char[n];
            memset(p, 0, n);
            strcpy(p, old);
            strcpy(p + length, add);
            delete data;
            data = p;
            size = n;
            state = 1;
            break;
        default:
            fatal_error(" %s(%d) : unknown string status\n", "STR.CPP", 255);
    }
    return *this;
}
