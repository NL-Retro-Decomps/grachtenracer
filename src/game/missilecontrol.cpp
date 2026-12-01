#include "missilecontrol.h"

// STUB: GRACHTEN 0x00462ea0
CMissileControl::CMissileControl(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d, undefined4 p_e) : MEModelControl(METransform(), false)
{
    // TODO
}

// STUB: GRACHTEN 0x00463070
CMissileControl::~CMissileControl()
{
    // TODO
}

// Effective match: the original clears m_unk0x60 before it loads m_unk0xbc.
// FUNCTION: GRACHTEN 0x00463210
void CMissileControl::VTable0x04()
{
    m_unk0x60 = false;
    if (m_unk0xbc) {
        m_unk0xbc->Release();
        m_unk0xbc = NULL;
    }
    if (m_unk0xd8) {
        m_unk0xd8->Release();
        m_unk0xd8 = NULL;
    }
}
