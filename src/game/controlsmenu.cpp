#include "menu.h"
#include "grachtenapp.h"
#include "sound.h"

// 0x004060b0 builds this menu inline. Until it is decompiled, this
// constructor keeps the vtable and the compiler's destructor in the build.
CControlsMenu::CControlsMenu()
{
}

// FUNCTION: GRACHTEN 0x00406b30
CString CControlsMenu::VTable0x18()
{
    return "ControlsMenu";
}

// FUNCTION: GRACHTEN 0x00406b60
undefined4 CControlsMenu::VTable0x1c()
{
    return 0x273f;
}

// FUNCTION: GRACHTEN 0x00406b70
int CControlsMenu::VTable0x24()
{
    return 0x8d;
}

// The joystick entry can only be picked when there is a joystick.
// FUNCTION: GRACHTEN 0x004173c0
void CControlsMenu::VTable0x0c()
{
    CSimpleMenu::VTable0x0c();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10156), true, "Media/Menu/Options/Controls_Keyboard.meo", 0x8e));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10157), theApp.HasJoystick(), "Media/Menu/Options/Controls_Joystick.meo", 0x8f));
    SetEntries(10155, entries);
}
