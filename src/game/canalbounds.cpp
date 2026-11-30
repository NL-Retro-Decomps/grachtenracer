#include "canalbounds.h"

// FUNCTION: GRACHTEN 0x0043b900
CString CCanalBounds::GetName()
{
    return "CCanalBounds";
}

// STUB: GRACHTEN 0x0043b950
CCanalBounds::~CCanalBounds()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0043c950
bool CCanalBounds::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl*)
{
    return FUN_0043c970(0, p_ray, p_hit);
}
