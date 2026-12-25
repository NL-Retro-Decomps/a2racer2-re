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
    void *slot28;
    long (__stdcall *Lock)(SoundBuffer_ *self, unsigned long from, unsigned long bytes, void **p1, unsigned long *n1, void **p2, unsigned long *n2, unsigned long flags); // +0x2c
    long (__stdcall *Play)(SoundBuffer_ *self, unsigned long a, unsigned long b, unsigned long flags); // +0x30
    long (__stdcall *SetCurrentPosition)(SoundBuffer_ *self, unsigned long position); // +0x34
    long (__stdcall *SetFormat)(SoundBuffer_ *self, const WaveFormat *format);   // +0x38
    long (__stdcall *SetVolume)(SoundBuffer_ *self, long volume);                // +0x3c
    long (__stdcall *SetPan)(SoundBuffer_ *self, long pan);                      // +0x40
    long (__stdcall *SetFrequency)(SoundBuffer_ *self, unsigned long hz);        // +0x44
    long (__stdcall *Stop)(SoundBuffer_ *self);                                  // +0x48
    long (__stdcall *Unlock)(SoundBuffer_ *self, void *p1, unsigned long n1, void *p2, unsigned long n2); // +0x4c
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
    void *slots10[2];
    long (__stdcall *SetCooperativeLevel)(DirectSound_ *self, void *window, unsigned long level); // +0x18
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

struct SoundCard {
    GUID_ id;
    char description[100];
    char name[100];
};
// GLOBAL: SPEL 0x4eac34
extern SoundCard *sound_cards;
// GLOBAL: SPEL 0x49f828
extern int sb16_card;
// GLOBAL: SPEL 0x49f82c
extern int second_sound_card;
// GLOBAL: SPEL 0x4eabd0
extern void *di_window;
struct SoundFormat {
    int rate, bits, stereo, block;
};
// GLOBAL: SPEL 0x49f748
extern SoundFormat sound_formats[14];
// FUNCTION: SPEL 0x466ce0
void find_sound_cards();
// FUNCTION: SPEL 0x47d428
extern "C" long __stdcall DirectSoundCreate(const GUID_ *id, DirectSound_ **sound, void *outer);
// GLOBAL: SPEL 0x4fd42c
extern void *(__stdcall *global_alloc)(int flags, int size);

