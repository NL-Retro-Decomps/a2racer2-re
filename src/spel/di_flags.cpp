// di_flags.cpp: writes a force effect's flags to the log (the input library). The file's name is not
// known; this one and the names are ours.

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
class DIEffectFlags {
public:
    void print(unsigned int flags);
};

// FUNCTION: SPEL 0x43d490
void DIEffectFlags::print(unsigned int flags)
{
    if (flags & 0x20)
        trace("Axes,");
    if (flags & 0x40)
        trace("Dir,");
    if (flags & 1)
        trace("Dur,");
    if (flags & 0x80)
        trace("Env,");
    if (flags & 4)
        trace("Gain,");
    if (flags & 2)
        trace("Period,");
    if (flags & 8)
        trace("Trigger,");
    if (flags & 0x10)
        trace("Interval,");
    if (flags & 0x100)
        trace("Type");
}
