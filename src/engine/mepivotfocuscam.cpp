#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"
#include "engine/memath.h"

#include <math.h>

// 53%: the original zeroes the four CThreeDwords members inline, ours calls
// CThreeDwords' constructor (0x00404520) for each; the rest of the diff follows
// from that. The same constructor is inlined in some callers and called in
// others, which is still an open question.
// FUNCTION: GRACHTEN 0x0041e7d0
MEPivotFocusCam::MEPivotFocusCam(CThreeDwords p_focus, CThreeDwords p_unk, float p_unk2)
    : MECameraControl(NULL), m_unk0xe8(0.001f), m_unk0xec(NULL), m_unk0xf0(false)
{
    VTable0x50(p_focus, 0);
    m_unk0xc8 = p_unk2;
    FUN_0041eae0();
    m_unk0xc4 = p_unk2;
    VTable0x58(p_unk, false);
    m_unk0xec = g_audioManager->GetStereoSource("Media\\Menu\\Main\\MainSel.wav", (MEObject*) this, false);
}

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

// FUNCTION: GRACHTEN 0x0041e990
void MEPivotFocusCam::VTable0x50(CThreeDwords p_focus, undefined4 p_unk)
{
    m_unk0xf0 = false;
    MEVector3 position = m_matrix.GetPosition();
    position.m_y = p_focus.m_unk0x04;
    m_matrix.SetPosition(position);
    m_focus = p_focus;
    FUN_0041eae0();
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

// FUNCTION: GRACHTEN 0x0041ea30
void MEPivotFocusCam::VTable0x58(CThreeDwords p_unk, bool p_now)
{
    m_unk0xb8 = p_unk;
    FUN_0041eae0();
    if (p_now) {
        m_unk0xcc = m_unk0xd8;
        return;
    }
    m_unk0xf0 = false;
    if (fabs(m_unk0xcc.m_unk0x00 - m_unk0xd8.m_unk0x00) > MEDegToRad(0.5f) ||
        fabs(m_unk0xcc.m_unk0x04 - m_unk0xd8.m_unk0x04) > MEDegToRad(0.5f)) {
        if (m_unk0xec) {
            m_unk0xec->VTable0x2c();
            m_unk0xec->VTable0x1c(false);
        }
    }
}

// FUNCTION: GRACHTEN 0x0041ec70
void MEPivotFocusCam::VTable0x5c(float p_unk)
{
    m_unk0xe8 = p_unk;
}

// True when either of the two angles at 0xcc is still more than half a degree
// away from the one at 0xd8 it is turning to. name guessed
// FUNCTION: GRACHTEN 0x0041ec80
bool MEPivotFocusCam::FUN_0041ec80() // name guessed
{
    return fabs(m_unk0xcc.m_unk0x00 - m_unk0xd8.m_unk0x00) > MEDegToRad(0.5f) ||
           fabs(m_unk0xcc.m_unk0x04 - m_unk0xd8.m_unk0x04) > MEDegToRad(0.5f);
}

// True when the numbers at 0xc4 and 0xc8 are more than 0.01 apart. name guessed
// FUNCTION: GRACHTEN 0x0041ecc0
bool MEPivotFocusCam::FUN_0041ecc0() // name guessed
{
    return fabs(m_unk0xc4 - m_unk0xc8) > 0.01f;
}
