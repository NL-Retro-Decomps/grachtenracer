#include "bridgebounds.h"

DECOMP_SIZE_ASSERT(CBridgeQuad, 0x28)
DECOMP_SIZE_ASSERT(CBridgeSpan, 0x24)
DECOMP_SIZE_ASSERT(CBridgeBounds, 0xb0)
DECOMP_SIZE_ASSERT(MERay, 0x20)

// FUNCTION: GRACHTEN 0x00433420
bool CBridgeSpan::FUN_00433420(MERay* p_ray, MEHit* p_hit)
{
    float depth = p_ray->m_sphere.m_center.m_y + p_ray->m_sphere.m_radius - m_height; // name guessed
    if (depth < 0.0f) {
        return false;
    }
    if (p_hit) {
        p_hit->m_unk0x00 = MEVector3(p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_y + (p_ray->m_sphere.m_radius - depth), p_ray->m_sphere.m_center.m_z);
        p_hit->m_unk0x0c = MEVector3(0.0f, -1.0f, 0.0f);
        p_hit->m_unk0x18 = depth;
    }
    for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
        float inside = MEVector2(p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_z).Dot(it->m_normal) + it->m_distance + p_ray->m_sphere.m_radius; // name guessed
        if (inside < 0.0f) {
            return false;
        }
        if (p_hit && inside < p_hit->m_unk0x18) {
            float distance = p_ray->m_sphere.m_radius - inside; // name guessed
            MEVector2 push = distance * it->m_normal; // name guessed
            p_hit->m_unk0x00 = MEVector3(push.m_x + p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_y, push.m_y + p_ray->m_sphere.m_center.m_z);
            MEVector2 normal = -it->m_normal; // name guessed
            p_hit->m_unk0x0c = MEVector3(normal.m_x, 0.0f, normal.m_y);
            p_hit->m_unk0x18 = inside;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00433860
bool CBridgeSpan::FUN_00433860(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
{
    MEVector2 from(p_from.m_x, p_from.m_z); // name guessed
    MEVector2 to(p_to.m_x, p_to.m_z);       // name guessed
    float drop = p_to.m_y - p_from.m_y;     // name guessed
    if (drop < 1e-08f) {
        return false;
    }
    float t = (m_height - p_from.m_y) / drop; // name guessed
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    MEVector2 delta = to - from; // name guessed
    MEVector2 step(delta.m_x * t, delta.m_y * t); // name guessed
    MEVector2 point(from.m_x + step.m_x, from.m_y + step.m_y); // name guessed
    for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
        MEVector2 offset = point - it->m_corner; // name guessed
        if (offset.m_x * it->m_edge.m_y - offset.m_y * it->m_edge.m_x < 0.0f) {
            return false;
        }
    }
    if (!p_hit) {
        return true;
    }
    p_hit->m_unk0x00 = MEVector3(point.m_x, m_height, point.m_y);
    p_hit->m_unk0x0c = MEVector3(0.0f, -1.0f, 0.0f);
    p_hit->m_unk0x18 = (p_to - p_hit->m_unk0x00).Length();
    return true;
}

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
    float maxX = p_ray->m_sphere.m_radius + p_ray->m_sphere.m_center.m_x; // name guessed
    float minX = p_ray->m_sphere.m_center.m_x - p_ray->m_sphere.m_radius; // name guessed
    float maxZ = p_ray->m_sphere.m_radius + p_ray->m_sphere.m_center.m_z; // name guessed
    float minZ = p_ray->m_sphere.m_center.m_z - p_ray->m_sphere.m_radius; // name guessed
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

// Goes down the sphere tree while the spheres touch the span; only the
// smallest ones give a hit. Without p_hit any hit will do, with it the
// highest. names guessed
// FUNCTION: GRACHTEN 0x004343d0
bool CBridgeBounds::FUN_004343d0(CBridgeSpan* p_span, MERay* p_ray, MEHit* p_hit)
{
    if (!p_span->FUN_00433420(p_ray, p_ray->m_children.size() > 0 ? NULL : p_hit)) {
        return false;
    }
    if (p_ray->m_children.empty()) {
        return true;
    }
    if (!p_hit) {
        for (int i = 0; i < p_ray->m_children.size(); i++) {
            if (FUN_004343d0(p_span, &p_ray->m_children[i], NULL)) {
                return true;
            }
        }
        return false;
    }
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (int j = 0; j < p_ray->m_children.size(); j++) {
        if (FUN_004343d0(p_span, &p_ray->m_children[j], &hit)) {
            if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                found = true;
                *p_hit = hit;
            }
        }
    }
    return found;
}
