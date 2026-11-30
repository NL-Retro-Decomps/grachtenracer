#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041e8e0
CString MEPivotFocusCam::GetName()
{
    return "Pivot/Focus Camera";
}

// FUNCTION: GRACHTEN 0x0041e930
MEPivotFocusCam::~MEPivotFocusCam()
{
    if (m_unk0xec) {
        delete m_unk0xec;
    }
}

// FUNCTION: GRACHTEN 0x0041e9f0
void MEPivotFocusCam::VTable0x54(float p_unk, bool p_both)
{
    m_unk0xc8 = p_unk;
    FUN_0041eae0();
    if (p_both) {
        m_unk0xc4 = p_unk;
    }
    else {
        m_unk0xf0 = false;
    }
}

// FUNCTION: GRACHTEN 0x0041ec70
void MEPivotFocusCam::VTable0x5c(undefined4 p_unk)
{
    m_unk0xe8 = p_unk;
}
