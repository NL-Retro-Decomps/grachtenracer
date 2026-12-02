#include "textboxcontrol.h"

#include <math.h>
#include "game.h"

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
        m_unk0x15c = 0.0f;
    }
    m_unk0x148 = true;
}

// The timings of opening and closing the box. names guessed
// GLOBAL: GRACHTEN 0x004ed99c
static const float g_openTime = 0.5f;

// GLOBAL: GRACHTEN 0x004ed9a0
static const float g_openWobble = 1.0f;

// GLOBAL: GRACHTEN 0x004ed9a4
static const float g_openSpeed = 12.566371f;

// GLOBAL: GRACHTEN 0x004ed9a8
static const float g_closeTime = 0.5f;

// GLOBAL: GRACHTEN 0x004ed9ac
static const float g_closeSpin = 12.566371f;

// GLOBAL: GRACHTEN 0x004ed9b0
static const float g_closeGrow = 0.5f;

// FUNCTION: GRACHTEN 0x00450b40
void CTextBoxControl::VTable0x08()
{
    float time; // name guessed: seconds since the last frame
    if (m_unk0xb1) {
        DWORD now = GetTickCount(); // name guessed
        time = min(0.5f, (now - m_unk0xb4) * 0.001f);
        m_unk0xb4 = now;
    }
    else {
        time = min(0.5f, g_game->m_frameTime * 0.001f);
    }

    switch (m_unk0xa0) {
    case 0: {
        m_unk0xa4 += time;
        float left = max(0.0f, g_openTime - m_unk0xa4); // name guessed
        m_unk0xb8.m_x = m_unk0xb8.m_y = sin(4.712389f - m_unk0xa4 * g_openSpeed) * (left / g_openTime * g_openWobble) + 1.0;
        if (m_unk0xa4 >= g_openTime) {
            m_unk0xb8 = MEVector2(1.0f, 1.0f);
            m_unk0xc0 = MEVector3(0.0f, 0.0f, 0.0f);
            m_unk0xa0 = 1;
            m_unk0xa4 = 0.0f;
        }
        break;
    }
    case 2: {
        m_unk0xa4 += time;
        float left = max(0.0f, g_closeTime - m_unk0xa4); // name guessed
        m_unk0xb8.m_x = m_unk0xb8.m_y = left / g_closeTime;
        m_unk0xc0.m_z += g_closeSpin * time;
        m_unk0xac += g_closeGrow * time;
        if (m_unk0xa4 >= g_closeTime) {
            VTable0x04();
        }
        break;
    }
    }

    if (m_unk0x148) {
        float step = min(1.0f, time * 10.0f); // name guessed
        m_unk0x154 += (m_unk0x158 - m_unk0x154) * step;
        m_unk0x15c = m_unk0x118;
    }
}
