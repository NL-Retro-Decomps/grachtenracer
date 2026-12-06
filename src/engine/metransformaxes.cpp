// METransform's axis setters and MoveForward. The exe has them out of line in
// a file of their own (0x0042c680 to 0x0042ca00, with other small engine
// helpers), apart from the rest of METransform: memtransform.cpp's code
// calls SetAxisZ, and MoveForward calls Translate. File name guessed.

#include "engine/metransform.h"

// Out of line near the end of the level editor's code; the level editor and
// 0x00440a05 call it. name guessed
// FUNCTION: GRACHTEN 0x0042c790
void METransform::SetAxisX(const MEVector3& p_axis)
{
    m_unk0x00[0] = p_axis.m_x;
    m_unk0x00[4] = p_axis.m_y;
    m_unk0x00[8] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7b0
void METransform::SetAxisY(const MEVector3& p_axis)
{
    m_unk0x00[1] = p_axis.m_x;
    m_unk0x00[5] = p_axis.m_y;
    m_unk0x00[9] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7d0
void METransform::SetAxisZ(const MEVector3& p_axis)
{
    m_unk0x00[2] = p_axis.m_x;
    m_unk0x00[6] = p_axis.m_y;
    m_unk0x00[10] = p_axis.m_z;
}

// Only the level editor calls it. name guessed
// FUNCTION: GRACHTEN 0x0042c7f0
void METransform::MoveForward(float p_distance)
{
    Translate(GetAxisZ() * p_distance);
}
