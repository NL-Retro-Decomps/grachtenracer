#include "waterarea.h"

DECOMP_SIZE_ASSERT(CWaterArea, 0x24)

// The three setters are only called from the level editor's big slot
// (CLevelEditor::VTable0x14), which keeps them out of line: their copies sit
// after it, at 0x00427ec0. They were probably inline in the class.

// FUNCTION: GRACHTEN 0x00427ec0
void CWaterArea::SetPosition(const MEVector2& p_position)
{
    m_position = p_position;
    FUN_004591f0();
}

// FUNCTION: GRACHTEN 0x00427ee0
void CWaterArea::SetSize(const MEVector2& p_size)
{
    m_size = p_size;
    FUN_004591f0();
}

// FUNCTION: GRACHTEN 0x00427f10
void CWaterArea::SetUnk0x10(float p_unk0x10)
{
    m_unk0x10 = p_unk0x10;
    FUN_004591f0();
}

// The level editor's big slot news these with a position, a size and 0x10;
// the controls and the springs stay NULL until FUN_004591f0. names guessed
// FUNCTION: GRACHTEN 0x00458990
CWaterArea::CWaterArea(const MEVector2& p_position, const MEVector2& p_size, float p_unk0x10)
    : m_position(p_position), m_size(p_size), m_unk0x10(p_unk0x10),
      m_unk0x14(NULL), m_unk0x18(NULL), m_unk0x1c(NULL), m_unk0x20(NULL)
{
}

// 68.88%: the second side calls the out-of-line MEVector2::operator-
// (0x004231f0, see engine/mevector2.cpp), which our header keeps inline for
// the callers that match; the first side loads m_unk0x1c earlier.
// FUNCTION: GRACHTEN 0x004591f0
void CWaterArea::FUN_004591f0()
{
    if (m_unk0x1c) {
        MEVector2 side = m_position + MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f; // name guessed
        m_unk0x1c->m_matrix = METransform(MEVector3(side.m_x, 0.0f, side.m_y));
        m_unk0x14->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
    if (m_unk0x20) {
        MEVector2 side = m_position - MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f; // name guessed
        m_unk0x20->m_matrix = METransform(MEVector3(side.m_x, 0.0f, side.m_y));
        m_unk0x18->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
}

// Tests the line from p_from to p_to against the two controls of the area,
// the one at 0x1c first. name guessed
// FUNCTION: GRACHTEN 0x00459380
bool CWaterArea::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    if (m_unk0x1c && m_unk0x1c->VTable0x28(p_from, p_to, p_pick)) {
        return true;
    }
    if (m_unk0x20 && m_unk0x20->VTable0x28(p_from, p_to, p_pick)) {
        return true;
    }
    return false;
}
