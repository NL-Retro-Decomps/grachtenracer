#include "menu.h"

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
