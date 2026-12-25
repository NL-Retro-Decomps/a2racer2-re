// plr_twk.cpp: the menu that tunes the player's car while driving (Tab). The file's name is not
// known; this one and the functions' names are ours.
#include <stdio.h>
#include "spel.h"

// FUNCTION: SPEL 0x466420
void draw_font_text(int font, int x, int y, const char *text, ...);
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// GLOBAL: SPEL 0x4a7074
int tweak_screen;

// FUNCTION: SPEL 0x4116e0
void clear_text_lines();

// The roll spring and how much the car rolls in a bend. Plus and minus change a value, Space ends it.
// FUNCTION: SPEL 0x411710
int tweak_roll()
{
    int y = 50;
    while (is_key_down(32))
        ;
    int line;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "  Rolhoek factoren");
    draw_font_text(0, 10, 50, "  1. Rolhoek versterking");
    draw_font_text(0, 10, 70, "  2. Rolhoek demping");
    draw_font_text(0, 10, 90, "  3. Rolhoek factor");
    draw_font_text(0, 10, 110, "  4. Hoofdmenu");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > 110)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = 110;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    int item = (y - 30) / 20;
    if (item == 4)
        return 0;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    while (!is_key_down(32)) {
        switch (item) {
        case 1:
            if (is_key_down(107)) {
                car_tweaks[player_car].field[29] -= -0.1f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                car_tweaks[player_car].field[29] -= 0.1f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Rolhoek versterking");
            draw_font_text(0, 10, 50, "%3.3f", car_tweaks[player_car].field[29]);
            break;
        case 2:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].roll_damping -= -0.5f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].roll_damping -= 0.5f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Rolhoek demping");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].roll_damping);
            break;
        case 3:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].roll_factor -= -1.0f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].roll_factor -= 1.0f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Rolhoek Factor");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].roll_factor);
            break;
        }
    }
    while (is_key_down(32))
        ;
    return 7;
}

// The pitch spring. The game names its items after the roll.
// FUNCTION: SPEL 0x411bd0
int tweak_pitch()
{
    int y = 50;
    while (is_key_down(32))
        ;
    int line;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "  Pitchhoek factoren");
    draw_font_text(0, 10, 50, "  1. Rolhoek demping");
    draw_font_text(0, 10, 70, "  2. Rolhoek factor");
    draw_font_text(0, 10, 90, "  3. Hoofdmenu");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > 90)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = 90;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    int item = (y - 30) / 20;
    if (item == 3)
        return 0;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    while (!is_key_down(32)) {
        switch (item) {
        case 1:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].pitch_damping -= -0.5f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].pitch_damping -= 0.5f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Pitchhoek demping");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].pitch_damping);
            break;
        case 2:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].pitch_factor -= -1.0f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].pitch_factor -= 1.0f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Pitchhoek Factor");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].pitch_factor);
            break;
        }
    }
    while (is_key_down(32))
        ;
    return 8;
}

// The height spring.
// FUNCTION: SPEL 0x411fb0
int tweak_height()
{
    int y = 50;
    while (is_key_down(32))
        ;
    int line;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "  Hoogte factoren");
    draw_font_text(0, 10, 50, "  1. Hoogte demping");
    draw_font_text(0, 10, 70, "  2. Hoogte factor");
    draw_font_text(0, 10, 90, "  3. Hoofdmenu");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > 90)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = 90;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    int item = (y - 30) / 20;
    if (item == 3)
        return 0;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    while (!is_key_down(32)) {
        switch (item) {
        case 1:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].height_damping -= -0.5f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].height_damping -= 0.5f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Hoogte demping");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].height_damping);
            break;
        case 2:
            if (is_key_down(107)) {
                suspension_tweaks[player_car].height_factor -= -1.0f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                suspension_tweaks[player_car].height_factor -= 1.0f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Hoogte Factor");
            draw_font_text(0, 10, 50, "%3.3f", suspension_tweaks[player_car].height_factor);
            break;
        }
    }
    while (is_key_down(32))
        ;
    return 9;
}

