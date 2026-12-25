// gm_clock.cpp: the race's twelve clocks. The file is named by its __FILE__; the names are ours.
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
typedef unsigned long (__stdcall *time_function)();
// GLOBAL: SPEL 0x4fd408
extern time_function get_milliseconds;

#define GM_CLOCK "C:\\work\\A2racII\\Game\\gm_clock.cpp"

struct Clock {
    int time;                // +0x00 milliseconds
    int start;               // +0x04 -1 when it does not run yet
    int down;                // +0x08 1: it counts down from time to 0
    int ready;               // +0x0c
    int paused;              // +0x10 when it was stopped, 0 when it runs
};
// GLOBAL: SPEL 0x4d8d58
extern Clock clocks[12];

inline Clock &timer(int i)
{
    if (i < 0 || i >= 12)
        fatal_error("%s (%d) Incorrect timer index: %d", GM_CLOCK, 49, i);
    return clocks[i];
}
#define TIMER_READY(i, line) if (!timer(i).ready) fatal_error("%s (%d) Timer not initted! index=%d", GM_CLOCK, line, i)

// The time the clock has stood still since it was stopped.
#define PAUSE(i) \
    int pause; \
    if (timer(i).paused) \
        pause = now - timer(i).paused; \
    else \
        pause = 0;

// FUNCTION: SPEL 0x421260
void start_timer(int i)
{
    TIMER_READY(i, 71);
    timer(i).start = get_milliseconds();
    timer(i).paused = 0;
}

// FUNCTION: SPEL 0x421300
void pause_timer(int i)
{
    TIMER_READY(i, 96);
    if (!timer(i).paused)
        timer(i).paused = get_milliseconds();
}

// FUNCTION: SPEL 0x4213a0
void resume_timer(int i)
{
    TIMER_READY(i, 126);
    if (timer(i).paused) {
        if (timer(i).start == -1)
            timer(i).paused = 0;
        else {
            int pause = get_milliseconds() - timer(i).paused;
            timer(i).start += pause;
            timer(i).paused = 0;
        }
    }
}

// The time that has passed, or that is left when it counts down.
// FUNCTION: SPEL 0x4214d0
int read_timer(int i)
{
    TIMER_READY(i, 170);
    int now = get_milliseconds();
    PAUSE(i)
    int passed;
    if (timer(i).start == -1)
        passed = 0;
    else
        passed = now - pause - timer(i).start;
    if (!timer(i).down) {
        if (passed >= timer(i).time)
            passed = timer(i).time;
        return passed;
    }
    int left = timer(i).time - passed;
    if (left < 0)
        left = 0;
    return left;
}

// FUNCTION: SPEL 0x421680
void restart_timer(int i, int milliseconds)
{
    TIMER_READY(i, 236);
    if (milliseconds < 0)
        fatal_error("%s (%d) Illegal value for timer:%d msecs!", GM_CLOCK, 242, milliseconds);
    timer(i).time = milliseconds;
    if (timer(i).start != -1)
        timer(i).start = get_milliseconds();
}

// FUNCTION: SPEL 0x421770
void set_timer(int i, int milliseconds, int down)
{
    if (milliseconds < 0)
        fatal_error("%s (%d) Illegal value for timer:%d msecs!", GM_CLOCK, 272, milliseconds);
    timer(i).time = milliseconds;
    timer(i).down = down;
    timer(i).start = -1;
    timer(i).paused = 0;
    timer(i).ready = 1;
}

// FUNCTION: SPEL 0x421870
int timer_done(int i)
{
    TIMER_READY(i, 305);
    if (timer(i).start == -1)
        return 0;
    int now = get_milliseconds();
    PAUSE(i)
    int passed = now - pause - timer(i).start;
    return passed >= timer(i).time;
}
