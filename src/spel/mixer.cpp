// mixer.cpp: the Windows mixer, for the volume settings.
// The file is named by its __FILE__, "C:\work\winlib\Mixer.cpp". The names are ours.
#include <string.h>

void fatal_error(const char *fmt, ...);
void trace(const char *fmt, ...);

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

// WINMM's, through the import table.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(void *mixer);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetControlDetailsA(void *mixer, void *details, unsigned long flags);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerSetControlDetails(void *mixer, void *details, unsigned long flags);

extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
extern "C" __declspec(dllimport) unsigned int __stdcall mixerOpen(void **mixer, unsigned int id, unsigned long callback, unsigned long instance, unsigned long flags);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetLineInfoA(void *mixer, void *line, unsigned long flags);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetLineControlsA(void *mixer, void *controls, unsigned long flags);

// MIXERCONTROLDETAILS, MIXERCONTROL, MIXERLINECONTROLS and MIXERLINE (MMSYSTEM.H).
struct MixerDetails {
    unsigned long size;      // +0x00
    unsigned long control;   // +0x04
    unsigned long channels;  // +0x08
    unsigned long items;     // +0x0c
    unsigned long value_size; // +0x10
    void *values;            // +0x14
};
struct MixerControl {
    unsigned long size;      // +0x00
    unsigned long id;        // +0x04
    char pad08[0x8c];
};
struct MixerControls {
    unsigned long size;      // +0x00
    unsigned long line;      // +0x04
    unsigned long type;      // +0x08
    unsigned long count;     // +0x0c
    unsigned long control_size; // +0x10
    MixerControl *control;   // +0x14
};
struct MixerLine {
    unsigned long size;      // +0x00
    unsigned long destination, source;
    unsigned long line;      // +0x0c
    unsigned long status, user;
    unsigned long component; // +0x18
    char pad1c[0x8c];
};
// GLOBAL: SPEL 0x4f0260
extern MixerControl mixer_control;
// GLOBAL: SPEL 0x4f02f8
extern MixerControls mixer_controls;
// GLOBAL: SPEL 0x4f0310
extern MixerLine mixer_line;
// Volume, bass or treble by MMSYSTEM.H's numbers (0x50030001, ..3, ..2).
// GLOBAL: SPEL 0x4a1de8
extern unsigned long mixer_types[3];

// GLOBAL: SPEL 0x4f0240
extern int mixer_value;
// A MIXERCONTROLDETAILS that points at mixer_value.
// GLOBAL: SPEL 0x4f0248
extern MixerDetails mixer_details;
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
        mixerGetControlDetailsA(mixer, &mixer_details, 0);
        return mixer_value;
    }
    return -1;
}

// FUNCTION: SPEL 0x46f9d0
void set_mixer_value(int value)
{
    if (mixer_open) {
        mixer_value = value;
        mixerSetControlDetails(mixer, &mixer_details, 0);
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

// FUNCTION: SPEL 0x46faa0
int get_volume(int device)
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
            fatal_error(" %s(%d) : unknown device selected %d", "C:\\work\\winlib\\Mixer.cpp", 238, device);
    }
    if (!open_mixer(device, 0))
        return -1;
    int value = get_mixer_value();
    close_mixer();
    return value;
}

// FUNCTION: SPEL 0x46f6e0
const char *mixer_error(int error)
{
    switch (error) {
    case 5:
        return "invalid mixer object handle";
    case 2:
        return "invalid mixer devive id (mixerobj)";
    case 6:
        return "no driver available for this mixer device";
    case 10:
        return "one or more flags are invalid";
    case 11:
        return "one or more parameters are invalid";
    case 1024:
        return "invalid audio line";
    case 1025:
        return "the control reference is invalid";
    default:
        return "unknown error or warning by Win95";
    }
}

// FUNCTION: SPEL 0x46f740
int open_mixer(int device, int kind)
{
    if (kind < 0 || kind >= 3)
        fatal_error(" %s(%d) : control type out of bounds error (%d)\n", "C:\\work\\winlib\\Mixer.cpp", 95, kind);
    unsigned int n = mixerGetNumDevs();
    if (n > 0) {
        for (unsigned int i = 0; i < n; i++) {
            unsigned int result = mixerOpen(&mixer, i, 0, 0, 0);
            if (result == 0) {
                memset(&mixer_line, 0, sizeof(mixer_line));
                mixer_line.size = sizeof(mixer_line);
                mixer_line.component = device;
                result = mixerGetLineInfoA(mixer, &mixer_line, 3);
                if (result == 0) {
                    memset(&mixer_controls, 0, sizeof(mixer_controls));
                    memset(&mixer_control, 0, sizeof(mixer_control));
                    mixer_controls.size = sizeof(mixer_controls);
                    mixer_controls.line = mixer_line.line;
                    mixer_controls.type = mixer_types[kind];
                    mixer_controls.count = 1;
                    mixer_controls.control_size = sizeof(mixer_control);
                    mixer_controls.control = &mixer_control;
                    int controls = mixerGetLineControlsA(mixer, &mixer_controls, 2);
                    if (controls == 0) {
                        memset(&mixer_details, 0, sizeof(mixer_details));
                        mixer_value = 0;
                        mixer_details.size = sizeof(mixer_details);
                        mixer_details.control = mixer_control.id;
                        mixer_details.channels = 1;
                        mixer_details.value_size = 4;
                        mixer_details.values = &mixer_value;
                        result = mixerGetControlDetailsA(mixer, &mixer_details, 0);
                        if (result == 0) {
                            mixer_open = 1;
                            return 1;
                        }
                        fatal_error(" %s(%d) : error get mixer control details (%s)\n", "C:\\work\\winlib\\Mixer.cpp", 136, mixer_error(result));
                    }
                } else
                    trace(" %s(%d) : error geting line info (%s)\n", "C:\\work\\winlib\\Mixer.cpp", 140, mixer_error(result));
                mixerClose(mixer);
                mixer = 0;
            } else
                fatal_error(" %s(%d) : error opening mixer device (%s)\n", "C:\\work\\winlib\\Mixer.cpp", 145, mixer_error(result));
        }
    }
    return 0;
}