// The highest speed of each gear.
// FUNCTION: SPEL 0x412390
void tweak_top_speeds()
{
    int y = 50;
    while (is_key_down(32))
        ;
    int last = gearbox_upgrade ? 170 : 150;
    int line;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "  Top snelheden/versnelling");
    draw_font_text(0, 10, 50, "  1. 1e versnelling");
    draw_font_text(0, 10, 70, "  2. 2e versnelling");
    draw_font_text(0, 10, 90, "  3. 3e versnelling");
    draw_font_text(0, 10, 110, "  4. 4e versnelling");
    draw_font_text(0, 10, 130, "  5. 5e versnelling");
    draw_font_text(0, 10, 150, "  6. Hoofdmenu");
    draw_font_text(0, 10, 170, "  7. 6e versnelling");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > last)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = last;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    int gear = (y - 30) / 20;
    if (gear != 6) {
        if (gear == 7)
            gear = 6;
        for (line = 10; line <= 270; line += 20)
            draw_font_text(0, 10, line, "                                                              ");
        while (!is_key_down(32)) {
            if (is_key_down(107)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear + 11] -= -1.0f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear + 11] -= 1.0f;
                while (is_key_down(109))
                    ;
            }
            if (is_key_down(39)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear + 11] -= -10.0f;
                while (is_key_down(39))
                    ;
            }
            if (is_key_down(37)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear + 11] -= 10.0f;
                while (is_key_down(37))
                    ;
            }
            draw_font_text(0, 10, 10, "Bak: %d Acceleratie: %d", gearbox_upgrade, gear + 1);
            draw_font_text(0, 10, 50, "Snelheid: %3.3f", car_tweaks[player_car].field[gearbox_upgrade * 6 + gear + 11]);
        }
    } else
        tweak_screen = 0;
    while (is_key_down(32))
        ;
}

// The acceleration of each gear.
// FUNCTION: SPEL 0x412820
void tweak_acceleration()
{
    int y = 50;
    while (is_key_down(32))
        ;
    int last = gearbox_upgrade ? 170 : 150;
    int line;
    for (line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "  Acceleratie constanten");
    draw_font_text(0, 10, 50, "  1. 1e versnelling");
    draw_font_text(0, 10, 70, "  2. 2e versnelling");
    draw_font_text(0, 10, 90, "  3. 3e versnelling");
    draw_font_text(0, 10, 110, "  4. 4e versnelling");
    draw_font_text(0, 10, 130, "  5. 5e versnelling");
    draw_font_text(0, 10, 150, "  6. Hoofdmenu");
    draw_font_text(0, 10, 170, "  7. 6e versnelling");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > last)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = last;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    int gear = (y - 30) / 20;
    if (gear != 6) {
        if (gear == 7)
            gear = 6;
        for (line = 10; line <= 270; line += 20)
            draw_font_text(0, 10, line, "                                                              ");
        while (!is_key_down(32)) {
            if (is_key_down(107)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear - 1] -= -0.05f;
                while (is_key_down(107))
                    ;
            }
            if (is_key_down(109)) {
                car_tweaks[player_car].field[gearbox_upgrade * 6 + gear - 1] -= 0.05f;
                while (is_key_down(109))
                    ;
            }
            draw_font_text(0, 10, 10, "Bak: %d Acceleratie: %d", gearbox_upgrade, gear + 1);
            draw_font_text(0, 10, 50, "Waarde: %3.3f", car_tweaks[player_car].field[gearbox_upgrade * 6 + gear - 1]);
        }
    } else
        tweak_screen = 0;
    while (is_key_down(32))
        ;
}

// Draws the main menu and waits for a choice with the arrow keys, by Space or Tab: 1..12.
// FUNCTION: SPEL 0x412c00
int tweak_menu()
{
    int y = 50;
    for (int line = 10; line <= 270; line += 20)
        draw_font_text(0, 10, line, "                                                              ");
    draw_font_text(0, 10, 10, "   Tweak Menu");
    draw_font_text(0, 10, 50, "   1. Acceleratie constanten");
    draw_font_text(0, 10, 70, "   2. Max. snelheid/versnelling");
    draw_font_text(0, 10, 90, "   3. Schakelpunt vooruit");
    draw_font_text(0, 10, 110, "   4. Schakelpunt achteruit");
    draw_font_text(0, 10, 130, "   5. Remkracht");
    draw_font_text(0, 10, 150, "   6. Afremmen op motor");
    draw_font_text(0, 10, 170, "   7. Rolhoek factoren");
    draw_font_text(0, 10, 190, "   8. Pitch factoren");
    draw_font_text(0, 10, 210, "   9. Hoogte factoren");
    draw_font_text(0, 10, 230, "  10. Stuursnelheid");
    draw_font_text(0, 10, 250, "  11. Opslaan");
    draw_font_text(0, 10, 270, "  12. Stoppen");
    draw_font_text(0, 10, 50, ">");
    while (!is_key_down(32) && !is_key_down(9)) {
        if (is_key_down(40)) {
            draw_font_text(0, 10, y, "  ");
            y += 20;
            if (y > 270)
                y = 50;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(40))
                ;
        }
        if (is_key_down(38)) {
            draw_font_text(0, 10, y, "  ");
            y -= 20;
            if (y < 50)
                y = 270;
            draw_font_text(0, 10, y, ">");
            while (is_key_down(38))
                ;
        }
    }
    while (is_key_down(32))
        ;
    while (is_key_down(9))
        ;
    return (y - 30) / 20;
}

