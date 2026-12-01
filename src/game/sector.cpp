#include "sector.h"

#include <float.h>

DECOMP_SIZE_ASSERT(MEBoundingBox, 0x28)
DECOMP_SIZE_ASSERT(CSector, 0x10c)

// FUNCTION: GRACHTEN 0x0044e160
CSector::CSector()
{
    // No height limit: the sector reaches from -FLT_MAX to FLT_MAX in y.
    m_unk0xb4.m_range[2] = -FLT_MAX;
    m_unk0xb4.m_range[3] = FLT_MAX;
}

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}

