// gfx_radr.cpp: the radar. The file is named by its __FILE__; the names are ours.

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// GLOBAL: SPEL 0x4ac99c
extern int radar_texture;
// GLOBAL: SPEL 0x48e1c8
extern int radar_texture_0;
// GLOBAL: SPEL 0x48e1d4
extern int radar_texture_1;
// GLOBAL: SPEL 0x4acab0
extern int radar_ready;
// FUNCTION: SPEL 0x41c5a0
void fn_41c5a0();
// FUNCTION: SPEL 0x41cda0
void fn_41cda0();

// FUNCTION: SPEL 0x41cf20
void init_radar()
{
    trace("Entry init_radar\n");
    switch (display_size) {
    case 0:
        radar_texture = radar_texture_0;
        break;
    case 1:
        radar_texture = radar_texture_1;
        break;
    default:
        fatal_error("%s (%d) Illegal value for display resolution! \nValue=%d", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 620, display_size);
    }
    fn_41c5a0();
    fn_41cda0();
    radar_ready = 1;
}