// The menu itself: one screen at a time, until Space or item 12. Item 11 writes CARS.DAT.
// FUNCTION: SPEL 0x412e90
void tweak_car()
{
    int line;
    while (is_key_down(9))
        ;
    while (!is_key_down(32)) {
        switch (tweak_screen) {
        case 0:
            tweak_screen = tweak_menu();
            break;
        case 1:
            tweak_acceleration();
            break;
        case 2:
            tweak_top_speeds();
            break;
        case 3:
            for (line = 10; line <= 270; line += 20)
                draw_font_text(0, 10, line, "                                                              ");
            while (is_key_down(32))
                ;
            draw_font_text(0, 10, 10, "Punt vooruitschakelen");
            while (!is_key_down(32)) {
                if (is_key_down(107)) {
                    car_tweaks[player_car].field[24] -= -0.1f;
                    while (is_key_down(107))
                        ;
                }
                if (is_key_down(109)) {
                    car_tweaks[player_car].field[24] -= 0.1f;
                    while (is_key_down(109))
                        ;
                }
                draw_font_text(0, 10, 50, "Schakelpunt: %3.3f", car_tweaks[player_car].field[24]);
            }
            while (is_key_down(32))
                ;
            tweak_screen = 0;
            break;
        case 4:
            for (line = 10; line <= 270; line += 20)
                draw_font_text(0, 10, line, "                                                              ");
            while (is_key_down(32))
                ;
            draw_font_text(0, 10, 10, "Punt terugschakelen");
            while (!is_key_down(32)) {
                if (is_key_down(107)) {
                    car_tweaks[player_car].field[25] -= -0.1f;
                    while (is_key_down(107))
                        ;
                }
                if (is_key_down(109)) {
                    car_tweaks[player_car].field[25] -= 0.1f;
                    while (is_key_down(109))
                        ;
                }
                draw_font_text(0, 10, 50, "Schakelpunt: %3.3f", car_tweaks[player_car].field[25]);
            }
            while (is_key_down(32))
                ;
            tweak_screen = 0;
            break;
        case 5:
            for (line = 10; line <= 270; line += 20)
                draw_font_text(0, 10, line, "                                                              ");
            while (is_key_down(32))
                ;
            draw_font_text(0, 10, 10, "Remkracht");
            while (!is_key_down(32)) {
                if (is_key_down(107)) {
                    car_tweaks[player_car].field[27] -= -0.1f;
                    while (is_key_down(107))
                        ;
                }
                if (is_key_down(109)) {
                    car_tweaks[player_car].field[27] -= 0.1f;
                    while (is_key_down(109))
                        ;
                }
                draw_font_text(0, 10, 50, "Remkracht: %3.3f", car_tweaks[player_car].field[27]);
            }
            while (is_key_down(32))
                ;
            tweak_screen = 0;
            break;
        case 6:
            clear_text_lines();
            while (is_key_down(32))
                ;
            draw_font_text(0, 10, 10, "Afremmen motor");
            while (!is_key_down(32)) {
                if (is_key_down(107)) {
                    car_tweaks[player_car].field[28] -= -0.5f;
                    while (is_key_down(107))
                        ;
                }
                if (is_key_down(109)) {
                    car_tweaks[player_car].field[28] -= 0.5f;
                    while (is_key_down(109))
                        ;
                }
                draw_font_text(0, 10, 50, "Motor vertraging: %3.3f", car_tweaks[player_car].field[28]);
            }
            while (is_key_down(32))
                ;
            tweak_screen = 0;
            break;
        case 7:
            tweak_screen = tweak_roll();
            break;
        case 8:
            tweak_screen = tweak_pitch();
            break;
        case 9:
            tweak_screen = tweak_height();
            break;
        case 10:
            clear_text_lines();
            while (is_key_down(32))
                ;
            draw_font_text(0, 10, 10, "Draaihoek");
            while (!is_key_down(32)) {
                if (is_key_down(107)) {
                    car_tweaks[player_car].field[30] -= -0.1f;
                    while (is_key_down(107))
                        ;
                }
                if (is_key_down(109)) {
                    car_tweaks[player_car].field[30] -= 0.1f;
                    while (is_key_down(109))
                        ;
                }
                draw_font_text(0, 10, 50, "Draaihoek: %3.3f", car_tweaks[player_car].field[30]);
            }
            while (is_key_down(32))
                ;
            tweak_screen = 0;
            break;
        case 11: {
            FILE *f = fopen("CARS.DAT", "wb");
            if (f) {
                fwrite(car_tweaks, 124, 10, f);
                fwrite(suspension_tweaks, 24, 10, f);
                fclose(f);
            }
            while (is_key_down(32))
                ;
            while (is_key_down(9))
                ;
            tweak_screen = 0;
            break;
        }
        case 12:
            while (is_key_down(32))
                ;
            while (is_key_down(9))
                ;
            tweak_screen = 0;
            return;
        }
    }
}
