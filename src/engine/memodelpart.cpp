#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x00498ec0
MEModelPart::~MEModelPart()
{
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00498f30
void MEModelPart::FUN_00498f30()
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x004990a0
void MEModelPart::Transform(METransform p_matrix)
{
    if (m_unk0x3c.size() == 0) {
        m_face.m_vertices->Transform(p_matrix);
        if (p_matrix.Determinant() < 0.0f) {
            m_face.FlipWinding();
        }
        return;
    }
    for (unsigned int i = 0; i < m_unk0x3c.size(); i++) {
        m_unk0x3c[i].m_transform = p_matrix * m_unk0x3c[i].m_transform;
    }
}

// FUNCTION: GRACHTEN 0x00499160
METransform MEModelPart::GetTransform() const
{
    if (m_unk0x3c.size() == 0) {
        return METransform();
    }
    if (m_unk0x3c.size() == 1) {
        return m_unk0x3c[0].m_transform;
    }
    int frame = m_model->m_frame; // name guessed
    if (frame == m_model->m_frameCount) {
        return m_unk0x3c[m_unk0x3c.size() - 1].m_transform;
    }
    unsigned int i = 0;
    while (i < m_unk0x3c.size() && m_unk0x3c[i].m_unk0x00 <= frame) {
        i++;
    }
    if (i >= m_unk0x3c.size()) {
        i = m_unk0x3c.size() - 1;
    }
    return m_unk0x3c[i].m_transform;
}

// STUB: GRACHTEN 0x004992f0
void MEModelPart::FUN_004992f0()
{
    // TODO
}

// Draws the part through FUN_00498f30 and always reports success. name guessed
// FUNCTION: GRACHTEN 0x00499450
bool MEModelPart::FUN_00499450() // name guessed
{
    FUN_00498f30();
    return true;
}

// STUB: GRACHTEN 0x00499460
bool MEModelPart::Pick(const MEVector3& p_point, MEPick& p_pick)
{
    // TODO
    return false;
}
