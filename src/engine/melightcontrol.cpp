#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]);
}

// STUB: GRACHTEN 0x004831a0
MELightControl::MELightControl(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004832f0
MELightControl::~MELightControl()
{
    if (m_unk0xa4) {
        m_unk0xa4->Release();
        m_unk0xa4 = NULL;
    }
}
