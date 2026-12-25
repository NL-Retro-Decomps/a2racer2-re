// txt_vbrd.cpp: the picture of the speed limit on the signs. The file is named by its __FILE__.
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9aa4
extern int f_4d9aa4;
// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int anim, int frame);

// FUNCTION: SPEL 0x42b190
void show_limit_sign(int zone)
{
    if (f_4d9aa4) {
        switch (zone) {
        case 4:
            blit_anim_frame_to_texture(7, 0);
            break;
        case 3:
            blit_anim_frame_to_texture(7, 1);
            break;
        case 0:
            blit_anim_frame_to_texture(7, 2);
            break;
        case 1:
            blit_anim_frame_to_texture(7, 3);
            break;
        case 2:
            blit_anim_frame_to_texture(7, 4);
            break;
        default:
            fatal_error("%s (%d) Unknown speed zone:%d!", "C:\\work\\A2racII\\Game\\txt_vbrd.cpp", 69, zone);
            break;
        }
    }
}
