/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "sound.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x00406ae0
CString CDifficultyMenu::GetName()
{
    return "DifficultyMenu";
}

// FUNCTION: GRACHTEN 0x00406b10
undefined4 CDifficultyMenu::GetHelpTextId()
{
    return 0x273d;
}

// FUNCTION: GRACHTEN 0x00406b20
int CDifficultyMenu::GetBackChoice()
{
    return CHOICE_DIFFICULTY_BACK;
}

// FUNCTION: GRACHTEN 0x004178b0
void CDifficultyMenu::Open()
{
    CSimpleMenu::Open();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10152), true, "Media/Menu/Options/Difficulty_Easy.meo", CHOICE_EASY));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10153), true, "Media/Menu/Options/Difficulty_Medium.meo", CHOICE_MEDIUM));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10154), true, "Media/Menu/Options/Difficulty_Hard.meo", CHOICE_HARD));
    SetEntries(10151, entries);
}