// Starts the sound with n buffers in a format of the table; 11001 no card, 11002 not this format.
// FUNCTION: SPEL 0x467560
int try_format(int n, int format)
{
    long result;
    find_sound_cards();
    if (sound_ready)
        return 0;
    if (!f_4eac58) {
        if (sb16_card != -1) {
            trace("Attempting to use sb16 driver\n");
            result = DirectSoundCreate(&sound_cards[sb16_card].id, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 811, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Attempting to use sb16 driver succesful\n");
        } else if (second_sound_card != -1) {
            trace("Attempting to use secondary driver\n");
            result = DirectSoundCreate(&sound_cards[second_sound_card].id, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 820, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Attempting to use secondary (unknown) driver succesful\n");
        } else {
            trace("Using default driver\n");
            result = DirectSoundCreate(0, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 828, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Default driver init failure : No sound\n");
        }
    }
    if (!f_4eac5c) {
        result = direct_sound->lpVtbl->SetCooperativeLevel(direct_sound, di_window, 3) != 0;
        if (result) {
            trace(" %s(%d) : error setting the coop level (%s)\n", "C:\\work\\winlib\\Sound.cpp", 839, ds_error(result));
            return 11001;
        }
        f_4eac5c = 1;
    }
    if (!f_4eac60) {
        samples = (Sample *)global_alloc(0x40, n * sizeof(Sample));
        if (!samples)
            fatal_error(" %s(%d) : not enough memory to create sound buffers\n", "C:\\work\\winlib\\Sound.cpp", 847);
        f_4eac60 = 1;
    }
    sample_count = n;
    for (int i = 0; i < n; i++) {
        samples[i].used = 0;
        samples[i].f38 = 0;
        samples[i].in_3d = 0;
    }
    if (format < 0 || format >= 14)
        fatal_error(" %s(%d) : error illegal sound mode selected\n");
    if (format != 14 && !f_4eac64) {
        if (create_primary(sound_formats[format].rate, sound_formats[format].bits, sound_formats[format].block, sound_formats[format].stereo))
            return 11002;
        trace("setting sound format %dHz %dbits %s\n", sound_formats[format].rate, sound_formats[format].bits, sound_formats[format].stereo ? "STEREO" : "MONO");
        f_4eac64 = 1;
    }
    sound_ready = 1;
    return 0;
}

// FUNCTION: SPEL 0x467c30
int load_sample(const char *name, int sample);
// FUNCTION: SPEL 0x467010
SoundBuffer_ *duplicate_buffer(SoundBuffer_ *buffer);

// Plays a sample from its file; a second buffer when it plays already. Flag 4: do not throw it out.
// FUNCTION: SPEL 0x467fe0
int play_sample_at_volume(const char *name, int volume, int flags)
{
    int i, first, playing;
    if (!sound_ready)
        return -1;
    i = find_sample(name, 0, 0, 0);
    if (i == -1) {
        i = find_free_sample(0);
        if (i == -1)
            i = drop_sample(-1);
        trace("new buffer used %d\n", i);
        if (load_sample(name, i))
            return -1;
        samples[i].used = 1;
        strcpy(samples[i].name, name);
    } else {
        first = i;
        playing = 1;
        if (is_sample_playing(i)) {
            i = find_sample(name, 0, i + 1, playing);
            if (i == -1) {
                i = find_free_sample(0);
                if (i == -1)
                    i = drop_sample(first);
                playing = 0;
            }
        }
        if (!playing) {
            if (i == first)
                fatal_error(" %s(%d) : duplicate buffers\n", "C:\\work\\winlib\\Sound.cpp", 1509);
            trace("duplicate used %d\n", i);
            samples[i].used = 1;
            strcpy(samples[i].name, name);
            samples[i].buffer = duplicate_buffer(samples[first].buffer);
        }
    }
    if (flags & 4) {
        samples[i].f38 = 1000000;
        flags -= 4;
    } else
        samples[i].f38++;
    if (!is_sample_playing(i)) {
        set_sample_volume(i, volume);
        long result = samples[i].buffer->lpVtbl->Play(samples[i].buffer, 0, 0, flags);
        if (result)
            fatal_error(" %s(%d) : error playing sound %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1530, i, ds_error(result));
    }
    trace("playing %s buffer %d\n", name, i);
    return i;
}

struct FILE_;
extern "C" unsigned int __cdecl fread(void *to, unsigned int size, unsigned int count, FILE_ *file);
// FUNCTION: SPEL 0x46d780
int seek_resource(FILE_ *file, long offset, int from);
// FUNCTION: SPEL 0x46d8e0
FILE_ *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE_ *file);

// Fills a sample's buffer from a file, from an offset or, with -1, from where the file is.
// FUNCTION: SPEL 0x467af0
int load_sample_data(int sample, FILE_ *file, int bytes, int offset)
{
    void *p1, *p2;
    unsigned long n1, n2;
    if (offset != -1 && seek_resource(file, offset, 0))
        return 1001;
    long result = samples[sample].buffer->lpVtbl->Lock(samples[sample].buffer, 0, bytes, &p1, &n1, &p2, &n2, 1);
    if (result)
        fatal_error(" %s(%d) : error locking sound buffer (%d) (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1258, sample, ds_error(result));
    if (n1 > 0 && fread(p1, n1, 1, file) != 1)
        return 1001;
    if (n2 > 0 && fread(p2, n2, 1, file) != 1)
        return 1001;
    result = samples[sample].buffer->lpVtbl->Unlock(samples[sample].buffer, p1, n1, p2, n2);
    if (result)
        fatal_error(" %s(%d) : error unlocking sound buffer (%d) (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1277, sample, ds_error(result));
    return 0;
}

// The start of a .WAV file.
struct WavHeader {
    char pad00[0x16];
    short channels;          // +0x16
    int rate;                // +0x18
    char pad1c[4];
    short block;             // +0x20
    short bits;              // +0x22
    char pad24[4];
    int bytes;               // +0x28 the samples' length
};

// Loads a .WAV file into a sample's buffer; 0 when it could.
// FUNCTION: SPEL 0x467c30
int load_sample(const char *name, int sample)
{
    WavHeader header;
    if (sound_ready) {
        FILE_ *file = open_resource(name);
        if (!file) {
            trace("[%s]\n", name);
            return 1000;
        }
        if (fread(&header, sizeof(header), 1, file) != 1) {
            close_resource(file);
            return 1001;
        }
        int bytes = header.bytes;
        int stereo = header.channels > 1;
        trace("file        : %s\n", name);
        trace("bufferlength:%d\n", bytes);
        trace("samplerate  :%d\n", header.rate);
        trace("bpps        :%d\n", header.bits);
        trace("align       :%d stereo %d\n", header.block, stereo);
        samples[sample].f3c = bytes;
        if (!samples[sample].in_3d) {
            samples[sample].buffer = create_buffer(bytes, header.rate, header.bits, header.block, stereo);
            if (!samples[sample].buffer)
                return 2000;
        } else {
            if (create_3d_buffer(&samples[sample].buffer, &samples[sample].buffer3d, bytes, header.rate, header.bits, header.block, stereo))
                return 2000;
        }
        load_sample_data(sample, file, bytes, sizeof(header));
        close_resource(file);
    }
    return 0;
}

// Plays a sample from its file; a second buffer when it plays already. Flag 4: do not throw it out.
// FUNCTION: SPEL 0x467dc0
int play_sample(const char *name, int flags)
{
    int i, first, playing;
    if (!sound_ready)
        return -1;
    i = find_sample(name, 0, 0, 0);
    if (i == -1) {
        i = find_free_sample(0);
        if (i == -1)
            i = drop_sample(-1);
        trace("new buffer used %d\n", i);
        if (load_sample(name, i))
            return -1;
        samples[i].used = 1;
        strcpy(samples[i].name, name);
    } else {
        first = i;
        playing = 1;
        if (is_sample_playing(i)) {
            i = find_sample(name, 0, i + 1, playing);
            if (i == -1) {
                i = find_free_sample(0);
                if (i == -1)
                    i = drop_sample(first);
                playing = 0;
            }
        }
        if (!playing) {
            if (i == first)
                fatal_error(" %s(%d) : duplicate buffers\n", "C:\\work\\winlib\\Sound.cpp", 1425);
            trace("duplicate used %d\n", i);
            samples[i].used = 1;
            strcpy(samples[i].name, name);
            samples[i].buffer = duplicate_buffer(samples[first].buffer);
        }
    }
    if (flags & 4) {
        samples[i].f38 = 1000000;
        flags -= 4;
    } else
        samples[i].f38++;
    if (!is_sample_playing(i)) {
        long result = samples[i].buffer->lpVtbl->Play(samples[i].buffer, 0, 0, flags);
        if (result)
            fatal_error(" %s(%d) : error playing sound %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1445, i, ds_error(result));
    }
    trace("playing %s buffer %d\n", name, i);
    return i;
}
