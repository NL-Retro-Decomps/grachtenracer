#include "menu.h"

// GLOBAL: GRACHTEN 0x0051ff70
int g_unk0x51ff70;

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

// STUB: GRACHTEN 0x00415b60
CChampionshipMenu::~CChampionshipMenu()
{
    // TODO
}
