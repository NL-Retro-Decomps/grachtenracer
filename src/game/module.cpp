#include "module.h"
#include "game.h"
#include "grachtenapp.h"
#include "engine/mematerial.h"

// FUNCTION: GRACHTEN 0x0041a160
CString CModule::VTable0x18()
{
    // STRING: GRACHTEN 0x00520028
    return "";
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
    p_text.Format("FPS %.2f, TMEM %d", 1000.0f / frameTime, MEGetTextureMemory());
}

// The exe folds these two with other functions that have the same code.
bool CModule::VTable0x08()
{
    return true;
}

undefined4 CModule::VTable0x1c()
{
    return 0;
}