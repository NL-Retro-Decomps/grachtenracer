#include "boatcamera.h"

// FUNCTION: GRACHTEN 0x00424550
CString CBoatCamera::GetName()
{
    return "Boat Camera";
}

// FUNCTION: GRACHTEN 0x0042fc30
void CBoatCamera::VTable0x44(MEControl* p_target)
{
    MECameraControl::VTable0x44(p_target);
    if (m_unk0xa0) {
        m_unk0xb8 = FUN_0042fcb0();
        m_unk0xbc = m_unk0xa0->m_matrix.GetPosition().m_y + m_unk0xb0;
    }
}

// STUB: GRACHTEN 0x0042fcb0
float CBoatCamera::FUN_0042fcb0()
{
    // TODO
    return 0.0f;
}
