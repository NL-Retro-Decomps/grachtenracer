#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]);
}
