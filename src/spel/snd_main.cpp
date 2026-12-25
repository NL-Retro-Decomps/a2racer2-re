// snd_main.cpp: the samples of the race. The file is named by its __FILE__; the names are ours.
#include "spel.h"

// GLOBAL: SPEL 0x48baf0
extern char sample_names[87][19];
struct ObjectSample {
    int sample;              // +0x00 -1 for none
    int object;              // +0x04 -1 for a free entry
};
// GLOBAL: SPEL 0x4da1b0
extern ObjectSample object_samples[20];
// GLOBAL: SPEL 0x4da254
extern int distance_volume[2501];
// GLOBAL: SPEL 0x4d9ed8
extern int panning[181];

// GLOBAL: SPEL 0x4e65e4
extern int chunks_used;

// FUNCTION: SPEL 0x420740
int get_config_489631();
// FUNCTION: SPEL 0x467dc0
int play_sample(const char *name, int loop);
// FUNCTION: SPEL 0x467950
void set_sample_volume(int sample, int volume);
// FUNCTION: SPEL 0x467a10
void set_sample_panning(int sample, int panning);
// FUNCTION: SPEL 0x4670f0
void stop_sample(int sample);

// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n)
{
    int volume = get_config_489631();
    if (!volume)
        return -1;
    if (n < 0 || n > 86)
        fatal_error("SNDFX sample out of bounds\n");
    int sample = play_sample(sample_names[n], 0);
    set_sample_volume(sample, -500 - volume);
    return sample;
}

// FUNCTION: SPEL 0x428700
int sndfx_loop(int n)
{
    int volume = get_config_489631();
    if (!volume)
        return -1;
    if (n < 0 || n > 86)
        fatal_error("SNDFX sample out of bounds\n");
    int sample = play_sample(sample_names[n], 1);
    set_sample_volume(sample, -500 - volume);
    return sample;
}

// FUNCTION: SPEL 0x428920
void sndfx_place_object_sample(int index, int angle, int distance)
{
    int volume = get_config_489631();
    if (volume) {
        if (index < 0 || index >= 20)
            fatal_error("%s (%d) Illegal value for index object sample: %d!", "C:\\work\\A2racII\\Game\\snd_main.cpp", 502, index);
        if (object_samples[index].object != -1 && object_samples[index].sample != -1) {
            if (distance < 0 || distance > 2500)
                distance = 0;
            set_sample_volume(object_samples[index].sample, distance_volume[distance] - volume);
            int pan = angle + 90;
            if (pan < 0 || pan >= 181)
                fatal_error("%s (%d) Panning incorrect! panning index:%d", "C:\\work\\A2racII\\Game\\snd_main.cpp", 523, pan);
            set_sample_panning(object_samples[index].sample, panning[pan]);
        }
    }
}

// The entry of an object, -1 for none.
inline int find_object_sample(int object)
{
    for (int i = 0; i < 20; i++)
        if (object_samples[i].object == object)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x4289e0
void sndfx_set_object_sample(int object, int sample)
{
    if (sample < 0 || sample >= 86)
        fatal_error("%s (%d) Illegal value given for object sample: %d \nSample does not exist, sndfx_index", "C:\\work\\A2racII\\Game\\snd_main.cpp", 547, sample);
    int i = find_object_sample(object);
    if (i != -1) {
        stop_sample(object_samples[i].sample);
        object_samples[i].sample = -1;
        object_samples[i].object = -1;
    }
    vehicles[object].sample = sample;
}


// FUNCTION: SPEL 0x428780
void sndfx_start_object_sample(int slot, int sample, int object, int angle, int distance, int loop);
// FUNCTION: SPEL 0x467050
int is_sample_playing(int sample);

// 1 when the object's sample is over.
// FUNCTION: SPEL 0x428ac0
int sndfx_update_object_sample(int object, int sample, int angle, int distance, int loop)
{
    if (get_config_489631()) {
        if (sample < 0 || sample >= 86)
            fatal_error("%s (%d) Illegal value given for object sample: %d \nSample does not exist, sndfx_index", "C:\\work\\A2racII\\Game\\snd_main.cpp", 627, sample);
        int i = find_object_sample(object);
        if (distance >= 0 && distance < 2500) {
            if (i == -1) {
                i = find_object_sample(-1);
                if (i == -1)
                    return 1;
                sndfx_start_object_sample(i, sample, object, angle, distance, loop);
            } else
                sndfx_place_object_sample(i, angle, distance);
            if (is_sample_playing(object_samples[i].sample))
                return 0;
            object_samples[i].sample = -1;
            object_samples[i].object = -1;
        } else {
            if (i == -1)
                return 1;
            stop_sample(object_samples[i].sample);
            object_samples[i].sample = -1;
            object_samples[i].object = -1;
        }
    }
    return 1;
}

// FUNCTION: SPEL 0x428a70
void sndfx_stop_object_sample(int object)
{
    int i = find_object_sample(object);
    if (i != -1) {
        stop_sample(object_samples[i].sample);
        object_samples[i].sample = -1;
        object_samples[i].object = -1;
    }
}

// Puts the triggers of the next 20 chunks back to 0 where they are 1.
// FUNCTION: SPEL 0x428de0
void clear_triggers(int object)
{
    int chunk = vehicles[object].chunk;
    if (chunk < 0 || chunk > chunks_used)
        chunk = vehicles[player_object].chunk;
    for (int i = 0; i < 20; i++) {
        int n = wrap_chunk(chunk + i);
        int first = chunks[chunk_map[n]].trigger[0];
        int second = chunks[chunk_map[n]].trigger[1];
        if (first == 1)
            chunks[chunk_map[n]].trigger[0] = 0;
        if (second == 1)
            chunks[chunk_map[n]].trigger[1] = 0;
    }
}
