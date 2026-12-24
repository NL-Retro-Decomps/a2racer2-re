// gm_init.cpp: ends a race. The file's name is in the game's messages; that these stand in it is
// not known, and the names are ours.

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// FUNCTION: SPEL 0x422d30
void exit_race();
// FUNCTION: SPEL 0x448960
void exit_damages();
// FUNCTION: SPEL 0x4219a0
void fn_4219a0();
// FUNCTION: SPEL 0x41bda0
int free_anims();
// FUNCTION: SPEL 0x42b0e0
void menu_anim();
// FUNCTION: SPEL 0x417810
void fn_417810();
// FUNCTION: SPEL 0x415990
void sequence_none();
// FUNCTION: SPEL 0x410bb0
void fn_410bb0();
// FUNCTION: SPEL 0x416590
void fn_416590();
// FUNCTION: SPEL 0x41e830
void free_sky();
// FUNCTION: SPEL 0x441ee0
void fn_441ee0();
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aa70
void write_ini_value_setting(const char *section, const char *name, int value);
// FUNCTION: SPEL 0x422ec0
void fn_422ec0();
// FUNCTION: SPEL 0x422d40
void fn_422d40();
// FUNCTION: SPEL 0x422c10
void fn_422c10();

// FUNCTION: SPEL 0x421af0
void exit_game()
{
    exit_race();
    exit_damages();
    fn_4219a0();
    free_anims();
    menu_anim();
    fn_417810();
    sequence_none();
    sequence_none();
    fn_410bb0();
    fn_416590();
    if (!no_sky)
        free_sky();
    fn_441ee0();
}

// FUNCTION: SPEL 0x421b40
void write_not_finished()
{
    open_ini("GAME.INI");
    write_ini_value_setting("PLAYER", "finished", 0);
}

// FUNCTION: SPEL 0x422d30
void exit_race()
{
    fn_422ec0();
    fn_422d40();
    fn_422c10();
}
