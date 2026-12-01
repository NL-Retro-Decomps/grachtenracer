#include "menu.h"
#include "engine/mevector3.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005208b0
static MEVector3 g_unk0x5208b0 = MEVector3(-0.4f, 0.24f, -2.34f);

// FUNCTION: GRACHTEN 0x00417dd0
CString CMainMenu::VTable0x18()
{
    return "MainMenu";
}

// FUNCTION: GRACHTEN 0x00417e00
undefined4 CMainMenu::VTable0x1c()
{
    return 0x272b;
}

// FUNCTION: GRACHTEN 0x00417e10
int CMainMenu::VTable0x24()
{
    return 9;
}

// FUNCTION: GRACHTEN 0x00417e30
int CMainMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    if (m_unk0xa0 > 120.0f) {
        FUN_0041a9e0(5);
        return 8;
    }
    if (m_unk0x18 && m_unk0x18->m_unk0x30) {
        switch (m_unk0x18->m_unk0x30->m_index) {
        case 101:
            FUN_0041a9e0(6);
            return 1;
        case 102:
            FUN_0041a9e0(6);
            return 2;
        case 201:
            FUN_0041a9e0(6);
            return 3;
        case 401:
            FUN_0041a9e0(6);
            return 5;
        case 501:
            FUN_0041a9e0(6);
            return 4;
        case 801:
            FUN_0041a9e0(6);
            return 7;
        case 701:
            FUN_0041a9e0(5);
            return 9;
        case 702:
            m_unk0x18->FUN_00414b20();
            break;
        }
    }
    return 0;
}

// The original slot jumps to CMenuModule::VTable0x20 (0x0041ac00); the
// linker folded the CMainMenu copy into the base function, leaving a jump.
// Calling the base the same way makes VC6 jump there too.
// FUNCTION: GRACHTEN 0x00419030
int CMainMenu::VTable0x20()
{
    return CMenuModule::VTable0x20();
}

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CMainMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}
