// tr_vbord.cpp: the traffic signs' triggers ("verkeersbord", a traffic sign). Trigger handlers 22
// to 39 (discoveries): each shows one sign's picture on the highway stages. The file is named by
// its __FILE__.
#include "spel.h"

// Draws a frame of an animation to a texture (discoveries).
// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int animation, int frame);

// The two sets of signs, by stage; the animations are numbered 8 to 13. The names are ours.
inline void show_sign(int frame)
{
    int animation;
    switch (etappe) {
    case 1:
        animation = 8;
        break;
    case 3:
        animation = 9;
        break;
    case 5:
        animation = 10;
        break;
    default:
#line 51
        fatal_error("%s (%d) Illegal trigger called! \nTrigger is only used for highway tracks! \nEtappe:%d", __FILE__, __LINE__, etappe);
        animation = 0;
        break;
    }
    blit_anim_frame_to_texture(animation, frame);
}

inline void show_sign_2(int frame)
{
    int animation;
    switch (etappe) {
    case 1:
        animation = 11;
        break;
    case 3:
        animation = 12;
        break;
    case 5:
        animation = 13;
        break;
    default:
#line 131
        fatal_error("%s (%d) Illegal trigger called! \nTrigger is only used for highway tracks! \nEtappe:%d", __FILE__, __LINE__, etappe);
        animation = 0;
        break;
    }
    blit_anim_frame_to_texture(animation, frame);
}

// The eighteen handlers. The names are ours.
// FUNCTION: SPEL 0x42a640
void trigger_sign_0()
{
    show_sign(0);
}

// FUNCTION: SPEL 0x42a6b0
void trigger_sign_1()
{
    show_sign(1);
}

// FUNCTION: SPEL 0x42a720
void trigger_sign_2()
{
    show_sign(2);
}

// FUNCTION: SPEL 0x42a790
void trigger_sign_3()
{
    show_sign(3);
}

// FUNCTION: SPEL 0x42a800
void trigger_sign_4()
{
    show_sign(4);
}

// FUNCTION: SPEL 0x42a870
void trigger_sign_5()
{
    show_sign(5);
}

// FUNCTION: SPEL 0x42a8e0
void trigger_sign_6()
{
    show_sign(6);
}

// FUNCTION: SPEL 0x42a950
void trigger_sign_7()
{
    show_sign(7);
}

// FUNCTION: SPEL 0x42a9c0
void trigger_sign_8()
{
    show_sign(8);
}

// FUNCTION: SPEL 0x42aa30
void trigger_sign_9()
{
    show_sign_2(0);
}

// FUNCTION: SPEL 0x42aaa0
void trigger_sign_10()
{
    show_sign_2(1);
}

// FUNCTION: SPEL 0x42ab10
void trigger_sign_11()
{
    show_sign_2(2);
}

// FUNCTION: SPEL 0x42ab80
void trigger_sign_12()
{
    show_sign_2(3);
}

// FUNCTION: SPEL 0x42abf0
void trigger_sign_13()
{
    show_sign_2(4);
}

// FUNCTION: SPEL 0x42ac60
void trigger_sign_14()
{
    show_sign_2(5);
}

// FUNCTION: SPEL 0x42acd0
void trigger_sign_15()
{
    show_sign_2(6);
}

// FUNCTION: SPEL 0x42ad40
void trigger_sign_16()
{
    show_sign_2(7);
}

// FUNCTION: SPEL 0x42adb0
void trigger_sign_17()
{
    show_sign_2(8);
}
