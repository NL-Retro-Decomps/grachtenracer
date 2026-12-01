#include "game.h"

// GLOBAL: GRACHTEN 0x005230c0
CGame* g_game;

DECOMP_SIZE_ASSERT(CGame, 0x20)

// FUNCTION: GRACHTEN 0x00481570
CGame::CGame()
    : m_unk0x00(0), m_lastTick(0), m_frameTime(0), m_unk0x0c(0), m_time(0), m_paused(false), m_unk0x15(true)
{
    g_game = this;
    m_lastTick = GetTickCount();
}

// FUNCTION: GRACHTEN 0x004815d0
CGame::~CGame()
{
    g_game = NULL;
}

// FUNCTION: GRACHTEN 0x004815f0
void CGame::SetPaused(bool p_paused)
{
    if (m_paused != p_paused) {
        m_paused = p_paused;
        if (!p_paused) {
            m_lastTick = GetTickCount();
        }
    }
}
