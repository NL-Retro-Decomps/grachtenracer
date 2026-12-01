#include "shuttercontrol.h"

#include "game.h"
#include "menu.h"
#include "engine/meutil.h"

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

// Where the second sprite goes and how big it is.
// GLOBAL: GRACHTEN 0x004ed910
static const float g_unk0x4ed910 = 0.1171875f;

// GLOBAL: GRACHTEN 0x004ed914
static const float g_unk0x4ed914 = 0.76171875f;

// GLOBAL: GRACHTEN 0x004ed918
static const float g_unk0x4ed918 = 0.72265625f;

// GLOBAL: GRACHTEN 0x004ed91c
static const float g_unk0x4ed91c = 0.125f;

// GLOBAL: GRACHTEN 0x004ed920
static const float g_unk0x4ed920 = 0.078125f;

// FUNCTION: GRACHTEN 0x0044f430
void CShutterControl::VTable0x0c()
{
    if (m_mode == 1) {
        return;
    }
    if (m_unk0xc4) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        FUN_00498250(0.0f, position.m_y, 1.0f, 1.0f, &m_unk0xc4, &g_colorWhite);
    }
    if (m_unk0xa8 && m_unk0xc8) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        FUN_00498250(
            (g_unk0x4ed914 - g_unk0x4ed910) * m_unk0xac + g_unk0x4ed910, position.m_y + g_unk0x4ed918,
            g_unk0x4ed91c, g_unk0x4ed920, &m_unk0xc8, &g_colorWhite
        );
    }
    for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        m_unk0xb4[i]->m_matrix = METransform(MEVector3(0.0f, position.m_y, 0.0f));
        if (m_unk0xb4[i]->m_unk0x19) {
            m_unk0xb4[i]->VTable0x0c();
        }
    }
    m_unk0xc0->m_matrix = METransform(MEVector3(0.0f, m_matrix.GetPosition().m_y, 0.0f));
    if (m_unk0xc0->m_unk0x19) {
        m_unk0xc0->VTable0x0c();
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
