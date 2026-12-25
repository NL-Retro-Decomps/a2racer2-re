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
void release_anim_config();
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

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9a74
extern int etappe;
// FUNCTION: SPEL 0x42b550
void release_set0();
// FUNCTION: SPEL 0x42b8f0
void release_set1();
// FUNCTION: SPEL 0x42bc90
void release_set2();
// FUNCTION: SPEL 0x42c030
void release_set3();
// FUNCTION: SPEL 0x42c3d0
void release_set4();
// FUNCTION: SPEL 0x42c770
void release_set5();
// FUNCTION: SPEL 0x42cb10
void release_set6();
// FUNCTION: SPEL 0x42ceb0
void release_set7();
// FUNCTION: SPEL 0x42d250
void release_set8();
// FUNCTION: SPEL 0x42d5f0
void release_set9();
// FUNCTION: SPEL 0x42d990
void release_set10();
// FUNCTION: SPEL 0x42dd30
void release_set11();
// FUNCTION: SPEL 0x42e0d0
void release_set12();
// FUNCTION: SPEL 0x42e470
void release_set13();
// FUNCTION: SPEL 0x42e810
void release_set14();
// FUNCTION: SPEL 0x42ebb0
void release_set15();
// FUNCTION: SPEL 0x42ef50
void release_set16();
// FUNCTION: SPEL 0x42f2f0
void release_set17();
// FUNCTION: SPEL 0x42f690
void release_set18();
// FUNCTION: SPEL 0x42fa30
void release_set19();
// FUNCTION: SPEL 0x42fdd0
void release_set20();
// FUNCTION: SPEL 0x430170
void release_set21();
// FUNCTION: SPEL 0x430510
void release_set22();
// FUNCTION: SPEL 0x4308b0
void release_set23();
// FUNCTION: SPEL 0x430c50
void release_set24();
// FUNCTION: SPEL 0x430ff0
void release_set25();
// FUNCTION: SPEL 0x431390
void release_set26();

// Frees the sets of animations that the stage uses.
// FUNCTION: SPEL 0x4219a0
void release_anim_config()
{
    trace("release_anim_config\n");
    if (!f_4d9aac) {
        release_set1();
        release_set2();
    } else
        release_set0();
    switch (etappe) {
    case 0:
    case 6:
        if (!f_4d9aac) {
            release_set10();
            release_set11();
            release_set7();
            release_set8();
        } else {
            release_set9();
            release_set6();
        }
        break;
    case 1:
        if (!f_4d9aac) {
            release_set13();
            release_set14();
            release_set4();
            release_set5();
        } else {
            release_set12();
            release_set3();
        }
        break;
    case 2:
        if (!f_4d9aac) {
            release_set16();
            release_set17();
            release_set7();
            release_set8();
        } else {
            release_set15();
            release_set6();
        }
        break;
    case 3:
        if (!f_4d9aac) {
            release_set19();
            release_set20();
            release_set4();
            release_set5();
        } else {
            release_set18();
            release_set3();
        }
        break;
    case 4:
        if (!f_4d9aac) {
            release_set22();
            release_set23();
            release_set7();
            release_set8();
        } else {
            release_set21();
            release_set6();
        }
        break;
    case 5:
        if (!f_4d9aac) {
            release_set25();
            release_set26();
            release_set4();
            release_set5();
        } else {
            release_set24();
            release_set3();
        }
        break;
    }
}

// FUNCTION: SPEL 0x421af0
void exit_game()
{
    exit_race();
    exit_damages();
    release_anim_config();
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
