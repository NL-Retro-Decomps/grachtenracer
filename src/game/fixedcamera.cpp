#include "fixedcamera.h"
#include "engine/memath.h"

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x0052139c
static float g_unk0x52139c = MEDegToRad(60.0f);

// GLOBAL: GRACHTEN 0x00521398
static float g_unk0x521398 = MEDegToRad(30.0f);

// The cross product, returned by value; CFakeFloatingControl (0x00440540)
// and the function at 0x00494250 call it out of line. It is MEVector3::Cross
// inlined into a free function. name guessed
// FUNCTION: GRACHTEN 0x00440aa0
MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b) // name guessed
{
    return p_a.Cross(p_b);
}

// FUNCTION: GRACHTEN 0x00440b00
CFixedCamera::CFixedCamera() : MECameraControl(NULL), m_unk0xac(true), m_unk0xad(false)
{
}

// FUNCTION: GRACHTEN 0x00440b30
CString CFixedCamera::GetName()
{
    return "CFixedCamera";
}

// FUNCTION: GRACHTEN 0x00440b80
CFixedCamera::~CFixedCamera()
{
}
