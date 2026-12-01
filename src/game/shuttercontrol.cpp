#include "shuttercontrol.h"

#include "game.h"
#include "menu.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00521bf4
static MEColor g_unk0x521bf4 = MEColor(0x7d, 0xff, 0xad);

// GLOBAL: GRACHTEN 0x00521bf0
static MEColor g_unk0x521bf0 = MEColor(0xb1, 0xff, 0xcd);

// STUB: GRACHTEN 0x0044ea60
CShutterControl::CShutterControl()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0044f0f0
CString CShutterControl::GetName()
{
    return "Shutter";
}

// FUNCTION: GRACHTEN 0x0044f140
CShutterControl::~CShutterControl()
{
    if (m_unk0xcc) {
        m_unk0xcc->Release(false);
        m_unk0xcc = NULL;
    }
    if (m_unk0xd0) {
        m_unk0xd0->Release(false);
        m_unk0xd0 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0044f290
void CShutterControl::FUN_0044f290() // name guessed
{
    m_mode = 0;
    if (m_unk0xcc != NULL) {
        m_unk0xcc->VTable0x1c(false);
    }
}

// FUNCTION: GRACHTEN 0x0044f2b0
void CShutterControl::FUN_0044f2b0() // name guessed
{
    m_mode = 2;
    if (m_unk0xd0 != NULL) {
        m_unk0xd0->VTable0x1c(false);
    }
}

// The original reads the pointer through the one-instruction getter the linker
// keeps once (0x0042bc20, see CMenuControlHolder::Get); the cast to that holder
// type is ours.
// FUNCTION: GRACHTEN 0x0044f2d0
void CShutterControl::SetText(const CString& p_text)
{
    if (m_unk0xc0) {
        ((METextControl*) ((CMenuControlHolder&) m_unk0xc0).Get())->SetText(p_text);
    }
}

// FUNCTION: GRACHTEN 0x0044f330
void CShutterControl::FUN_0044f330(bool p_unk) // name guessed
{
    for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
        m_unk0xb4[i]->m_unk0x19 = p_unk;
    }
}

// FUNCTION: GRACHTEN 0x0044f5c0
float CShutterControl::VTable0x1c()
{
    return -11000.0f;
}

// The code is the same as the original's apart from what the comparison
// says about the switch's jump table: the original's size in
// data/functions.csv stops before it (at 0x0044f6ac).
// FUNCTION: GRACHTEN 0x0044f5d0
void CShutterControl::VTable0x08()
{
    int frameTime = g_game->m_frameTime; // name guessed
    MEVector3 position = m_matrix.GetPosition(); // name guessed
    float height = position.m_y; // name guessed
    switch (m_mode) {
    case 1:
        height = -1.1f;
        break;
    case 3:
        height = 0.0f;
        break;
    case 0:
        height -= frameTime / (m_unk0xa4 * 1000.0f);
        if (height < -1.1f) {
            height = -1.1f;
            m_mode = 1;
        }
        break;
    case 2:
        height += frameTime / (m_unk0xa4 * 1000.0f);
        if (height > 0.0f) {
            height = 0.0f;
            m_mode = 3;
        }
        break;
    }
    position.m_y = height;
    m_matrix.SetPosition(position);
}
