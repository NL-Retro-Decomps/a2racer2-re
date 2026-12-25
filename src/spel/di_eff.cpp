// di_eff.cpp: the input library's force feedback effects. The file is named by its __FILE__.
// COMPILED AS: di_eff.cpp
// COMPILED WITH: /Ox /Ob2 /Gy
#include "di_dev.h"

// LIKELY built without /Ob2, like di_dev.cpp.
#pragma auto_inline(off)

// " %s(%d) : effect not created\n", one copy for the file.
// GLOBAL: SPEL 0x496c2c
extern const char effect_not_created[];

// SYNTHETIC: SPEL 0x435950
// ?create@DIEffect@@QAEXPAUIDirectInputDevice2@@@Z
void DIEffect::create(IDirectInputDevice2 *on)
{
    long result = on->CreateEffect(guid, &parameters, &effect, 0);
    if (result)
        fatal_error(" %s(%d) : error creating effect <%s>\n", "di_eff.cpp", 94, di_error(result));
    created = 1;
    if (live == -1)
        live = 1;
}

// SYNTHETIC: SPEL 0x4359b0
// ?create@DIEffect@@QAEXPAUIDirectInputDevice2@@UGUID@@@Z
void DIEffect::create(IDirectInputDevice2 *on, GUID id)
{
    guid = id;
    create(on);
}

// LIKELY a bug: it says that the effect exists where it stops to.
// FUNCTION: SPEL 0x4359e0
void DIEffect::release()
{
    created = 1;
    effect->Release();
}

// SYNTHETIC: SPEL 0x4359f0
// ?start@DIEffect@@QAEXHH@Z
void DIEffect::start(int iterations, int flags)
{
    if (!created)
        fatal_error(effect_not_created, "di_eff.cpp", 123);
    long result = effect->Start(iterations, flags);
    if (result)
        fatal_error(" %s(%d) : error playing effect <%s>\n", "di_eff.cpp", 127, di_error(result));
}

// SYNTHETIC: SPEL 0x435a50
// ?start@DIEffect@@QAEXH@Z
void DIEffect::start(int iterations)
{
    start(iterations, 0);
}

// SYNTHETIC: SPEL 0x435a60
// ?start@DIEffect@@QAEXXZ
void DIEffect::start()
{
    start(1, 0);
}

// FUNCTION: SPEL 0x435a70
void DIEffect::stop()
{
    if (!created)
        fatal_error(effect_not_created, "di_eff.cpp", 147);
    effect->Stop();
}

// FUNCTION: SPEL 0x435aa0
void DIEffect::download()
{
    if (!created)
        fatal_error(effect_not_created, "di_eff.cpp", 157);
    long result = effect->Download();
    if (result)
        fatal_error(" %s(%d) : download not successful<%s>\n", "di_eff.cpp", 161, di_error(result));
}

// DIEP_NODOWNLOAD.
// FUNCTION: SPEL 0x435af0
void DIEffect::set_no_download(int on)
{
    if (on)
        flags = 0x80000000;
    else
        flags = 0;
}

// FUNCTION: SPEL 0x435b20
void DIEffect::set_parameters(unsigned long flags)
{
    if (!created)
        fatal_error(effect_not_created, "di_eff.cpp", 180);
    long result = effect->SetParameters(&parameters, flags);
    if (result)
        fatal_error(" %s(%d) : di_effect set parameters <%s>\n", "di_eff.cpp", 184, di_error(result));
}

// DIEP_DURATION.
// FUNCTION: SPEL 0x435b80
void DIEffect::set_duration(int duration)
{
    parameters.dwDuration = duration;
    if (live == 1)
        set_parameters(flags | 1);
}

// DIEP_GAIN.
// FUNCTION: SPEL 0x435bb0
void DIEffect::set_gain(int gain)
{
    if (gain < 0)
        fatal_error(" %s(%d) : no negative gain values\n", "di_eff.cpp", 207);
    parameters.dwGain = gain;
    if (live == 1)
        set_parameters(flags | 4);
}
