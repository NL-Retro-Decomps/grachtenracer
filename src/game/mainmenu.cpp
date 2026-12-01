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
