// Sound.cpp: the sound buffers. The file is named by its __FILE__; the functions' names are ours.
#include "com.h"

struct SoundBuffer_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual long __stdcall GetFrequency(unsigned long *hz) = 0;  // +0x20
    virtual long __stdcall GetStatus(unsigned long *status) = 0; // +0x24
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual long __stdcall SetVolume(long volume) = 0;           // +0x3c
    virtual long __stdcall SetPan(long pan) = 0;                 // +0x40
    virtual long __stdcall SetFrequency(unsigned long hz) = 0;   // +0x44
};
struct Sample {
    char name[40];           // +0x00
    SoundBuffer_ *buffer;    // +0x28
    IUnknown_ *buffer3d;     // +0x2c
    int used;                // +0x30
    int in_3d;               // +0x34
    int f38;                 // +0x38
    int f3c;
};
// GLOBAL: SPEL 0x4eac54
extern int sound_ready;
// GLOBAL: SPEL 0x4eac2c
extern int sample_count;
// GLOBAL: SPEL 0x4eac38
extern Sample *samples;
// GLOBAL: SPEL 0x4eac28
extern IUnknown_ *direct_sound;
// GLOBAL: SPEL 0x4eac58
extern int f_4eac58;
// GLOBAL: SPEL 0x4eac5c
extern int f_4eac5c;
// GLOBAL: SPEL 0x4eac60
extern int f_4eac60;
// GLOBAL: SPEL 0x4eac64
extern int f_4eac64;
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);
// FUNCTION: SPEL 0x4670f0
int stop_sample(int sample);
// FUNCTION: SPEL 0x467560
int try_format(int a, int format);
// GLOBAL: SPEL 0x4fd424
extern int (__stdcall *virtual_free)(void *data, int size, int type);

#pragma auto_inline(off)

// FUNCTION: SPEL 0x467050
int is_sample_playing(int sample)
{
    unsigned long status;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : illegal sound buffer index %d [0..%d]\n", "C:\\work\\winlib\\Sound.cpp", 367, sample, sample_count);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->GetStatus(&status);
    if (result)
        fatal_error(" %s(%d) : getting sound status failed %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 375, sample, ds_error(result));
    if ((status & 1) == 1)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x467200
int stop_all_sounds()
{
    if (!sound_ready)
        return 0;
    for (int i = 0; i < sample_count; i++)
        if (samples[i].used)
            stop_sample(i);
    return 0;
}

// FUNCTION: SPEL 0x467250
int free_samples()
{
    if (!sound_ready)
        return 0;
    stop_all_sounds();
    for (int i = 0; i < sample_count; i++) {
        if (samples[i].used) {
            if (samples[i].in_3d == 1)
                samples[i].buffer3d->Release();
            samples[i].buffer->Release();
            samples[i].used = 0;
            samples[i].f38 = 0;
        }
    }
    return 0;
}

// FUNCTION: SPEL 0x4672e0
int find_sample(const char *name, int unused, int from, int playing)
{
    for (int i = from; i < sample_count; i++)
        if (samples[i].used && !compare_names(samples[i].name, name) && (!playing || !is_sample_playing(i)))
            return i;
    return -1;
}

// FUNCTION: SPEL 0x467350
int find_free_sample(int in_3d)
{
    for (int i = 0; i < sample_count; i++) {
        if (samples[i].in_3d == in_3d && !samples[i].used)
            return i;
        trace("%d used %d\n", i, samples[i].used);
    }
    return -1;
}

// FUNCTION: SPEL 0x467480
void exit_sound()
{
    if (sound_ready) {
        free_samples();
        direct_sound->Release();
        virtual_free(samples, 0, 2);
        sound_ready = 0;
        f_4eac58 = 0;
        f_4eac5c = 0;
        f_4eac60 = 0;
        f_4eac64 = 0;
    }
}

// FUNCTION: SPEL 0x4674d0
int choose_format(int a)
{
    switch (try_format(a, 9)) {
    case 11001:
        return 0;
    case 11002:
        break;
    default:
        trace("Using 22050, 16, stereo\n");
        return 1;
    }
    switch (try_format(a, 2)) {
    case 11001:
        return 0;
    case 11002:
        break;
    default:
        trace("Using 22050, 8, mono\n");
        return 1;
    }
    switch (try_format(a, 12)) {
    case 11001:
        return 0;
    case 11002:
        break;
    default:
        trace("Using 11025, 8, mono\n");
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x467800
int set_sample_frequency(int sample, int hz)
{
    if (sound_ready) {
        if (sample < 0 || sample > sample_count)
            fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1009, sample);
        if (samples[sample].used) {
            if (hz < 100 || hz > 100000)
                fatal_error(" %s(%d) : attempt at setting buffer %d to illegal sound frequency %dHz\n", "C:\\work\\winlib\\Sound.cpp", 1019, sample, hz);
            long result = samples[sample].buffer->SetFrequency(hz);
            if (result)
                fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1023, sample, ds_error(result));
        }
    }
    return 0;
}

// FUNCTION: SPEL 0x4678c0
unsigned long get_sample_frequency(int sample)
{
    unsigned long hz;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1052, sample);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->GetFrequency(&hz);
    if (result)
        fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1061, sample, ds_error(result));
    return hz;
}

// FUNCTION: SPEL 0x467950
int set_sample_volume(int sample, int volume)
{
    if (sound_ready) {
        if (sample < 0 || sample > sample_count)
            fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1091, sample);
        if (samples[sample].used) {
            if (volume < -10000 || volume > -100)
                fatal_error(" %s(%d) : attempt at setting buffer %d to illegal volume %dDb\n", "C:\\work\\winlib\\Sound.cpp", 1101, sample, volume);
            long result = samples[sample].buffer->SetVolume(volume);
            if (result)
                fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1105, sample, ds_error(result));
        }
    }
    return 0;
}
