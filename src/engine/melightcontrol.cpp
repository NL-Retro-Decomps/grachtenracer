#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]);
}

// FUNCTION: GRACHTEN 0x004832f0
MELightControl::~MELightControl()
{
    if (m_unk0xa4) {
        m_unk0xa4->Release();
        m_unk0xa4 = NULL;
    }
}
