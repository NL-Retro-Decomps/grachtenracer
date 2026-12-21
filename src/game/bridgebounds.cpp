#include "library/newfstream.h"
#include "bridgebounds.h"
#include "engine/memath.h"

#include <algorithm>
#include <math.h>

DECOMP_SIZE_ASSERT(CBridgeQuadVector, 0x08)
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
        p_hit->m_unk0x00 = p_sphere->m_center + MEVector3(0.0f, p_sphere->m_radius - depth, 0.0f);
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
            p_hit->m_unk0x00 = p_sphere->m_center + MEVector3(push.m_x, 0.0f, push.m_y);
            MEVector2 normal = -it->m_normal; // name guessed
            MEVector3 hitNormal(normal.m_x, 0.0f, normal.m_y); // name guessed
        p_hit->m_unk0x0c = hitNormal;
            p_hit->m_unk0x18 = inside;
        }
    }
    return true;
}

// The segment from p_from to p_to against the span: first coming down through
// its top (FUN_00433860), then through the side of each quad edge between the
// edge's ends and above the span's height. With p_hit, fills in the hit; the
// distance it compares and stores is from p_to to the hit found before, as
// in the exe. names guessed
// FUNCTION: GRACHTEN 0x004335b0
bool CBridgeSpan::FUN_004335b0(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
{
    bool hit = FUN_00433860(p_from, p_to, p_hit); // name guessed
    if (!p_hit && hit) {
        return true;
    }
    MEVector2 from(p_from.m_x, p_from.m_z); // name guessed
    MEVector2 to(p_to.m_x, p_to.m_z);       // name guessed
    MEVector2 delta = to - from;            // name guessed
    float lengthSquared = delta.Dot(delta); // name guessed
    if (MEExponent(lengthSquared) <= -15) {
        return hit;
    }
    for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
        float approach = it->m_normal.m_y * delta.m_y + it->m_normal.m_x * delta.m_x; // name guessed
        if (approach < 1e-08f) {
            continue;
        }
        float t = -((it->m_normal.Dot(from) + it->m_distance) / approach); // name guessed
        if (t < 0.0f || t > 1.0f) {
            continue;
        }
        float rise = p_to.m_y - p_from.m_y; // name guessed
        if (rise * t + p_from.m_y < m_height) {
            continue;
        }
        MEVector2 move(delta.m_x * t, delta.m_y * t); // name guessed
        MEVector2 point(from.m_x + move.m_x, from.m_y + move.m_y); // name guessed
        float along = (point - it->m_corner).Dot(it->m_edge); // name guessed
        if (along < 0.0f || along > it->m_length) {
            continue;
        }
        if (!p_hit) {
            return true;
        }
        float distance = (p_to - p_hit->m_unk0x00).Length(); // name guessed
        if (hit && distance <= p_hit->m_unk0x18) {
            continue;
        }
        MEVector3 diff = p_to - p_from; // name guessed
#pragma inline_depth(0) // the exe calls the vector constructor here
        MEVector3 step(diff.m_x * t, diff.m_y * t, diff.m_z * t); // name guessed
        MEVector3 hitPoint(step.m_x + p_from.m_x, step.m_y + p_from.m_y, step.m_z + p_from.m_z); // name guessed
        p_hit->m_unk0x00 = hitPoint;
#pragma inline_depth()
        MEVector2 normal = -it->m_normal; // name guessed
#pragma inline_depth(0)
        MEVector3 hitNormal(normal.m_x, 0.0f, normal.m_y); // name guessed
        p_hit->m_unk0x0c = hitNormal;
#pragma inline_depth()
        p_hit->m_unk0x18 = distance;
        hit = true;
    }
    return hit;
}

// Lift the horizontal intersection onto the bridge deck. Constructing the
// two coordinates separately keeps the temporary Z in the original code.
// Names guessed.
struct CBridgeSpanPoint { // SIZE 0x0c, name guessed
    CBridgeSpanPoint(const MEVector2& p_point, float p_height) :
        m_height(p_height), m_point(p_point.m_x, p_point.m_y) {}

