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

// FUNCTION: GRACHTEN 0x00434270
bool CBridgeBounds::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    bool found = false; // name guessed
    float maxX = p_ray->m_radius + p_ray->m_center.m_x; // name guessed
    float minX = p_ray->m_center.m_x - p_ray->m_radius; // name guessed
    float maxZ = p_ray->m_radius + p_ray->m_center.m_z; // name guessed
    float minZ = p_ray->m_center.m_z - p_ray->m_radius; // name guessed
    MEHit hit; // name guessed
    std::vector<CBridgeSpan>::iterator it = m_unk0xa0.begin();
    while (it != m_unk0xa0.end() && maxX < it->m_minX) {
        it++;
    }
    for (; it != m_unk0xa0.end(); it++) {
        if (minX <= it->m_maxX && maxZ >= it->m_minZ && minZ <= it->m_maxZ) {
            if (FUN_004343d0(it, p_ray, p_hit ? &hit : NULL)) {
                if (!p_hit) {
                    return true;
                }
                if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                    *p_hit = hit;
                    p_hit->m_control = this;
                    found = true;
                }
            }
        }
    }
    return found;
}

// STUB: GRACHTEN 0x004343d0
bool CBridgeBounds::FUN_004343d0(CBridgeSpan* p_span, MERay* p_ray, MEHit* p_hit)
{
    // TODO
    return false;
}
