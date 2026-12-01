#include "moviemodule.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "gameconfig.h"

DECOMP_SIZE_ASSERT(CMovieModule, 0x54)

// FUNCTION: GRACHTEN 0x0042d800
CMovieModule::CMovieModule(CString p_file) : m_file(p_file), m_unk0x50(false)
{
}

// FUNCTION: GRACHTEN 0x0042d8a0
CMovieModule::~CMovieModule()
{
}

// What object hands its +0x1c to the settings object is not known yet.
// name guessed
class CMovieModuleUnk0x51fecc { // SIZE ?, name guessed
public:
    undefined m_unk0x00[0x1c]; // 0x00
    int m_unk0x1c;               // 0x1c
};

// GLOBAL: GRACHTEN 0x0051fecc
CMovieModuleUnk0x51fecc* g_unk0x51fecc; // name guessed

// The video is over when the settings say so, when the stream is gone or
// when a key is pressed. Member and return values name guessed
// FUNCTION: GRACHTEN 0x0042da90
void CMovieModule::VTable0x10()
{
    if (!g_gameConfig.GetUnk0x58Byte()) {
        m_movie.Close();
        if (m_unk0x50) {
            delete g_unk0x522e6c;
            g_unk0x522e6c = NULL;
            g_gameConfig.FUN_0047cb00(g_unk0x51fecc->m_unk0x1c);
        }
    }
}

// FUNCTION: GRACHTEN 0x0042dae0
int CMovieModule::VTable0x14()
{
    if (g_gameConfig.GetUnk0x58Byte()) {
        return 0x19;
    }
    m_movie.Update();
    if (m_movie.m_playing == 0) {
        return 0x19;
    }
    MEReadInput();
    if (g_keyboard && (g_keyboard->IsKeyDown(0x20) || g_keyboard->IsKeyDown(0x1b) || g_keyboard->IsKeyDown(0x0d))) {
        return 0x19;
    }
    return 0;
}