    MEVector3 GetPosition() const { return MEVector3(m_point.m_x, m_height, m_point.m_y); } // name guessed

    float m_height;    // 0x00, name guessed
    MEVector2 m_point; // 0x04, x and z, name guessed
};

DECOMP_SIZE_ASSERT(CBridgeSpanPoint, 0x0c)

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
    CBridgeSpanPoint hit(point, m_height); // name guessed
    p_hit->m_unk0x00 = hit.GetPosition();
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

// Whether the point is on or under a span and inside all its quad edges.
// FUNCTION: GRACHTEN 0x004341b0
bool CBridgeBounds::Contains(const MEVector3& p_point)
{
    std::vector<CBridgeSpan>::iterator it = m_unk0xa0.begin();
    while (it != m_unk0xa0.end() && p_point.m_x < it->m_min.m_x) {
        it++;
    }
    for (; it != m_unk0xa0.end(); it++) {
        if (p_point.m_x <= it->m_max.m_x && p_point.m_z >= it->m_min.m_y && p_point.m_z <= it->m_max.m_y
            && p_point.m_y >= it->m_height) {
            if (it->IsInside(p_point)) {
                return true;
            }
        }
    }
    return false;
}

static inline float GetSphereRadius(const MESphere& p_sphere) // name guessed
{
    return p_sphere.m_radius;
}

