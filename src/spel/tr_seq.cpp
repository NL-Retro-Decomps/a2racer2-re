// tr_seq.cpp: two small ones between the trigger handlers. The file's name is not known; this one
// and the functions' names are ours.

typedef void (*sequence_step)();
// FUNCTION: SPEL 0x416760
void add_sequence(int steps, sequence_step begin, sequence_step tick, sequence_step end);
// FUNCTION: SPEL 0x415990
void sequence_none();
// FUNCTION: SPEL 0x4157e0
void sequence_5_tick();
// FUNCTION: SPEL 0x431bf0
void menu_anim_lores();
// FUNCTION: SPEL 0x431ce0
void menu_anim_hires();
// FUNCTION: SPEL 0x4670f0
void stop_sample(int sample);
// Discoveries, "0x4d9a70 is the lores flag".
// GLOBAL: SPEL 0x4d9a70
extern int lores;

// FUNCTION: SPEL 0x428760
void stop_if_playing(int sample)
{
    if (sample != -1)
        stop_sample(sample);
}

// FUNCTION: SPEL 0x429ab0
void start_sequence_5()
{
    add_sequence(5, sequence_none, sequence_5_tick, sequence_none);
}

// FUNCTION: SPEL 0x42b0e0
void menu_anim()
{
    if (lores)
        menu_anim_lores();
    else
        menu_anim_hires();
}
