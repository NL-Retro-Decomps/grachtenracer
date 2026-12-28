/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef EDITCONTROL_H
#define EDITCONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed45c
class CEditControl : public METextControl {
public:
    // The first eleven go to METextControl; the text is kept here as well.
    // names guessed
    CEditControl(
        float p_x,
        float p_y,
        float p_charWidth,
        float p_charHeight,
        float p_charSpacing,
        CString p_text,
        MEColor p_color,
        const char* p_font, // name guessed: the font's bitmap
        bool p_proportional,
        bool p_kerning,
        undefined4 p_alignment,
        undefined4 p_maxLength
    );
    // FUNCTION: GRACHTEN 0x0043f960
    // CEditControl::`scalar deleting destructor'
    virtual ~CEditControl();
    void Update();                                         // vtable+0x08, blinks a cursor behind the text
    void Draw();                                           // vtable+0x0c, draws like METextControl does
    CString GetName();                                     // vtable+0x24
    void OnKeyDown(UINT p_key, int p_repeat, int p_flags); // 0x0043fa80, name guessed: CMainWindow::OnKeyDown hands the key to it

    bool IsClosed() const { return m_accepted || m_cancelled; } // accepted or cancelled

    CString m_editText;     // 0x10c, the text being edited
    undefined4 m_maxLength; // 0x110, the constructor's last argument
    bool m_accepted;        // 0x114
    bool m_cancelled;       // 0x115
};

// The last CEditControl that was made; its destructor clears it. CMainWindow::OnKeyDown
// hands the key to it. name guessed
extern CEditControl* g_activeEdit;

#endif // EDITCONTROL_H
