// The 0x30-byte transform-like struct used by the game info records.
// Name guessed; it sits between other engine code.

#include "engine/metransform.h"

DECOMP_SIZE_ASSERT(METransform, 0x30)

// FUNCTION: GRACHTEN 0x0046a090
METransform::METransform()
{
    m_unk0x00[0] = 1.0f;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = 1.0f;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = 1.0f;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a870
void METransform::SetPosition(const MEVector3& p_position)
{
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}
