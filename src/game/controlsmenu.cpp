/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "grachtenapp.h"
#include "sound.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x00406b30
CString CControlsMenu::GetName()
{
    return "ControlsMenu";
}

// FUNCTION: GRACHTEN 0x00406b60
undefined4 CControlsMenu::GetHelpTextId()
{
    return 0x273f;
}

// FUNCTION: GRACHTEN 0x00406b70
int CControlsMenu::GetBackChoice()
{
    return CHOICE_CONTROLS_BACK;
}

// The joystick entry can only be picked when there is a joystick.
// FUNCTION: GRACHTEN 0x004173c0
void CControlsMenu::Open()
{
    CSimpleMenu::Open();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10156), true, "Media/Menu/Options/Controls_Keyboard.meo", CHOICE_KEYBOARD));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10157), theApp.HasJoystick(), "Media/Menu/Options/Controls_Joystick.meo", CHOICE_JOYSTICK));
    SetEntries(10155, entries);
}
