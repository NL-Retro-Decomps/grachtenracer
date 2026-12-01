#include "chasecamera.h"

// FUNCTION: GRACHTEN 0x0043e550
CString CChaseCamera::GetName()
{
    return "CChaseCamera";
}

// FUNCTION: GRACHTEN 0x0043e5a0
CChaseCamera::~CChaseCamera()
{
}

// FUNCTION: GRACHTEN 0x0043e5b0
void CChaseCamera::VTable0x44(MEControl* p_target)
{
    MECameraControl::VTable0x44(p_target);
    m_unk0xb0 = FUN_0043e680();
}

// FUNCTION: GRACHTEN 0x0043e630
void CChaseCamera::FUN_0043e630(float p_unk) // name guessed
{
    m_unk0xac = p_unk;
    if (m_unk0xac < 0.0f) {
        m_unk0xac = 0.0f;
    }
    if (m_unk0xac > 15.0f) {
        m_unk0xac = 15.0f;
    }
}

// STUB: GRACHTEN 0x0043e680
CChaseCamera::Unk0xb0 CChaseCamera::FUN_0043e680()
{
    // TODO
    Unk0xb0 result;
    return result;
}
