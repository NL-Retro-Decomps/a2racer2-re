// Sound.cpp: the sound buffers. The file is named by its __FILE__; the functions' names are ours.
#include <string.h>
#include "com.h"

struct WaveFormat;

// The interfaces in their C form (DSOUND.H's lpVtbl). CONFIRMED (bytes): the virtual form compiles
// create_buffer and set_sample_volume otherwise.
struct SoundBuffer_;
struct SoundBufferMethods {
    long (__stdcall *QueryInterface)(SoundBuffer_ *self, const GUID_ &id, void **out); // +0x00
    unsigned long (__stdcall *AddRef)(SoundBuffer_ *self);
    unsigned long (__stdcall *Release)(SoundBuffer_ *self);                      // +0x08
    void *slots0c[5];
    long (__stdcall *GetFrequency)(SoundBuffer_ *self, unsigned long *hz);       // +0x20
    long (__stdcall *GetStatus)(SoundBuffer_ *self, unsigned long *status);      // +0x24
    void *slots28[2];
    long (__stdcall *Play)(SoundBuffer_ *self, unsigned long a, unsigned long b, unsigned long flags); // +0x30
    long (__stdcall *SetCurrentPosition)(SoundBuffer_ *self, unsigned long position); // +0x34
    long (__stdcall *SetFormat)(SoundBuffer_ *self, const WaveFormat *format);   // +0x38
    long (__stdcall *SetVolume)(SoundBuffer_ *self, long volume);                // +0x3c
    long (__stdcall *SetPan)(SoundBuffer_ *self, long pan);                      // +0x40
    long (__stdcall *SetFrequency)(SoundBuffer_ *self, unsigned long hz);        // +0x44
    long (__stdcall *Stop)(SoundBuffer_ *self);                                  // +0x48
};
struct SoundBuffer_ {
    SoundBufferMethods *lpVtbl;
};
struct BufferDescription;
struct DirectSound_;
struct DirectSoundMethods {
    void *slots00[2];
    unsigned long (__stdcall *Release)(DirectSound_ *self);                      // +0x08
    long (__stdcall *CreateSoundBuffer)(DirectSound_ *self, const BufferDescription *d, SoundBuffer_ **buffer, void *outer); // +0x0c
};
struct DirectSound_ {
    DirectSoundMethods *lpVtbl;
};
struct Sample {
    char name[40];           // +0x00
    SoundBuffer_ *buffer;    // +0x28
    SoundBuffer_ *buffer3d;  // +0x2c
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
extern DirectSound_ *direct_sound;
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
    long result = samples[sample].buffer->lpVtbl->GetStatus(samples[sample].buffer, &status);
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
                samples[i].buffer3d->lpVtbl->Release(samples[i].buffer3d);
            samples[i].buffer->lpVtbl->Release(samples[i].buffer);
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
        direct_sound->lpVtbl->Release(direct_sound);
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
            long result = samples[sample].buffer->lpVtbl->SetFrequency(samples[sample].buffer, hz);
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
    long result = samples[sample].buffer->lpVtbl->GetFrequency(samples[sample].buffer, &hz);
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
            long result = samples[sample].buffer->lpVtbl->SetVolume(samples[sample].buffer, volume);
            if (result)
                fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1105, sample, ds_error(result));
        }
    }
    return 0;
}

// PCMWAVEFORMAT and DSBUFFERDESC.
struct WaveFormat {
    unsigned short tag;      // +0x00
    unsigned short channels; // +0x02
    unsigned long rate;      // +0x04
    unsigned long bytes_a_second; // +0x08
    unsigned short block;    // +0x0c
    unsigned short bits;     // +0x0e
};
struct BufferDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long bytes;     // +0x08
    unsigned long reserved;  // +0x0c
    WaveFormat *format;      // +0x10
};
// GLOBAL: SPEL 0x4eac30
extern SoundBuffer_ *primary_buffer;
// IID_IDirectSound3DBuffer
// GLOBAL: SPEL 0x480408
extern const GUID_ iid_3d_buffer;

