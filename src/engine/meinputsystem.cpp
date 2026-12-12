// The file name is a guess.
#include "engine/audio/meaudio.h"
#include "engine/me3dapi.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "game/game.h"

#include <stdlib.h>
#include <time.h>

// FUNCTION: GRACHTEN 0x004723f0
bool MEInitialize() // name guessed
{
    if (FAILED(CoInitialize(NULL))) {
        MEDebugPrint("Failed to initialize the COM libraries\n");
    }
    MESetWorkingDirectory();
    srand((unsigned int) time(NULL));

    new CGame(); // The constructor sets g_game.
    g_game->m_unk0x15 = false;

    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->Release();
        }
        g_world = world;
        if (world) {
            world->AddRef();
        }
    }
    return true;
}

// Shuts the engine down: drops the world, empties the lists of materials and
// textures, and deletes the 3D API, the input devices, the audio manager and
// the game. name guessed
// FUNCTION: GRACHTEN 0x004724e0
void MEShutdown()
{
    if (g_world) {
        g_world->ReleaseCount();
        g_world = NULL;
    }
    FUN_004775e0();
    FUN_0047cfa0();
    delete g_unk0x522e6c;
    delete g_mouse;
    delete g_joystick;
    delete g_keyboard;
    delete g_audioManager;
    delete g_game;
    CoUninitialize();
}

// The 3D half of MEShutdown, for a change of 3D API? name guessed
// FUNCTION: GRACHTEN 0x00472580
void MEShutdown3D()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
    FUN_004775e0();
    FUN_0047cfa0();
    delete g_unk0x522e6c;
}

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
