#include "bridgebounds.h"

#include <fstream>

DECOMP_SIZE_ASSERT(CBridgeQuad, 0x28)
DECOMP_SIZE_ASSERT(CBridgeSpan, 0x24)
DECOMP_SIZE_ASSERT(CBridgeBounds, 0xb0)
DECOMP_SIZE_ASSERT(MERay, 0x20)

// FUNCTION: GRACHTEN 0x00433420
bool CBridgeSpan::FUN_00433420(const MESphere* p_sphere, MEHit* p_hit)
{
    float depth = p_sphere->m_center.m_y + p_sphere->m_radius - m_height; // name guessed
    if (depth < 0.0f) {
        return false;
    }
    if (p_hit) {
        p_hit->m_unk0x00 = MEVector3(p_sphere->m_center.m_x, p_sphere->m_center.m_y + (p_sphere->m_radius - depth), p_sphere->m_center.m_z);
        p_hit->m_unk0x0c = MEVector3(0.0f, -1.0f, 0.0f);
        p_hit->m_unk0x18 = depth;
    }
    for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
        float inside = MEVector2(p_sphere->m_center.m_x, p_sphere->m_center.m_z).Dot(it->m_normal) + it->m_distance + p_sphere->m_radius; // name guessed
        if (inside < 0.0f) {
            return false;
        }
        if (p_hit && inside < p_hit->m_unk0x18) {
            float distance = p_sphere->m_radius - inside; // name guessed
            MEVector2 push = distance * it->m_normal; // name guessed
            p_hit->m_unk0x00 = MEVector3(push.m_x + p_sphere->m_center.m_x, p_sphere->m_center.m_y, push.m_y + p_sphere->m_center.m_z);
            MEVector2 normal = -it->m_normal; // name guessed
            p_hit->m_unk0x0c = MEVector3(normal.m_x, 0.0f, normal.m_y);
            p_hit->m_unk0x18 = inside;
        }
    }
    return true;
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x004335b0
bool CBridgeSpan::FUN_004335b0(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
{
    // TODO
    return false;
}
#pragma auto_inline(on)

// STUB: GRACHTEN 0x00433860
bool CBridgeSpan::FUN_00433860(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
{
    // A 76.92% body is in commit 53ce078. Its 1e-08f constant moves
    // charactermenu.obj's doubles onto the other 8-byte parity in our sorted
    // link order, which costs CCharacterMenu::VTable0x2c (0x00416170) its 0.05
    // label, so it waits for the link order to be fixed.
    return false;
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

// Reads the bridge from a text file: a list of points, then the spans, each
// a list of point numbers that are the corners of its quads. Each quad gets
// its edge to the next corner, and the spans end up sorted by m_minX.
// names guessed
// FUNCTION: GRACHTEN 0x00433b70
bool CBridgeBounds::Load(const char* p_name)
{
    std::ifstream file(p_name); // name guessed
    if (!file.is_open()) {
        return false;
    }

    std::vector<MEVector3> points; // name guessed
    int pointCount;                 // name guessed
    file >> pointCount;
    for (int i = 0; i < pointCount; i++) {
        MEVector3 point(0.0f, 0.0f, 0.0f); // name guessed
        file >> point.m_x >> point.m_y >> point.m_z;
        points.push_back(point);
    }

    int spanCount; // name guessed
    file >> spanCount;
    for (int j = 0; j < spanCount; j++) {
        CBridgeSpan span; // name guessed
        int quadCount;    // name guessed
        file >> quadCount;
        for (int k = 0; k < quadCount; k++) {
            int index; // name guessed
            file >> index;
            CBridgeQuad quad; // name guessed
            quad.m_corner = MEVector2(points[index].m_x, points[index].m_z);
            span.m_unk0x04.push_back(quad);
            span.m_height = points[index].m_y;
        }

        for (unsigned int n = 0; n < span.m_unk0x04.size(); n++) {
            CBridgeQuad& quad = span.m_unk0x04[n]; // name guessed
            quad.m_next = span.m_unk0x04[(n + 1) % span.m_unk0x04.size()].m_corner;
            MEVector2 edge = quad.m_next - quad.m_corner; // name guessed
            float scale = 1.0f / (float) sqrt(edge.LengthSquared()); // name guessed
            MEVector2 direction = edge * scale; // name guessed
            quad.m_edge = direction;
            quad.m_length = (quad.m_next - quad.m_corner).Length();
            quad.m_normal = MEVector2(quad.m_edge.m_y, -quad.m_edge.m_x);
            quad.m_distance = -quad.m_normal.Dot(quad.m_corner);
            if (n == 0) {
                span.m_minX = quad.m_corner.m_x;
                span.m_minZ = quad.m_corner.m_y;
                span.m_maxX = quad.m_corner.m_x;
                span.m_maxZ = quad.m_corner.m_y;
            }
            else {
                if (span.m_minX > quad.m_corner.m_x) {
                    span.m_minX = quad.m_corner.m_x;
                }
                if (span.m_minZ > quad.m_corner.m_y) {
                    span.m_minZ = quad.m_corner.m_y;
                }
                if (span.m_maxX < quad.m_corner.m_x) {
                    span.m_maxX = quad.m_corner.m_x;
                }
                if (span.m_maxZ < quad.m_corner.m_y) {
                    span.m_maxZ = quad.m_corner.m_y;
                }
            }
        }
        m_unk0xa0.push_back(span);
    }

    // A shaker sort by m_minX, both ways in turn. names guessed
    if (m_unk0xa0.size() > 1) {
        CBridgeSpan* last = m_unk0xa0.end() - 1;
        CBridgeSpan* lo = m_unk0xa0.begin();
        CBridgeSpan* hi = last;
        while (lo < hi) {
            CBridgeSpan* swapped = NULL;
            CBridgeSpan* it;
            for (it = lo; it < hi; it++) {
                if (it[1].m_minX < it->m_minX) {
                    std::swap(it[0], it[1]);
                    swapped = it;
                }
            }
            hi = swapped;
            swapped = last;
            for (it = hi; it > lo; it--) {
                if (it->m_minX < it[-1].m_minX) {
                    std::swap(it[-1], it[0]);
                    swapped = it;
                }
            }
            lo = swapped;
        }
    }
    return true;
}

// Whether the point is on or under a span and inside all its quad edges.
// 76.71%: the original loads x and z onto the FPU stack once before the
// quad loop; ours reads them from memory for each quad.
// FUNCTION: GRACHTEN 0x004341b0
bool CBridgeBounds::Contains(const MEVector3& p_point)
{
    std::vector<CBridgeSpan>::iterator it = m_unk0xa0.begin();
    while (it != m_unk0xa0.end() && p_point.m_x < it->m_minX) {
        it++;
    }
    for (; it != m_unk0xa0.end(); it++) {
        if (p_point.m_x <= it->m_maxX && p_point.m_z >= it->m_minZ && p_point.m_z <= it->m_maxZ
            && p_point.m_y >= it->m_height) {
            if (it->IsInside(p_point.m_x, p_point.m_z)) {
                return true;
            }
        }
    }
    return false;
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
    if (!p_span->FUN_00433420(&p_ray->m_sphere, p_ray->m_children.size() > 0 ? NULL : p_hit)) {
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

// FUNCTION: GRACHTEN 0x00434540
bool CBridgeBounds::VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip)
{
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (std::vector<CBridgeSpan>::iterator it = m_unk0xa0.begin(); it != m_unk0xa0.end(); it++) {
        if (p_from.m_x < it->m_minX && p_to.m_x < it->m_minX) {
            continue;
        }
        if (p_from.m_x > it->m_maxX && p_to.m_x > it->m_maxX) {
            continue;
        }
        // The exe compares the end with m_maxZ here, not m_minZ.
        if (p_from.m_z < it->m_minZ && p_to.m_z < it->m_maxZ) {
            continue;
        }
        if (p_from.m_z > it->m_maxZ && p_to.m_z > it->m_maxZ) {
            continue;
        }
        MESphere start; // name guessed: the start as a sphere of no size
        start.m_center = p_from;
        start.m_radius = 0.0f;
        if (it->FUN_00433420(&start, NULL)) {
            if (!p_hit) {
                return true;
            }
            p_hit->m_unk0x00 = p_from;
            p_hit->m_unk0x0c = MEVector3(0.0f, 0.0f, 0.0f);
            p_hit->m_control = this;
            p_hit->m_unk0x18 = (p_to - p_from).Length();
            return true;
        }
        if (it->FUN_004335b0(p_from, p_to, p_hit ? &hit : NULL)) {
            if (!p_hit) {
                return true;
            }
            if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                found = true;
                *p_hit = hit;
                p_hit->m_control = this;
            }
        }
    }
    return found;
}

// The holder below is not in the exe, names guessed. The exe keeps
// CBridgeSpan's quad list out of line: its size at 0x00435520, called by
// the span copy at 0x0043a7a0 and by the list's insert at 0x00435320 (the
// inventory splits that one at 0x00435345, so it cannot be claimed); the
// callers are not decompiled yet. Keep turns the inline depth off for one
// statement, which keeps the call as a call and makes VC6 emit the member;
// the derived class is only there so the protected _Destroy can be named.
// Delete all of it once the callers are decompiled.
struct CBridgeQuadVectorHolder : std::vector<CBridgeQuad> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CBridgeQuadVectorHolder::Keep() // name guessed
{
    CBridgeQuadVectorHolder v;
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
}
#pragma inline_depth()