// FUNCTION: SPEL 0x466d00
int create_primary(int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    long result;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 1;
    d.bytes = 0;
    d.format = 0;
    result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, &primary_buffer, 0);
    if (result) {
        trace(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 199, ds_error(result));
        return 11002;
    }
    result = primary_buffer->lpVtbl->SetFormat(primary_buffer, &format);
    if (result) {
        trace(" %s(%d) : error setting format (%s)\n", "C:\\work\\winlib\\Sound.cpp", 204, ds_error(result));
        return 11002;
    }
    result = primary_buffer->lpVtbl->Play(primary_buffer, 0, 0, 1);
    if (result)
        fatal_error(" %s(%d) : error starting primary sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 214, ds_error(result));
    return 0;
}

// FUNCTION: SPEL 0x466e40
SoundBuffer_ *create_buffer(int bytes, int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    SoundBuffer_ *buffer;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0xe0;
    d.bytes = bytes;
    d.format = &format;
    long result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, &buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 291, ds_error(result));
    return buffer;
}

// FUNCTION: SPEL 0x466f10
int create_3d_buffer(SoundBuffer_ **buffer, SoundBuffer_ **buffer3d, int bytes, int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    long result;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0xb8;
    d.bytes = bytes;
    d.format = &format;
    result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 322, ds_error(result));
    result = (*buffer)->lpVtbl->QueryInterface(*buffer, iid_3d_buffer, (void **)buffer3d);
    if (result)
        fatal_error(" %s(%d) : error creating 3d sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 326, ds_error(result));
    return 0;
}

// Frees the sample with the lowest number at +0x38 (LIKELY the one used least lately), but not `keep`.
// FUNCTION: SPEL 0x4673b0
int drop_sample(int keep)
{
    int best = 0;
    if (!keep)
        best = 1;
    for (int i = 0; i < sample_count; i++)
        if (i != best && i != keep && samples[i].f38 < samples[best].f38)
            best = i;
    trace("deleting %d\n", best);
    long result = samples[best].buffer->lpVtbl->Stop(samples[best].buffer);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 677, ds_error(result));
    samples[best].buffer->lpVtbl->Release(samples[best].buffer);
    samples[best].used = 0;
    samples[best].f38 = 0;
    return best;
}

// FUNCTION: SPEL 0x4670f0
int stop_sample(int sample)
{
    unsigned long status;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : illegal sound buffer index %d [0..%d]\n", "C:\\work\\winlib\\Sound.cpp", 482, sample, sample_count);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->lpVtbl->GetStatus(samples[sample].buffer, &status);
    if (result)
        fatal_error(" %s(%d) : getting sound status failed %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 490, sample, ds_error(result));
    if ((status & 1) != 1)
        return 0;
    result = samples[sample].buffer->lpVtbl->Stop(samples[sample].buffer);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 498, ds_error(result));
    result = samples[sample].buffer->lpVtbl->SetCurrentPosition(samples[sample].buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 501, ds_error(result));
    return 1;
}

// FUNCTION: SPEL 0x467a10
int set_sample_pan(int sample, int pan)
{
    if (sound_ready) {
        if (sample < 0 || sample > sample_count)
            fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1171, sample);
        if (samples[sample].in_3d == 1)
            fatal_error(" %s(%d) : type sound buffer %d index illegal for panning \n", "C:\\work\\winlib\\Sound.cpp", 1176, sample);
        if (samples[sample].used) {
            if (pan < -10000 || pan > 10000)
                fatal_error(" %s(%d) : attempt at setting buffer %d to pan %dDb\n", "C:\\work\\winlib\\Sound.cpp", 1186, sample, pan);
            long result = samples[sample].buffer->lpVtbl->SetPan(samples[sample].buffer, pan);
            if (result)
                fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1190, sample, ds_error(result));
        }
    }
    return 0;
}
