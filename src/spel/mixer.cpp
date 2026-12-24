// mixer.cpp: the Windows mixer, for the volume settings.
// The file is named by its __FILE__, "C:\work\winlib\Mixer.cpp". The names are ours.
void fatal_error(const char *fmt, ...);

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

// WINMM's, through the import table.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(void *mixer);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetControlDetailsA(void *mixer, void *details, unsigned long flags);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerSetControlDetails(void *mixer, void *details, unsigned long flags);

// GLOBAL: SPEL 0x4f0240
extern int mixer_value;
// A MIXERCONTROLDETAILS that points at mixer_value.
// GLOBAL: SPEL 0x4f0248
extern char mixer_details[];
// GLOBAL: SPEL 0x4f02c4
extern int mixer_min;
// GLOBAL: SPEL 0x4f02c8
extern int mixer_max;
// GLOBAL: SPEL 0x4f03b8
extern void *mixer;
// GLOBAL: SPEL 0x4f03bc
extern int mixer_open;

// FUNCTION: SPEL 0x46f740
int open_mixer(int device, int p2);

// FUNCTION: SPEL 0x46f970
void close_mixer()
{
    if (mixer_open) {
        if (mixer) {
            mixerClose(mixer);
            mixer = 0;
        }
        mixer_open = 0;
    }
}

// FUNCTION: SPEL 0x46f9a0
int get_mixer_value()
{
    if (mixer_open) {
        mixerGetControlDetailsA(mixer, mixer_details, 0);
        return mixer_value;
    }
    return -1;
}

// FUNCTION: SPEL 0x46f9d0
void set_mixer_value(int value)
{
    if (mixer_open) {
        mixer_value = value;
        mixerSetControlDetails(mixer, mixer_details, 0);
    }
}

// The devices are MIXERLINE_COMPONENTTYPE_*. Gives 0, or 10000 when the mixer has no such line.
// FUNCTION: SPEL 0x46fa00
int set_volume(int device, int volume)
{
    switch (device) {
        case 4:
        case 7:
        case 8:
        case 0x1002:
        case 0x1003:
        case 0x1004:
        case 0x1005:
        case 0x1008:
            break;
        default:
            fatal_error(" %s(%d) : unknown device selected %d", "C:\\work\\winlib\\Mixer.cpp", 205, device);
    }
    if (!open_mixer(device, 0))
        return 10000;
    if (volume < mixer_min || volume > mixer_max)
        fatal_error(" %s(%d) : error setting volume value out of bounds %d [%d..%d]\n", "C:\\work\\winlib\\Mixer.cpp", 213, volume, mixer_min, mixer_max);
    set_mixer_value(volume);
    close_mixer();
    return 0;
}
