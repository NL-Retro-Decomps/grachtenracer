#include "menu.h"
#include "grachtenapp.h"
#include "sound.h"

// 0x004060b0 builds this menu inline. Until it is decompiled, this
// constructor keeps the vtable and the compiler's destructor in the build.
CProfileMenu::CProfileMenu()
{
}

// FUNCTION: GRACHTEN 0x00406a90
CString CProfileMenu::VTable0x18()
{
    return "ProfileMenu";
}

// FUNCTION: GRACHTEN 0x00406ac0
undefined4 CProfileMenu::VTable0x1c()
{
    return 0x273b;
}

// FUNCTION: GRACHTEN 0x00406ad0
int CProfileMenu::VTable0x24()
{
    return 0x8a;
}

// The first entry makes a new profile while there is room for one; the
// saved profiles follow, at most 16.
// FUNCTION: GRACHTEN 0x0041d550
void CProfileMenu::VTable0x0c()
{
    CSimpleMenu::VTable0x0c();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    if (theApp.m_entries.size() < 16) {
        entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10149), true, "Media/Menu/Options/Profile.meo", 0x24));
    }
    for (int i = 0; i < theApp.m_entries.size() && i < 16; i++) {
        entries.push_back(CSimpleMenuEntry(theApp.m_entries[i].m_unk0x04, true, "Media/Menu/Options/Profile.meo", i + 0x25));
    }
    SetEntries(10147, entries);
}
