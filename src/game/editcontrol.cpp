/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "editcontrol.h"
#include "game.h"
#include "gameinfo.h"

#include <windows.h>

// The last CEditControl that was made; its destructor clears it. name guessed
// GLOBAL: GRACHTEN 0x00521178
CEditControl* g_activeEdit;

// It makes itself the current edit control. name guessed
// FUNCTION: GRACHTEN 0x0043f860
CEditControl::CEditControl(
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
) :
    METextControl(p_x, p_y, p_charWidth, p_charHeight, p_charSpacing, p_text, p_color, p_font, p_proportional, p_kerning, p_alignment),
    m_editText(p_text), m_maxLength(p_maxLength), m_accepted(false), m_cancelled(false)
{
    g_activeEdit = this;
}

// FUNCTION: GRACHTEN 0x0043f930
CString CEditControl::GetName()
{
    return "CEditControl";
}

// FUNCTION: GRACHTEN 0x0043f980
CEditControl::~CEditControl()
{
    if (g_activeEdit == this) {
        g_activeEdit = NULL;
    }
}

// The text gets a cursor when less than half of every 500 ms has passed.
// FUNCTION: GRACHTEN 0x0043f9f0
void CEditControl::Update()
{
    if (!m_accepted && !m_cancelled && g_game->m_time % 500 > 250) {
        SetText(m_editText + "_");
    }
    else {
        SetText(m_editText);
    }
}

// The original slot jumps to METextControl::Draw (0x0048c4b0); the
// linker folded the CEditControl copy into the base function, leaving a jump.
// Calling the base the same way makes VC6 jump there too.
// FUNCTION: GRACHTEN 0x0043fa70
void CEditControl::Draw()
{
    METextControl::Draw();
}

// While the text is not accepted or cancelled: Backspace deletes the last
// character, Enter accepts and Escape cancels, and any other key is appended
// while the text is shorter than the maximum. CMainWindow::OnKeyDown hands
// the key to it. name guessed
// FUNCTION: GRACHTEN 0x0043fa80
void CEditControl::OnKeyDown(UINT p_key, int p_repeat, int p_flags)
{
    if (m_accepted || m_cancelled) {
        return;
    }
    if (p_key == VK_BACK) {
        if (m_editText.GetLength() != 0) {
            m_editText = m_editText.Left(m_editText.GetLength() - 1);
        }
    }
    else if (p_key == VK_RETURN) {
        m_accepted = true;
    }
    else if (p_key == VK_ESCAPE) {
        m_cancelled = true;
    }
    else if (m_editText.GetLength() < (int)m_maxLength) {
        BYTE keys[256]; // name guessed: the state of every key
        char ch[16];    // name guessed: converted character storage; size inferred
        GetKeyboardState(keys);
        if (ToAscii(p_key, 0, keys, (LPWORD) ch, 0) > 0) {
            m_editText += ch;
        }
    }
}
