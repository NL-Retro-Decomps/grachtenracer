#include "demomodule.h"
#include "directorcamera.h"
#include "shuttercontrol.h"
#include "game.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x0042cf50
CHighScoreModule::CHighScoreModule() : m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(1000)
{
}

// FUNCTION: GRACHTEN 0x0042cfa0
CHighScoreModule::~CHighScoreModule()
{
}

// FUNCTION: GRACHTEN 0x0042cfb0
void CHighScoreModule::VTable0x0c()
{
    CDemoModule::VTable0x0c();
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

// CGameInfo's member at 0x00 has the layout of a vector of entries. name guessed
static inline std::vector<CGameInfoEntry*>& GetEntries(CGameInfo* p_info)
{
    return *(std::vector<CGameInfoEntry*>*) &p_info->m_unk0x00;
}

// FUNCTION: GRACHTEN 0x0042cff0
void CHighScoreModule::FUN_0042cff0()
{
    if (GetGameInfo()) {
        int entryIndex = m_unk0x6c;                                  // name guessed
        CGameInfoEntry* entry = GetEntries(GetGameInfo())[entryIndex]; // name guessed
        undefined4 value = entry->m_unk0x3c[m_unk0x70];               // name guessed
        if (m_unk0x74 == 0) {
            m_unk0x74 = 1;
        }
        else {
            m_unk0x74 = 0;
            m_unk0x70++;
            if (m_unk0x70 >= entry->m_unk0x3c.size()) {
                m_unk0x70 = 0;
                m_unk0x6c++;
                if (m_unk0x6c >= GetEntries(GetGameInfo()).size()) {
                    m_unk0x6c = 0;
                }
            }
        }
        FUN_0042d090(value, m_unk0x74);
    }
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0042d090
void CHighScoreModule::FUN_0042d090(undefined4 p_unk, int p_page)
{
    // TODO
}
#pragma auto_inline(on)
