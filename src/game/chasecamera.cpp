#include "chasecamera.h"
#include "engine/memath.h"
#include "engine/metransform.h"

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

// The direction behind the target on the ground (its z axis turned round,
// without height), as a rotation: the matrix has that direction as its z axis,
// straight up as its y axis and the side between them as its x axis. Without a
// target, no rotation. names guessed
// 96.26%: in Normalize the original multiplies x by the scale without keeping
// a copy of the scale (fxch st(2); fmul st(2)); `back * scale`, `/ Length()`
// and a new vector from the products are all further off.
// FUNCTION: GRACHTEN 0x0043e680
MEQuaternion CChaseCamera::FUN_0043e680()
{
    if (m_unk0xa0 == NULL) {
        return MEQuaternion(0.0f, 0.0f, 0.0f, 1.0f);
    }

    MEVector3 axis = m_unk0xa0->m_matrix.GetAxisZ(); // name guessed
    MEVector3 back(-axis.m_x, 0.0f, -axis.m_z);     // name guessed
    if (MEExponent(back.LengthSquared()) <= -15) {
        back = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        back.Normalize();
    }
    MEVector3 up(0.0f, 1.0f, 0.0f);   // name guessed
    MEVector3 side = up.Cross(back); // name guessed

    METransform matrix; // name guessed
    matrix.m_unk0x00[0] = side.m_x;
    matrix.m_unk0x00[4] = side.m_y;
    matrix.m_unk0x00[8] = side.m_z;
    matrix.m_unk0x00[1] = up.m_x;
    matrix.m_unk0x00[5] = up.m_y;
    matrix.m_unk0x00[9] = up.m_z;
    matrix.m_unk0x00[2] = back.m_x;
    matrix.m_unk0x00[6] = back.m_y;
    matrix.m_unk0x00[10] = back.m_z;
    return MEQuaternion(matrix);
}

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
float MEQuaternion::LengthSquared() const
{
    return m_x * m_x + m_y * m_y + m_z * m_z + m_w * m_w;
}

// name guessed: multiplies the four values by p_scale. The original keeps
// this in eax (mov eax, ecx); five source shapes all compile to [ecx] here,
// so it stays at 37.04% (2026-12-05).
// FUNCTION: GRACHTEN 0x0043f2a0
void MEQuaternion::Scale(float p_scale)
{
    m_x *= p_scale;
    m_y *= p_scale;
    m_z *= p_scale;
    m_w *= p_scale;
}