// FUNCTION: GRACHTEN 0x00434270
bool CBridgeBounds::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    bool found = false; // name guessed
    float maxX = GetSphereRadius(p_ray->m_sphere) + p_ray->m_sphere.m_center.m_x; // name guessed
    float minX = p_ray->m_sphere.m_center.m_x - p_ray->m_sphere.m_radius; // name guessed
    float maxZ = GetSphereRadius(p_ray->m_sphere) + p_ray->m_sphere.m_center.m_z; // name guessed
    float minZ = p_ray->m_sphere.m_center.m_z - p_ray->m_sphere.m_radius; // name guessed
    MEHit hit; // name guessed
    std::vector<CBridgeSpan>::iterator it = m_unk0xa0.begin();
    while (it != m_unk0xa0.end() && maxX < it->m_min.m_x) {
        it++;
    }
    for (; it != m_unk0xa0.end(); it++) {
        if (minX <= it->m_max.m_x && maxZ >= it->m_min.m_y && minZ <= it->m_max.m_y) {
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
        if (p_from.m_x < it->m_min.m_x && p_to.m_x < it->m_min.m_x) {
            continue;
        }
        if (p_from.m_x > it->m_max.m_x && p_to.m_x > it->m_max.m_x) {
            continue;
        }
        // The exe compares the end with the maximum z here.
        if (p_from.m_z < it->m_min.m_y && p_to.m_z < it->m_max.m_y) {
            continue;
        }
        if (p_from.m_z > it->m_max.m_y && p_to.m_z > it->m_max.m_y) {
            continue;
        }
        MESphere start; // name guessed: the start as a sphere of no size
        start.m_center.m_x = p_from.m_x;
        start.m_center.m_y = p_from.m_y;
        start.m_center.m_z = p_from.m_z;
        start.m_radius = 0.0f;
        if (it->FUN_00433420(&start, NULL)) {
            if (!p_hit) {
                return true;
            }
            p_hit->m_unk0x00 = p_from;
            p_hit->m_unk0x0c = MEVector3(0.0f, 0.0f, 0.0f);
            p_hit->m_unk0x18 = (p_to - p_from).Length();
            p_hit->m_control = this;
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

// Loads bridge spans from a text file, computes each quad's edge/normal/bounds,
// and sorts the spans by minimum X. names guessed
// FUNCTION: GRACHTEN 0x00433b70
bool CBridgeBounds::Load(const char* p_path)
{
    std::ifstream file(p_path);
    if (!file.is_open()) {
        return false;
    }

    std::vector<MEVector3> positions; // name guessed
    int positionCount; // name guessed
    file >> positionCount;
    for (int i = 0; i < positionCount; i++) {
        MEVector3 pos(0.0f, 0.0f, 0.0f); // name guessed
        file >> pos.m_x >> pos.m_y >> pos.m_z;
        MEVector3* posEnd = positions.end();
#pragma inline_depth(0)
        positions.insert(posEnd, pos);
#pragma inline_depth()
    }

    int spanCount; // name guessed
    file >> spanCount;
    for (int j = 0; j < spanCount; j++) {
        CBridgeSpan span; // name guessed
        int quadCount; // name guessed
        file >> quadCount;
        for (int k = 0; k < quadCount; k++) {
            int idx; // name guessed
            file >> idx;
            CBridgeQuad quad(positions[idx].m_x, positions[idx].m_z); // name guessed
            CBridgeQuad* quadEnd = span.m_unk0x04.end();
#pragma inline_depth(0)
            span.m_unk0x04.insert(quadEnd, quad);
#pragma inline_depth()
            span.m_height = positions[idx].m_y;
        }
        for (unsigned int q = 0; q < span.m_unk0x04.size(); q++) {
            CBridgeQuad& quad = span.m_unk0x04[q]; // name guessed
            quad.m_unk0x08 = span.m_unk0x04[(q + 1) % span.m_unk0x04.size()].m_corner;
            MEVector2 diff; // name guessed
            diff.m_x = quad.m_unk0x08.m_x - quad.m_corner.m_x;
            diff.m_y = quad.m_unk0x08.m_y - quad.m_corner.m_y;
#pragma inline_depth(0)
            float invLen = 1.0f / (float) sqrt(diff.LengthSquared()); // name guessed
            MEVector2 edge = diff * invLen; // name guessed
#pragma inline_depth()
            quad.m_edge.m_x = edge.m_x;
            quad.m_edge.m_y = edge.m_y;
            float dx = quad.m_unk0x08.m_x - quad.m_corner.m_x; // name guessed
            float dy = quad.m_unk0x08.m_y - quad.m_corner.m_y; // name guessed
            quad.m_length = (float) sqrt(dx * dx + dy * dy);
            quad.m_normal = CBridgeQuadVector(quad.m_edge.m_y, -quad.m_edge.m_x);
            quad.m_distance = -(quad.m_normal.m_x * quad.m_corner.m_x + quad.m_normal.m_y * quad.m_corner.m_y);
            if (q == 0) {
                span.m_min = quad.m_corner;
                span.m_max = quad.m_corner;
            }
            else {
                if (span.m_min.m_x > quad.m_corner.m_x) {
                    span.m_min.m_x = quad.m_corner.m_x;
                }
                if (span.m_min.m_y > quad.m_corner.m_y) {
                    span.m_min.m_y = quad.m_corner.m_y;
                }
                if (span.m_max.m_x < quad.m_corner.m_x) {
                    span.m_max.m_x = quad.m_corner.m_x;
                }
                if (span.m_max.m_y < quad.m_corner.m_y) {
                    span.m_max.m_y = quad.m_corner.m_y;
                }
            }
        }
        m_unk0xa0.push_back(span);
#pragma inline_depth(0)
    }
#pragma inline_depth()

    if (m_unk0xa0.end() - m_unk0xa0.begin() > 1) {
        CBridgeSpan* low = m_unk0xa0.begin();    // name guessed
        CBridgeSpan* last = m_unk0xa0.end() - 1; // name guessed
        CBridgeSpan* high = last;                // name guessed
        while (low < high) {
            CBridgeSpan* swapped = NULL; // name guessed
            CBridgeSpan* p;
            for (p = low; p < high; p++) {
                if (p[1].m_min.m_x < p[0].m_min.m_x) {
                    {
#pragma inline_depth(0)
                        CBridgeSpan tmp = p[0]; // name guessed
                        p[0] = p[1];
                        p[1] = tmp;
                    }
#pragma inline_depth()
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (p[0].m_min.m_x < p[-1].m_min.m_x) {
#pragma inline_depth(0)
                    std::swap(p[-1], p[0]);
#pragma inline_depth()
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
    return true;
}

// The holder below is not in the exe, names guessed. The exe keeps
// CBridgeSpan's quad list out of line: its size at 0x00435520, called by
// the span swap at 0x0043a7a0 and by the list's insert at 0x00435320 (the
// inventory splits that one at 0x00435345, so it cannot be claimed); the
// callers are not decompiled yet. Keep turns the inline depth off for one
// statement, which keeps the call as a call and makes VC6 emit the member;
// the derived class is only there so the protected _Destroy and _Ucopy can be
// named. Delete all of it once the callers are decompiled.
struct CBridgeQuadVectorHolder : std::vector<CBridgeQuad> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CBridgeQuadVectorHolder::Keep() // name guessed
{
    CBridgeQuadVectorHolder v;
    CBridgeQuadVectorHolder w; // name guessed
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
        v._Ucopy(v.begin(), v.end(), v.begin());
    }
    w = v; // keeps the operator= (0x00436380) out of line
}
#pragma inline_depth()

// The element's construct (0x00435f50), which the _Ucopy above calls per
// element; taking its address keeps VC6 from inlining it into the loop.
// name guessed
static void (*const g_constructQuad)(CBridgeQuad*, const CBridgeQuad&) =
    &std::_Construct<CBridgeQuad, CBridgeQuad>;

// The span list insert (0x004359f0) constructs entries through 0x00435fa0.
// The build keeps the copy out of line the same way. name guessed
static void (*const g_constructSpan)(CBridgeSpan*, const CBridgeSpan&) =
    &std::_Construct<CBridgeSpan, CBridgeSpan>;

// The compiler's assignment of one span (0x00436080), which the bridge loader
// (0x00433b70, not decompiled yet) calls twice. Calling it through a member
// pointer keeps it out of line until the loader is decompiled; an assignment
// under inline_depth(0) would generate it at that depth, with the quad list's
// operator= as a call instead of inlined as in the exe. Delete this with the
// other holders. names guessed
static CBridgeSpan& (CBridgeSpan::*g_assignSpan)(const CBridgeSpan&) = &CBridgeSpan::operator=;

void FUN_span_assign_holder(CBridgeSpan& p_to, const CBridgeSpan& p_from) // name guessed
{
    (p_to.*g_assignSpan)(p_from);
}

// The loader calls std::swap in its backward pass (0x004340a0). Remove this
// holder when the loader is decompiled. name guessed
void FUN_span_swap_holder(CBridgeSpan& p_left, CBridgeSpan& p_right)
{
#pragma inline_depth(0)
    std::swap(p_left, p_right);
#pragma inline_depth()
}

// VC6 cannot take the address of a destructor, so the compiler's destructor
// of one span is kept by a static object: its CRT start-up stub registers
// the destructor, which destroys the spans through it. Delete this once the
// callers are decompiled. name guessed
static std::vector<CBridgeSpan> g_spanList; // name guessed

// The span list's insert of p_count copies (0x004359f0), which the bridge
// loader (0x00433b70, not decompiled yet) calls; taking its address keeps it out
// of line. Delete this with the other holders. name guessed
static void (std::vector<CBridgeSpan>::*g_insertSpans)(CBridgeSpan*, unsigned int, const CBridgeSpan&) =
    &std::vector<CBridgeSpan>::insert;

// The quad list's insert fills its new entries through this, one element at
// a time; the caller (0x00435345, not decompiled yet) passes the quad list as
// this, which the body never reads. The pragma keeps the call a call.
// FUNCTION: GRACHTEN 0x00435e10
void CBridgeSpan::FillQuads(CBridgeQuad* p_out, unsigned int p_count, const CBridgeQuad& p_in)
{
#pragma inline_depth(0)
    while (p_count > 0) {
        std::_Construct(p_out, p_in);
        p_out++;
        p_count--;
    }
#pragma inline_depth()
}
