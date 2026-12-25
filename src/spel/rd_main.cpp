// rd_main.cpp: small methods and functions of the road. The file is named by its __FILE__; the
// names are ours, and so is the class of the four getters.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x443c40
void fn_443c40(int i);
// FUNCTION: SPEL 0x44c2f0
void fn_44c2f0(int i);

#pragma pack(push, 1)
class RoadPart {
public:
    int get_f76();
    int get_f86();
    int get_f66();
    int get_f96();
    void call_443c40(int i);
    void call_44c2f0(int i);

    char pad00[0x66];
    int f66;
    char pad6a[0xc];
    int f76;
    char pad7a[0xc];
    int f86;
    char pad8a[0xc];
    int f96;
};
#pragma pack(pop)

// FUNCTION: SPEL 0x444790
int RoadPart::get_f76()
{
    return f76;
}

// FUNCTION: SPEL 0x4447f0
int RoadPart::get_f86()
{
    return f86;
}

// FUNCTION: SPEL 0x444860
int RoadPart::get_f66()
{
    return f66;
}

// FUNCTION: SPEL 0x4448c0
int RoadPart::get_f96()
{
    return f96;
}

// FUNCTION: SPEL 0x444cd0
void RoadPart::call_443c40(int i)
{
    fn_443c40(i);
}

// FUNCTION: SPEL 0x444ce0
void RoadPart::call_44c2f0(int i)
{
    fn_44c2f0(i);
}

void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x4e65e4
extern int chunks_used;
// GLOBAL: SPEL 0x4e5d30
extern int chunk_count;

inline int get_chunk_count() { return chunk_count; }

// FUNCTION: SPEL 0x445cf0
int calc_start_and_end_chunk(int start, int n, int *from, int *to, int *from2, int *to2)
{
    int wraps = 0;
    int count = chunks_used;
    if (start < 0 || start > count)
        fatal_error("(calc_start_and_end_chunk) illegal start chunk: %d", start);
    int rest = count + 1;
    int a = start;
    if (a < 0)
        a = 0;
    if (a >= count)
        a = count - 1;
    int b = start + n;
    if (b < 0)
        b = 0;
    if (b >= count) {
        wraps = 1;
        rest = b - count;
        b = count - 1;
    }
    *from = a;
    *to = b;
    *from2 = 0;
    *to2 = rest;
    return wraps;
}

// FUNCTION: SPEL 0x445d70
int chunks_around(int chunk, int n, int *from, int *to, int *from2, int *to2)
{
    *from = chunk - n;
    *to = chunk + n;
    if (*from < 0) {
        *from2 = 0;
        *to2 = *to % get_chunk_count();
        *from += get_chunk_count() - 1;
        *to = get_chunk_count() - 1;
        return 1;
    }
    if (*to > get_chunk_count() - 1) {
        *from2 = 0;
        *to2 = *to % get_chunk_count();
        *to = get_chunk_count() - 1;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x445e10
void average_color(int *to, int color)
{
    int other = *to;
    int r = (((other >> 16) & 255) + ((color >> 16) & 255)) / 2;
    int g = (((other >> 8) & 255) + ((color >> 8) & 255)) / 2;
    int b = ((other & 255) + (color & 255)) / 2;
    if (r > 255)
        r = 255;
    if (g > 255)
        g = 255;
    if (b > 255)
        b = 255;
    *to = ((r << 8 | g) << 8) | b;
}
