#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041f0f0
float MECameraControl::VTable0x48()
{
    return m_unk0xa8;
}

// FUNCTION: GRACHTEN 0x0048b1e0
void MECameraControl::VTable0x08()
{
    if (m_unk0xa0 && !m_unk0xa0->m_unk0x60) {
        MERelease(m_unk0xa0);
    }
}
