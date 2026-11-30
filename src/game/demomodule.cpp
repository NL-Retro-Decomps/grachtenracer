#include "demomodule.h"
#include "game.h"

// FUNCTION: GRACHTEN 0x0042ca10
CCreditsModule::CCreditsModule()
{
    m_unk0x6c = NULL;
}

// FUNCTION: GRACHTEN 0x0042ca50
CCreditsModule::~CCreditsModule()
{
    if (m_unk0x6c) {
        m_unk0x6c->Release();
        m_unk0x6c = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0042ccc0
CDemoModule::CDemoModule() : m_unk0x60(1), m_unk0x64(0), m_unk0x68(0)
{
}

// FUNCTION: GRACHTEN 0x0042cd10
CDemoModule::~CDemoModule()
{
}

// STUB: GRACHTEN 0x0042ce80
void CDemoModule::VTable0x20()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042cfa0
CHighScoreModule::~CHighScoreModule()
{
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
