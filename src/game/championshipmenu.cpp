#include "menu.h"

#include "gameinfo.h"

// GLOBAL: GRACHTEN 0x0051ff70
int g_unk0x51ff70;

// FUNCTION: GRACHTEN 0x00415a70
CChampionshipMenu::CChampionshipMenu()
{
}

// FUNCTION: GRACHTEN 0x00415a90
CString CChampionshipMenu::VTable0x18()
{
    return IsUnk0x51ff70(2, 3, 4, 5) ? "ChampMenu" : "QuickChampMenu";
}

// FUNCTION: GRACHTEN 0x00415af0
undefined4 CChampionshipMenu::VTable0x1c()
{
    return IsUnk0x51ff70(2, 3, 4, 5) ? 0x2725 : 0x2727;
}

// FUNCTION: GRACHTEN 0x00415b30
int CChampionshipMenu::VTable0x24()
{
    return 11;
}

// FUNCTION: GRACHTEN 0x00415b60
CChampionshipMenu::~CChampionshipMenu()
{
}

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CChampionshipMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}

// The same code as CTrackMenu::VTable0x2c (0x0041e780); the linker kept that copy.
void CChampionshipMenu::VTable0x2c()
{
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::VTable0x2c();
}

// CGameInfo's member at 0x00 has the layout of a vector of pointers.
// names guessed
static inline CGameInfoStrings* FindChampionship(CGameInfo* p_info, int p_index)
{
    std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &p_info->m_unk0x00;
    for (unsigned int i = 0; i < entries.size(); i++) {
        CGameInfoStrings* entry = entries[i];
        if (entry && p_index == (int) i) {
            return entry;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415e70
CGameInfoStrings* CChampionshipMenu::GetSelected()
{
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item) {
            std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &info->m_unk0x00;
            for (unsigned int i = 0; i < entries.size(); i++) {
                CGameInfoStrings* entry = entries[i]; // name guessed
                if (entry && item->m_index == (int) i) {
                    return entry;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415ec0
int CChampionshipMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    CMenuModuleUnk0x18::Item* active = m_unk0x18->m_unk0x30; // name guessed
    if (active && active->m_active && m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item && FindChampionship(info, item->m_index)) {
            FUN_0041a9e0(6);
            return 10;
        }
    }
    return 0;
}
