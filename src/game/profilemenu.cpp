/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "grachtenapp.h"
#include "sound.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x00406a90
CString CProfileMenu::GetName()
{
    return "ProfileMenu";
}

// FUNCTION: GRACHTEN 0x00406ac0
undefined4 CProfileMenu::GetHelpTextId()
{
    return 0x273b;
}

// FUNCTION: GRACHTEN 0x00406ad0
int CProfileMenu::GetBackChoice()
{
    return CHOICE_PROFILE_BACK;
}

// The first entry makes a new profile while there is room for one; the
// saved profiles follow, at most 16.
// FUNCTION: GRACHTEN 0x0041d550
void CProfileMenu::Open()
{
    CSimpleMenu::Open();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    if (theApp.m_entries.size() < 16) {
        entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10149), true, "Media/Menu/Options/Profile.meo", CHOICE_NEW_PROFILE));
    }
    for (int i = 0; i < theApp.m_entries.size() && i < 16; i++) {
        entries.push_back(CSimpleMenuEntry(theApp.m_entries[i].m_name, true, "Media/Menu/Options/Profile.meo", i + 0x25));
    }
    SetEntries(10147, entries);
}
