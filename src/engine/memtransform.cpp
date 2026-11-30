// The 0x30-byte transform-like struct used by the game info records.
// Name guessed; it sits between other engine code.

#include <algorithm>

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

// FUNCTION: GRACHTEN 0x0046a0c0
METransform::METransform(float p_scale)
{
    m_unk0x00[0] = p_scale;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = p_scale;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = p_scale;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a100
METransform::METransform(float p_x, float p_y, float p_z)
{
    m_unk0x00[0] = p_x;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = p_y;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = p_z;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a140
METransform::METransform(const void* p_rotation, const MEVector3& p_position)
{
    FUN_0046a4d0(p_rotation);
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}

// FUNCTION: GRACHTEN 0x0046a2d0
void METransform::Translate(const MEVector3& p_offset)
{
    m_unk0x00[3] += p_offset.m_x;
    m_unk0x00[7] += p_offset.m_y;
    m_unk0x00[11] += p_offset.m_z;
}

// STUB: GRACHTEN 0x0046a3c0
METransform METransform::operator*(const METransform& p_other) const
{
    // TODO
    return *this;
}

// FUNCTION: GRACHTEN 0x0046a4a0
void METransform::FUN_0046a4a0(float p_scale)
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            m_unk0x00[i * 4 + j] *= p_scale;
        }
    }
}

// STUB: GRACHTEN 0x0046a4d0
void METransform::FUN_0046a4d0(const void* p_rotation)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0046a870
void METransform::SetPosition(const MEVector3& p_position)
{
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}

// FUNCTION: GRACHTEN 0x0046a980
bool METransform::Transpose()
{
    std::swap(m_unk0x00[1], m_unk0x00[4]);
    std::swap(m_unk0x00[2], m_unk0x00[8]);
    std::swap(m_unk0x00[6], m_unk0x00[9]);
    return true;
}
