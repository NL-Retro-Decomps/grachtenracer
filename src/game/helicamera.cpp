#include "helicamera.h"
#include "engine/memath.h"

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005215bc
static float g_unk0x5215bc = MEDegToRad(30.0f);

DECOMP_SIZE_ASSERT(CHeliCamera, 0xbc)

// FUNCTION: GRACHTEN 0x00442410
CHeliCamera::CHeliCamera() : MECameraControl(NULL), m_unk0xac(0.0f, 0.0f, 0.0f), m_unk0xb8(true)
{
}

// FUNCTION: GRACHTEN 0x00442450
CString CHeliCamera::GetName()
{
    return "CHeliCamera";
}

// FUNCTION: GRACHTEN 0x004424a0
CHeliCamera::~CHeliCamera()
{
}
