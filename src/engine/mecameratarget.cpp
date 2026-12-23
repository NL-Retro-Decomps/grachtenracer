// The small file after the pivot/focus camera in the exe (0x0041f050 to
// 0x0041f13f): its locale initializer, the out-of-line copy of
// MEVector3::operator* (0x0041f070) that MEPivotFocusCam::VTable0x08 calls,
// MECameraControl::VTable0x44 (0x0041f0a0, inline in mecontrol.h) and
// VTable0x48. The file name is guessed.
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041f0f0
float MECameraControl::VTable0x48()
{
    return m_unk0xa8;
}
