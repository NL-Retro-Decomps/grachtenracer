#include "bridgebounds.h"

DECOMP_SIZE_ASSERT(CBridgeQuad, 0x28)
DECOMP_SIZE_ASSERT(CBridgeSpan, 0x24)
DECOMP_SIZE_ASSERT(CBridgeBounds, 0xb0)

// FUNCTION: GRACHTEN 0x00433a00
CBridgeBounds::CBridgeBounds()
{
}

// FUNCTION: GRACHTEN 0x00433a40
CString CBridgeBounds::GetName()
{
    return "CBridgeBounds";
}

// FUNCTION: GRACHTEN 0x00433a90
CBridgeBounds::~CBridgeBounds()
{
}
