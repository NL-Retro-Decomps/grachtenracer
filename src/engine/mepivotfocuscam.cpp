#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041e8e0
CString MEPivotFocusCam::GetName()
{
    return "Pivot/Focus Camera";
}

// FUNCTION: GRACHTEN 0x0041ec70
void MEPivotFocusCam::VTable0x5c(undefined4 p_unk)
{
    m_unk0xe8 = p_unk;
}
