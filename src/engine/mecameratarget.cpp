// The small file after the pivot/focus camera in the exe (0x0041f050 to
// 0x0041f13f): its locale initializer, the out-of-line copy of
// MEVector3::operator* (0x0041f070) that MEPivotFocusCam::Update calls,
// MECameraControl::SetTarget (0x0041f0a0, inline in mecontrol.h) and
// GetFieldOfView. The file name is guessed.
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041f0f0
float MECameraControl::GetFieldOfView()
{
    return m_fieldOfView;
}
