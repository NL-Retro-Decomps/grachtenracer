#include "chasecamera.h"
#include "engine/memath.h"

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x004ed360
static const float g_unk0x4ed360 = 5.0f; // name guessed

// Copied from the constant above at start-up (0x0043e4b0).
// GLOBAL: GRACHTEN 0x00521174
static float g_unk0x521174 = g_unk0x4ed360;

// GLOBAL: GRACHTEN 0x00521170
static float g_unk0x521170 = MEDegToRad(90.0f);

// GLOBAL: GRACHTEN 0x0052116c
static float g_unk0x52116c = MEDegToRad(120.0f);

// FUNCTION: GRACHTEN 0x0043e4e0
CChaseCamera::CChaseCamera() :
    MECameraControl(NULL), m_unk0xac(g_unk0x521174), m_unk0xb0(0.0f, 0.0f, 0.0f, 1.0f), m_unk0xc0(g_unk0x521174),
    m_unk0xc4(g_unk0x521170), m_unk0xc8(true)
{
}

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
    static const float minimum = 0.0f;  // name guessed
    static const float maximum = 15.0f; // name guessed
    m_unk0xac = p_unk;
    if (m_unk0xac < minimum) {
        m_unk0xac = minimum;
    }
    else if (m_unk0xac > maximum) {
        m_unk0xac = maximum;
    }
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0043e680
CChaseCamera::Unk0xb0 CChaseCamera::FUN_0043e680()
{
    // TODO
    Unk0xb0 result;
    return result;
}
#pragma auto_inline(on)

// name guessed: keeps p_value between p_min and p_max and returns it
// FUNCTION: GRACHTEN 0x0043f220
float MEClamp(float& p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
    return p_value;
}

// name guessed: adds up the squares of the four values; the caller in
// 0x0043e7d0 takes the square root of the result
// FUNCTION: GRACHTEN 0x0043f270
float CChaseCamera::Unk0xb0::FUN_0043f270() const
{
    return m_unk0x00[0] * m_unk0x00[0] + m_unk0x00[1] * m_unk0x00[1] + m_unk0x00[2] * m_unk0x00[2] +
        m_unk0x00[3] * m_unk0x00[3];
}

// name guessed: multiplies the four values by p_scale. The original keeps
// this in eax (mov eax, ecx); five source shapes all compile to [ecx] here,
// so it stays at 37.04% (2026-12-05).
// FUNCTION: GRACHTEN 0x0043f2a0
void CChaseCamera::Unk0xb0::FUN_0043f2a0(float p_scale)
{
    m_unk0x00[0] *= p_scale;
    m_unk0x00[1] *= p_scale;
    m_unk0x00[2] *= p_scale;
    m_unk0x00[3] *= p_scale;
}
