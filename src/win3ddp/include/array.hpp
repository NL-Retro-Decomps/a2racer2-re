// array.hpp: T_ARRAY, the 3D library's array template. The game's copies are
// n:\libraries\a2racerii\win3ddp\versie_1\include\array.hpp (the game's own files),
// c:\visual~1\dplib\array.hpp (the 3D library) and c:\libraries\win3dlib\vcprog\array.hpp (the
// input library): its members are inline, and their messages carry that path as __FILE__
// (spel.dat 0x4826dc, 0x499160, 0x496b58). src/check.sh compiles with the first directory on the
// include path (drive n: in the Wine prefix), so __FILE__ is the same; a file of the libraries
// defines ARRAY_FILE first.
// Only the members the matched code uses are here. The members' names are the game's own where a
// message gives them (get_new, free, free_all, get_data, []); init, static_init, exit, last and
// used are ours. The __LINE__ uses are put on the game's lines with #line; the others are not
// known.
#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdlib.h>
#include <string.h>

#ifndef ARRAY_FILE
#define ARRAY_FILE __FILE__
#endif

void trace(const char *fmt, ...);
void fatal_error(const char *fmt, ...);

// Packed: 70 bytes, by the members behind one (0x444550: +0x04 and +0x4a; 0x4478f0: +0xd4 and
// +0x11a).
#pragma pack(push, 1)
template <class T> class T_ARRAY {
public:
    T *data;                 // +0x00
    int count;               // +0x04
    int last;                // +0x08 where get_new starts looking
    int state;               // +0x0c 0 empty, 1 allocated, 2 a static array
    char *used;              // +0x10 one flag per element
    char name[25];           // +0x14
    char type[25];           // +0x2d

    T_ARRAY(const char *n, const char *t)
    {
        state = 0;
        strncpy(name, n, 25);
        strncpy(type, t, 25);
        init();
    }
    T_ARRAY(const char *n, const char *t, int size)
    {
        state = 0;
        strncpy(name, n, 25);
        strncpy(type, t, 25);
        init(size);
    }
    ~T_ARRAY()
    {
        exit();
    }
    // Gives the memory back.
    void exit()
    {
        if (state == 1) {
            trace("T_ARRAY : deleting %-16.16s %-16.16s[%d]\n", type, name, count);
            delete[] data;
        }
        if (state) {
            delete used;
            state = 0;
        }
    }
    // The highest index in use, -1 when none is. Inline in the game (0x402d6a); the name is
    // ours.
    int last_used()
    {
        int last = -1;
        for (int i = 0; i < count; i++)
            if (used[i] == 1)
                last = i;
        return last;
    }
    int get_new()
    {
        int i;
        if (!state)
#line 185
            fatal_error(" %s(%d) : T_ARRAY::get_new %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        for (i = last; i < count; i++)
            if (!used[i]) {
                used[i] = 1;
                last = i;
                return i;
            }
        for (i = 0; i < last; i++)
            if (!used[i]) {
                used[i] = 1;
                last = i;
                return i;
            }
#line 206
        fatal_error(" %s(%d) : T_ARRAY::new array %s[0..%d] of type %s : not enough elements\n", ARRAY_FILE, __LINE__, name, count, type);
        return -1;
    }
    // The highest index in use, -1 when none is.
    int get_nr_used()
    {
        int nr = -1;
        if (!state)
#line 117
            fatal_error(" %s(%d) : T_ARRAY::get_nr_used %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        for (int i = 0; i < count; i++)
            if (used[i] == 1)
                nr = i;
        return nr;
    }
    // Are the n elements from first on free?
    int is_free(int first, int n)
    {
        int ok = 1;
        for (int i = first; i < first + n; i++)
            if (used[i] == 1) {
                ok = 0;
                break;
            }
        return ok;
    }
    // n elements behind each other; gives the first.
    int get_new(int n)
    {
        int i;
        if (!state)
#line 139
            fatal_error(" %s(%d) : T_ARRAY::free %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        if (n != count || get_nr_used() == -1)
            for (i = 0; i <= count - n; i++)
                if (!used[i] && is_free(i, n)) {
                    for (int j = i; j < i + n; j++)
                        used[j] = 1;
                    last = i + n;
                    return i;
                }
#line 173
        fatal_error(" %s(%d) : T_ARRAY::new array %s[0..%d] of type %s : not enough elements\n", ARRAY_FILE, __LINE__, name, count, type);
        return -1;
    }
    // Is it in use? Inline in the game (0x446f1f).
    int get_used(int i)
    {
        if (i < 0 || i >= count)
#line 67
            fatal_error(" %s(%d) : T_ARRAY::get_used : illegal index %d, array %s[%d] of type %s\n", ARRAY_FILE, __LINE__, i, name, count, type);
        return (unsigned char)used[i];
    }
    void free(int i)
    {
        if (!state)
#line 215
            fatal_error(" %s(%d) : T_ARRAY::free %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        if (i < 0 || i >= count)
#line 219
            fatal_error(" %s(%d) : T_ARRAY::free illegal index %d, array %s[%d] of type %s\n", ARRAY_FILE, __LINE__, i, name, count, type);
        used[i] = 0;
    }
    void free_all()
    {
        if (!state)
#line 230
            fatal_error(" %s(%d) : T_ARRAY::free_all %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        for (int i = 0; i < count; i++)
            used[i] = 0;
        last = 0;
    }
    // Sorts the elements in front that are in use.
    void sort(int (*compare)(const void *, const void *))
    {
        int n = 0;
        if (!state)
#line 534
            fatal_error(" %s(%d) : T_ARRAY::sort %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        for (int i = 0; i < count; i++) {
            if (used[i] != 1)
                break;
            n++;
        }
        qsort(data, n, sizeof(T), compare);
    }
    void init()
    {
        if (state)
            exit();
        data = 0;
        count = 0;
        last = 0;
        trace("T_ARRAY : init  %-16.16s %-16.16s[%d] (no alloc)\n", type, name, count);
        used = 0;
        state = 0;
    }
    void init(int n)
    {
        int i;
        if (state)
            exit();
        if (n < 0)
#line 259
            fatal_error(" %s(%d) : T_ARRAY(construction) illegal array size %s %s[0..%d]\n", ARRAY_FILE, __LINE__, type, name, n);
        data = new T[n];
        count = n;
        last = 0;
        used = new char[n];
        trace("T_ARRAY : alloc %-16.16s %-16.16s[%d] ok\n", type, name, count);
        state = 1;
        for (i = 0; i < n; i++)
            used[i] = 0;
    }
    // The same, with every element in use. Inline in the game (0x441ab0); the name is ours.
    void init_used(int n)
    {
        int i;
        if (state)
            exit();
        if (n < 0)
#line 285
            fatal_error(" %s(%d) : T_ARRAY(construction) illegal array size %s %s[0..%d]\n", ARRAY_FILE, __LINE__, type, name, n);
        data = new T[n];
        count = n;
        last = 0;
        used = new char[n];
        trace("T_ARRAY : alloc %-16.16s %-16.16s[%d] ok\n", type, name, count);
        state = 1;
        for (i = 0; i < n; i++)
            used[i] = 1;
    }
    // Over elements that exist already; all are in use.
    void static_init(T *d, int n)
    {
        int i;
        if (state)
            exit();
        if (n < 0)
#line 329
            fatal_error(" %s(%d) : T_ARRAY(construction) illegal array size %s %s[0..%d]\n", ARRAY_FILE, __LINE__, type, name, n);
        data = d;
        count = n;
        last = 0;
        used = new char[n];
        trace("T_ARRAY : static init %-16.16s %-16.16s[%d].\n", type, name, count);
        state = 2;
        for (i = 0; i < n; i++)
            used[i] = 1;
    }
    // The checks of [], with the caller's place in the messages.
    T &get_data(int i, const char *file, int line)
    {
        if (!state)
            fatal_error(" %s(%d) : T_ARRAY::get_data %s[%d] of type %s not initialized\n", file, line, name, count, type);
        if (i < 0 || i >= count)
            fatal_error(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", file, line, name, i, count);
        if (!used[i])
            fatal_error(" %s(%d) : array element not registered %s[%d]\n", file, line, name, i);
        return data[i];
    }
    T &operator[](int i)
    {
#ifndef ARRAY_NO_CHECKS
        if (!state)
#line 429
            fatal_error(" %s(%d) : T_ARRAY::[] %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        if (i < 0 || i >= count)
#line 433
            fatal_error(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", ARRAY_FILE, __LINE__, name, i, count);
        if (!used[i])
#line 437
            fatal_error(" %s(%d) : array element not registered %s[%d]\n", ARRAY_FILE, __LINE__, name, i);
#endif
        return data[i];
    }
#ifdef ARRAY_LONG_INDEX
    // The second [] of the game. The texture formats are written through it (0x461c00), so there it
    // is not const; LIKELY its index has another type.
    T &operator[](long i)
    {
        int n = i;
        if (!state)
#line 448
            fatal_error(" %s(%d) : T_ARRAY::[] %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        if (n < 0 || n >= count)
#line 452
            fatal_error(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", ARRAY_FILE, __LINE__, name, n, count);
        if (!used[n])
#line 456
            fatal_error(" %s(%d) : array element not registered %s[%d]\n", ARRAY_FILE, __LINE__, name, n);
        return data[n];
    }
#else
    // The second [] of the game; LIKELY the const one.
    const T &operator[](int i) const
    {
#ifndef ARRAY_NO_CHECKS
        if (!state)
#line 448
            fatal_error(" %s(%d) : T_ARRAY::[] %s[%d] of type %s not initialized\n", ARRAY_FILE, __LINE__, name, count, type);
        if (i < 0 || i >= count)
#line 452
            fatal_error(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", ARRAY_FILE, __LINE__, name, i, count);
        if (!used[i])
#line 456
            fatal_error(" %s(%d) : array element not registered %s[%d]\n", ARRAY_FILE, __LINE__, name, i);
#endif
        int n = i;           // LIKELY: with it the input library takes in as much as the game
        return data[n];
    }
#endif
};
#pragma pack(pop)

#endif
