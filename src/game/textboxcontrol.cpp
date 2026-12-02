#include "textboxcontrol.h"

// STUB: GRACHTEN 0x0044f9e0
CTextBoxControl::CTextBoxControl(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d, undefined4 p_e)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0044fea0
CString CTextBoxControl::GetName()
{
    return "TextBoxControl";
}

// FUNCTION: GRACHTEN 0x00450070
void CTextBoxControl::FUN_00450070()
{
    m_unk0xa0 = 0;
    m_unk0xa4 = 0.0f;
}

// FUNCTION: GRACHTEN 0x00450080
void CTextBoxControl::FUN_00450080()
{
    m_unk0xa0 = 2;
    m_unk0xa4 = 0.0f;
}

// Moves the highlight to line p_index, or hides it for -1. The first time it
// shows, it starts at the line instead of sliding there. name guessed
// FUNCTION: GRACHTEN 0x00450290
void CTextBoxControl::SetHighlight(int p_index)
{
    m_unk0x150 = m_unk0x14c;
    m_unk0x14c = p_index;
    if (p_index < 0) {
        m_unk0x148 = false;
        return;
    }
    float top = m_unk0x128.size() == 0 ? 0.0f : m_unk0x124 * 2.0f + m_unk0x120; // name guessed
    m_unk0x158 = top + m_unk0x118 * 0.5f;
    for (int i = 0; i < p_index; i++) {
        m_unk0x158 += m_unk0x118;
        m_unk0x158 += m_unk0x124;
    }
    if (!m_unk0x148) {
        m_unk0x154 = m_unk0x158;
        m_unk0x15c = 0;
    }
    m_unk0x148 = true;
}
