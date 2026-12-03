#include "sector.h"

#include <float.h>

DECOMP_SIZE_ASSERT(MEBoundingBox, 0x28)
DECOMP_SIZE_ASSERT(CSector, 0x10c)

// FUNCTION: GRACHTEN 0x0044e160
CSector::CSector()
{
    // No height limit: the sector reaches from -FLT_MAX to FLT_MAX in y.
    m_unk0xb4.m_minY = -FLT_MAX;
    m_unk0xb4.m_maxY = FLT_MAX;
}

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}


// FUNCTION: GRACHTEN 0x0044e340
bool CSector::Contains(const MEVector3& p_point)
{
    if (!m_unk0xb4.Contains(p_point)) {
        return false;
    }
    for (unsigned int i = 0; i < m_walls.size(); i++) {
        if (!p_point.IsInFrontOf(m_walls[i].m_plane)) {
            return false;
        }
    }
    return true;
}
