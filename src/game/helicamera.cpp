#include "helicamera.h"
#include "engine/memath.h"

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005215bc
static float g_unk0x5215bc = MEDegToRad(30.0f);

// FUNCTION: GRACHTEN 0x00442450
CString CHeliCamera::GetName()
{
    return "CHeliCamera";
}

// FUNCTION: GRACHTEN 0x004424a0
CHeliCamera::~CHeliCamera()
{
}
