#include "waterarea.h"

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
void CWaterArea::SetUnk0x10(undefined4 p_unk0x10)
{
    m_unk0x10 = p_unk0x10;
    FUN_004591f0();
}

// STUB: GRACHTEN 0x004591f0
void CWaterArea::FUN_004591f0()
{
    // TODO
}
