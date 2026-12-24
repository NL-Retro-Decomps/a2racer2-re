// The renderer's colour constants, red, green and blue from 0 to 1. The file's name is not known,
// nor are the constants': the names are ours. It stands before str.cpp (0x45f1a0) in the game.
#include "spel.h"

// Built like the input library, without /Ob2: each initialiser is a jump to the one that does it.
#pragma auto_inline(off)

// SYNTHETIC: SPEL 0x45ecc0
// $E2
// SYNTHETIC: SPEL 0x45ecd0
// $E1
// GLOBAL: SPEL 0x4eab68
D3DVECTOR colour_black(0, 0, 0);

// SYNTHETIC: SPEL 0x45ecf0
// $E5
// SYNTHETIC: SPEL 0x45ed00
// $E4
// GLOBAL: SPEL 0x4ea888
D3DVECTOR colour_white(1, 1, 1);

// SYNTHETIC: SPEL 0x45ed20
// $E8
// SYNTHETIC: SPEL 0x45ed30
// $E7
// GLOBAL: SPEL 0x4eab58
D3DVECTOR colour_none(0, 0, 0);

// SYNTHETIC: SPEL 0x45ed50
// $E11
// SYNTHETIC: SPEL 0x45ed60
// $E10
// GLOBAL: SPEL 0x4ea4a8
D3DVECTOR colour_dark_grey(0.3f, 0.3f, 0.3f);

// SYNTHETIC: SPEL 0x45ed80
// $E14
// SYNTHETIC: SPEL 0x45ed90
// $E13
// GLOBAL: SPEL 0x4eaae0
D3DVECTOR colour_grey(0.6f, 0.6f, 0.6f);

// SYNTHETIC: SPEL 0x45edb0
// $E17
// SYNTHETIC: SPEL 0x45edc0
// $E16
// GLOBAL: SPEL 0x4ea580
D3DVECTOR colour_light_grey(0.8f, 0.8f, 0.8f);

// SYNTHETIC: SPEL 0x45ede0
// $E20
// SYNTHETIC: SPEL 0x45edf0
// $E19
// GLOBAL: SPEL 0x4ea868
D3DVECTOR colour_full_white(1, 1, 1);

// SYNTHETIC: SPEL 0x45ee10
// $E23
// SYNTHETIC: SPEL 0x45ee20
// $E22
// GLOBAL: SPEL 0x4ea590
D3DVECTOR colour_light_red(1, 0.3f, 0.3f);

// SYNTHETIC: SPEL 0x45ee40
// $E26
// SYNTHETIC: SPEL 0x45ee50
// $E25
// GLOBAL: SPEL 0x4ea878
D3DVECTOR colour_red(1, 0.1f, 0.1f);

// SYNTHETIC: SPEL 0x45ee70
// $E29
// SYNTHETIC: SPEL 0x45ee80
// $E28
// GLOBAL: SPEL 0x4eaac0
D3DVECTOR colour_dark_red(0.8f, 0, 0);

// SYNTHETIC: SPEL 0x45eea0
// $E32
// SYNTHETIC: SPEL 0x45eeb0
// $E31
// GLOBAL: SPEL 0x4eaaa0
D3DVECTOR colour_light_green(0.3f, 1, 0.3f);

// SYNTHETIC: SPEL 0x45eed0
// $E35
// SYNTHETIC: SPEL 0x45eee0
// $E34
// GLOBAL: SPEL 0x4ea9d0
D3DVECTOR colour_green(0.1f, 1, 0.1f);

// SYNTHETIC: SPEL 0x45ef00
// $E38
// SYNTHETIC: SPEL 0x45ef10
// $E37
// GLOBAL: SPEL 0x4ea550
D3DVECTOR colour_dark_green(0, 0.8f, 0);

// SYNTHETIC: SPEL 0x45ef30
// $E41
// SYNTHETIC: SPEL 0x45ef40
// $E40
// GLOBAL: SPEL 0x4eaa80
D3DVECTOR colour_light_blue(0.3f, 0.3f, 1);

// SYNTHETIC: SPEL 0x45ef60
// $E44
// SYNTHETIC: SPEL 0x45ef70
// $E43
// GLOBAL: SPEL 0x4ea970
D3DVECTOR colour_blue(0.1f, 0.1f, 1);

// SYNTHETIC: SPEL 0x45ef90
// $E47
// SYNTHETIC: SPEL 0x45efa0
// $E46
// GLOBAL: SPEL 0x4ea560
D3DVECTOR colour_dark_blue(0, 0, 0.8f);

// SYNTHETIC: SPEL 0x45efc0
// $E50
// SYNTHETIC: SPEL 0x45efd0
// $E49
// GLOBAL: SPEL 0x4eaa90
D3DVECTOR colour_yellow(1, 1, 0);

// SYNTHETIC: SPEL 0x45eff0
// $E53
// SYNTHETIC: SPEL 0x45f000
// $E52
// GLOBAL: SPEL 0x4eaa70
D3DVECTOR colour_brown(0.8f, 0.5f, 0.2f);

// SYNTHETIC: SPEL 0x45f020
// $E56
// SYNTHETIC: SPEL 0x45f030
// $E55
// GLOBAL: SPEL 0x4eaad0
D3DVECTOR colour_purple(0.7f, 0, 1);

// SYNTHETIC: SPEL 0x45f050
// $E59
// SYNTHETIC: SPEL 0x45f060
// $E58
// GLOBAL: SPEL 0x4eaab0
D3DVECTOR colour_pure_red(1, 0, 0);

// SYNTHETIC: SPEL 0x45f080
// $E62
// SYNTHETIC: SPEL 0x45f090
// $E61
// GLOBAL: SPEL 0x4ea570
D3DVECTOR colour_pure_green(0, 1, 0);

// SYNTHETIC: SPEL 0x45f0b0
// $E65
// SYNTHETIC: SPEL 0x45f0c0
// $E64
// GLOBAL: SPEL 0x4ea540
D3DVECTOR colour_pure_blue(0, 0, 1);
