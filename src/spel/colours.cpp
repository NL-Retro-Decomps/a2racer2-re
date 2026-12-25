// The renderer's colour constants, red, green and blue from 0 to 1. The file's name is not known,
// nor are the constants': the names are ours. It stands before str.cpp (0x45f1a0) in the game.
#include "spel.h"

// Built like the input library, without /Ob2: each initialiser is a jump to the one that does it.
#pragma auto_inline(off)

// SYNTHETIC: SPEL 0x45ecc0
// $E10
// SYNTHETIC: SPEL 0x45ecd0
// $E9
// GLOBAL: SPEL 0x4eab68
D3DVECTOR colour_black(0, 0, 0);

// SYNTHETIC: SPEL 0x45ecf0
// $E13
// SYNTHETIC: SPEL 0x45ed00
// $E12
// GLOBAL: SPEL 0x4ea888
D3DVECTOR colour_white(1, 1, 1);

// SYNTHETIC: SPEL 0x45ed20
// $E16
// SYNTHETIC: SPEL 0x45ed30
// $E15
// GLOBAL: SPEL 0x4eab58
D3DVECTOR colour_none(0, 0, 0);

// SYNTHETIC: SPEL 0x45ed50
// $E19
// SYNTHETIC: SPEL 0x45ed60
// $E18
// GLOBAL: SPEL 0x4ea4a8
D3DVECTOR colour_dark_grey(0.3f, 0.3f, 0.3f);

// SYNTHETIC: SPEL 0x45ed80
// $E22
// SYNTHETIC: SPEL 0x45ed90
// $E21
// GLOBAL: SPEL 0x4eaae0
D3DVECTOR colour_grey(0.6f, 0.6f, 0.6f);

// SYNTHETIC: SPEL 0x45edb0
// $E25
// SYNTHETIC: SPEL 0x45edc0
// $E24
// GLOBAL: SPEL 0x4ea580
D3DVECTOR colour_light_grey(0.8f, 0.8f, 0.8f);

// SYNTHETIC: SPEL 0x45ede0
// $E28
// SYNTHETIC: SPEL 0x45edf0
// $E27
// GLOBAL: SPEL 0x4ea868
D3DVECTOR colour_full_white(1, 1, 1);

// SYNTHETIC: SPEL 0x45ee10
// $E31
// SYNTHETIC: SPEL 0x45ee20
// $E30
// GLOBAL: SPEL 0x4ea590
D3DVECTOR colour_light_red(1, 0.3f, 0.3f);

// SYNTHETIC: SPEL 0x45ee40
// $E34
// SYNTHETIC: SPEL 0x45ee50
// $E33
// GLOBAL: SPEL 0x4ea878
D3DVECTOR colour_red(1, 0.1f, 0.1f);

// SYNTHETIC: SPEL 0x45ee70
// $E37
// SYNTHETIC: SPEL 0x45ee80
// $E36
// GLOBAL: SPEL 0x4eaac0
D3DVECTOR colour_dark_red(0.8f, 0, 0);

// SYNTHETIC: SPEL 0x45eea0
// $E40
// SYNTHETIC: SPEL 0x45eeb0
// $E39
// GLOBAL: SPEL 0x4eaaa0
D3DVECTOR colour_light_green(0.3f, 1, 0.3f);

// SYNTHETIC: SPEL 0x45eed0
// $E43
// SYNTHETIC: SPEL 0x45eee0
// $E42
// GLOBAL: SPEL 0x4ea9d0
D3DVECTOR colour_green(0.1f, 1, 0.1f);

// SYNTHETIC: SPEL 0x45ef00
// $E46
// SYNTHETIC: SPEL 0x45ef10
// $E45
// GLOBAL: SPEL 0x4ea550
D3DVECTOR colour_dark_green(0, 0.8f, 0);

// SYNTHETIC: SPEL 0x45ef30
// $E49
// SYNTHETIC: SPEL 0x45ef40
// $E48
// GLOBAL: SPEL 0x4eaa80
D3DVECTOR colour_light_blue(0.3f, 0.3f, 1);

// SYNTHETIC: SPEL 0x45ef60
// $E52
// SYNTHETIC: SPEL 0x45ef70
// $E51
// GLOBAL: SPEL 0x4ea970
D3DVECTOR colour_blue(0.1f, 0.1f, 1);

// SYNTHETIC: SPEL 0x45ef90
// $E55
// SYNTHETIC: SPEL 0x45efa0
// $E54
// GLOBAL: SPEL 0x4ea560
D3DVECTOR colour_dark_blue(0, 0, 0.8f);

// SYNTHETIC: SPEL 0x45efc0
// $E58
// SYNTHETIC: SPEL 0x45efd0
// $E57
// GLOBAL: SPEL 0x4eaa90
D3DVECTOR colour_yellow(1, 1, 0);

// SYNTHETIC: SPEL 0x45eff0
// $E61
// SYNTHETIC: SPEL 0x45f000
// $E60
// GLOBAL: SPEL 0x4eaa70
D3DVECTOR colour_brown(0.8f, 0.5f, 0.2f);

// SYNTHETIC: SPEL 0x45f020
// $E64
// SYNTHETIC: SPEL 0x45f030
// $E63
// GLOBAL: SPEL 0x4eaad0
D3DVECTOR colour_purple(0.7f, 0, 1);

// SYNTHETIC: SPEL 0x45f050
// $E67
// SYNTHETIC: SPEL 0x45f060
// $E66
// GLOBAL: SPEL 0x4eaab0
D3DVECTOR colour_pure_red(1, 0, 0);

// SYNTHETIC: SPEL 0x45f080
// $E70
// SYNTHETIC: SPEL 0x45f090
// $E69
// GLOBAL: SPEL 0x4ea570
D3DVECTOR colour_pure_green(0, 1, 0);

// SYNTHETIC: SPEL 0x45f0b0
// $E73
// SYNTHETIC: SPEL 0x45f0c0
// $E72
// GLOBAL: SPEL 0x4ea540
D3DVECTOR colour_pure_blue(0, 0, 1);
