#include "menu.h"

// FUNCTION: GRACHTEN 0x00415f60
CCharacterMenu::CCharacterMenu() : m_unk0x8c(0), m_unk0x90(0), m_unk0x94(0)
{
    m_unk0x44 = 1.5707964f;
}

// FUNCTION: GRACHTEN 0x00415f90
CString CCharacterMenu::VTable0x18()
{
    return "CharMenu";
}

// FUNCTION: GRACHTEN 0x00415fc0
undefined4 CCharacterMenu::VTable0x1c()
{
    return 0x2729;
}

// FUNCTION: GRACHTEN 0x00415fd0
int CCharacterMenu::VTable0x24()
{
    return 15;
}

// STUB: GRACHTEN 0x00416000
CCharacterMenu::~CCharacterMenu()
{
    // TODO
}
