/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef HELPTEXTCONTROL_H
#define HELPTEXTCONTROL_H

#include "engine/mecontrol.h"

class CTextBoxControl;

// VTABLE: GRACHTEN 0x004ed634
class CHelpTextControl : public MEControl {
public:
    CHelpTextControl(int p_text); // p_text name guessed
    // FUNCTION: GRACHTEN 0x00443390
    // CHelpTextControl::`scalar deleting destructor'
    virtual ~CHelpTextControl();
    void Update();        // vtable+0x08, passed on to both parts
    void Draw();          // vtable+0x0c, passed on to both parts
    float GetDrawDepth(); // vtable+0x1c, METextControl's distance

    MERefPtr<CTextBoxControl> m_textBox; // 0xa0, the help text
    MERefPtr<CTextBoxControl> m_hintBox; // 0xa4, the box under it
};

#endif // HELPTEXTCONTROL_H
