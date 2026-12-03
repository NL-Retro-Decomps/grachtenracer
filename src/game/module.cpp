#include "module.h"
#include "game.h"
#include "grachtenapp.h"
#include "engine/mematerial.h"

// GLOBAL: GRACHTEN 0x00520028
char g_unk0x520028[4]; // size not known yet

// FUNCTION: GRACHTEN 0x0041a160
CString CModule::VTable0x18()
{
    return g_unk0x520028;
}

// FUNCTION: GRACHTEN 0x0042f740
CModule::CModule() : m_track(-1), m_lastTime(g_game->m_time)
{
}

// FUNCTION: GRACHTEN 0x0042f770
void CModule::GetDebugText(CString& p_text)
{
    int frameTime = g_game->m_averageFrameTime; // name guessed
    theApp.FUN_00405c90();
    p_text.Format("FPS %.2f, TMEM %d", 1000.0f / frameTime, FUN_00477810());
}
