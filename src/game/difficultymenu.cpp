#include "menu.h"
#include "sound.h"

// FUNCTION: GRACHTEN 0x00406ae0
CString CDifficultyMenu::VTable0x18()
{
    return "DifficultyMenu";
}

// FUNCTION: GRACHTEN 0x00406b10
undefined4 CDifficultyMenu::VTable0x1c()
{
    return 0x273d;
}

// FUNCTION: GRACHTEN 0x00406b20
int CDifficultyMenu::VTable0x24()
{
    return 0x99;
}

// STUB: GRACHTEN 0x00406e20
CDifficultyMenu::~CDifficultyMenu()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004178b0
void CDifficultyMenu::VTable0x0c()
{
    CSimpleMenu::VTable0x0c();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10152), true, "Media/Menu/Options/Difficulty_Easy.meo", 0x96));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10153), true, "Media/Menu/Options/Difficulty_Medium.meo", 0x97));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10154), true, "Media/Menu/Options/Difficulty_Hard.meo", 0x98));
    SetEntries(10151, entries);
}
