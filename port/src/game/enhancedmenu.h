/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef ENHANCEDMENU_H
#define ENHANCEDMENU_H

#include "module.h"
#include "screens.h"

// Not in the original's list (screens.h). "Geavanceerde instellingen" leads to it.
const int SCREEN_ENHANCED_MENU = 30;

// Where the player chooses between the original game and the enhanced one, and what is
// different in that (platform/settings.h). The original has dialogs of Windows here, about
// the graphics cards of its time. Up and down go to a line, left and right change it, and
// Escape goes back.
class CEnhancedMenu : public CModule {
public:
    CEnhancedMenu();
    void Open();
    void Close();
    int Update(); // CHOICE_ADVANCED when it is done

private:
    enum Row { ROW_MODE, ROW_VIEW, ROW_FOG, ROW_EDGES, ROW_TEXTURES, ROW_WATER, ROW_HINT, ROW_BACK, ROW_COUNT };

    void HandleKeys();
    bool Hits(int p_key); // true for the press, and now and then while it stays down
    void Move(int p_step);
    void Change(int p_step);
    void ShowSettings();

    MERefPtr<CTextBoxControl> m_box;
    MERefPtr<CShutterControl> m_shutter;
    int m_row;
    int m_heldKey;       // the last one that Hits saw go down, 0 for none
    float m_repeatDelay; // until it counts again, in seconds
    bool m_shutterRaised;
    bool m_done;
};

#endif // ENHANCEDMENU_H
