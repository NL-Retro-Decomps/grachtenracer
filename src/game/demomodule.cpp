#include "demomodule.h"
#include "game.h"

// STUB: GRACHTEN 0x0042cd10
CDemoModule::~CDemoModule()
{
    // TODO
}

// STUB: GRACHTEN 0x0042ce80
void CDemoModule::VTable0x20()
{
    // TODO
}

// STUB: GRACHTEN 0x0042cfa0
CHighScoreModule::~CHighScoreModule()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042cfc0
void CHighScoreModule::VTable0x20()
{
    m_unk0x78 -= g_game->m_frameTime;
    if (m_unk0x78 <= 0) {
        m_unk0x78 = 5000;
        FUN_0042cff0();
    }
    CDemoModule::VTable0x20();
}

// STUB: GRACHTEN 0x0042cff0
void CHighScoreModule::FUN_0042cff0()
{
    // TODO
}
