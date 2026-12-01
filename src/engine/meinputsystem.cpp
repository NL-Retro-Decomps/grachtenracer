// The file name is a guess.
#include "engine/audio/meaudio.h"
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x004725d0
bool MEInputVTable0x10() // name guessed
{
    if (g_unk0x5226d4) {
        g_unk0x5226d4->VTable0x10();
    }
    if (g_unk0x5226d4 != g_keyboard) {
        g_keyboard->VTable0x10();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00472600
bool MEReadInput() // name guessed: reads the device with the input and the keyboard
{
    if (g_unk0x5226d4) {
        g_unk0x5226d4->VTable0x08();
    }
    if (g_unk0x5226d4 != g_keyboard) {
        g_keyboard->VTable0x08();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00472630
void MEDeleteAudioManager() // name guessed
{
    delete g_audioManager;
}
