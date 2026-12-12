#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"
#include "engine/memath.h"
class CGame;
extern CGame* g_game;

// CGame's frame time, the only part of it this file reads. name guessed
struct CGameFrameTime {
    undefined m_unk0x00[0x08]; // 0x00
    int m_frameTime;          // 0x08, name guessed
};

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

// The float's bits without the sign, by value. name guessed
static inline float AbsOf(float p_value)
{
    unsigned int bits = *(unsigned int*) &p_value & 0x7fffffff;
    return *(float*) &bits;
}

// Brings the angle into 0 to 2 pi, in place. name guessed
static inline float WrapAngle(float& p_angle)
{
    while (p_angle < 0.0f) {
        p_angle += 6.2831855f;
    }
    while (p_angle > 6.2831855f) {
        p_angle -= 6.2831855f;
    }
    return p_angle;
}

// The angles at 0xd8 that the camera turns to: the yaw from the point at 0xb8
// towards the focus, and the pitch from where the camera would be at the
// distance at 0xc8.
// FUNCTION: GRACHTEN 0x0041eae0
void MEPivotFocusCam::FUN_0041eae0()
{
    MEVector3 direction = (const MEVector3&) m_unk0xb8 - (const MEVector3&) m_focus; // name guessed
    (MEVector3&) m_unk0xd8 = direction.GetAngles();
    m_unk0xd8.m_unk0x00 = WrapAngle(m_unk0xd8.m_unk0x00);

    METransform matrix; // name guessed
    matrix.SetPosition((const MEVector3&) m_focus);
    matrix.FUN_0046a4d0(MEVector3(m_unk0xd8.m_unk0x00, 0.0f, 0.0f));
    float distance = m_unk0xc8; // name guessed
    matrix.Translate(matrix.GetAxisZ() * distance);
    MEVector3 offset = (const MEVector3&) m_unk0xb8 - matrix.GetPosition(); // name guessed
    m_unk0xd8.m_unk0x04 = offset.GetAngles().m_y;
    m_unk0xd8.m_unk0x08 = 0.0f;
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

// Turns the camera a step towards the angles at 0xd8 and the distance at 0xc8,
// at the speed at 0xe8; once all three have arrived it stops and keeps the
// matrix built from the focus and those angles. name guessed
// FUNCTION: GRACHTEN 0x0041ecf0
void MEPivotFocusCam::VTable0x08()
{
    if (m_unk0xf0) {
        return;
    }

    int frameTime = ((CGameFrameTime*) g_game)->m_frameTime; // name guessed: milliseconds
    if (m_unk0xc4 != m_unk0xc8) {
        m_unk0xc4 += (m_unk0xc8 - m_unk0xc4) * min(1.0f, frameTime * m_unk0xe8);
    }

    float angle = m_unk0xd8.m_unk0x00 - WrapAngle(m_unk0xcc.m_unk0x00); // name guessed
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    m_unk0xcc.m_unk0x00 += angle * min(1.0f, frameTime * m_unk0xe8);
    m_unk0xe4 = AbsOf(angle * m_unk0xe8 * 1000.0f);

    angle = m_unk0xd8.m_unk0x04 - WrapAngle(m_unk0xcc.m_unk0x04);
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    m_unk0xcc.m_unk0x04 += angle * min(1.0f, frameTime * m_unk0xe8);
    m_unk0xcc.m_unk0x08 = 0.0f;

    METransform matrix; // name guessed
    matrix.SetPosition((const MEVector3&) m_focus);
    matrix.FUN_0046a4d0(MEVector3(m_unk0xcc.m_unk0x00, 0.0f, m_unk0xcc.m_unk0x08));
    matrix.Translate(m_unk0xc4 * matrix.GetAxisZ());
    if (m_unk0xc4 > 0.0f) {
        matrix.FUN_0046a4d0(MEVector3(m_unk0xcc.m_unk0x00 - 3.1415927f, m_unk0xcc.m_unk0x04, m_unk0xcc.m_unk0x08));
    }
    else {
        matrix.FUN_0046a4d0((const MEVector3&) m_unk0xcc);
    }

    if (fabs(m_unk0xcc.m_unk0x00 - m_unk0xd8.m_unk0x00) <= MEDegToRad(0.5f) &&
        fabs(m_unk0xcc.m_unk0x04 - m_unk0xd8.m_unk0x04) <= MEDegToRad(0.5f) &&
        fabs(m_unk0xc4 - m_unk0xc8) <= 0.01f) {
        m_unk0xc8 = m_unk0xc4;
        m_unk0xd8.m_unk0x00 = m_unk0xcc.m_unk0x00;
        m_unk0xf0 = true;
    }
    m_matrix = matrix;
}
