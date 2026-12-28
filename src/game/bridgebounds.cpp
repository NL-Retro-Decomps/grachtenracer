/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "bridgebounds.h"
#include "engine/memath.h"

#include <algorithm>
#include <math.h>

DECOMP_SIZE_ASSERT(CBridgeQuadVector, 0x08)
DECOMP_SIZE_ASSERT(CBridgeQuad, 0x28)
DECOMP_SIZE_ASSERT(CBridgeSpan, 0x24)
DECOMP_SIZE_ASSERT(CBridgeBounds, 0xb0)
DECOMP_SIZE_ASSERT(MECollisionTree, 0x20)

// FUNCTION: GRACHTEN 0x00433420
bool CBridgeSpan::CollideSphere(const MESphere* p_sphere, MEHit* p_hit)
{
    float depth = p_sphere->m_center.m_y + p_sphere->m_radius - m_height; // name guessed
    if (depth < 0.0f) {
        return false;
    }
    if (p_hit) {
        p_hit->m_point = p_sphere->m_center + MEVector3(0.0f, p_sphere->m_radius - depth, 0.0f);
        p_hit->m_normal = MEVector3(0.0f, -1.0f, 0.0f);
        p_hit->m_depth = depth;
    }
    for (std::vector<CBridgeQuad>::iterator it = m_edges.begin(); it != m_edges.end(); it++) {
        float inside = MEVector2(p_sphere->m_center.m_x, p_sphere->m_center.m_z).Dot(it->m_normal) + it->m_distance + p_sphere->m_radius; // name guessed
        if (inside < 0.0f) {
            return false;
        }
        if (p_hit && inside < p_hit->m_depth) {
            float distance = p_sphere->m_radius - inside; // name guessed
            MEVector2 push = distance * it->m_normal; // name guessed
            p_hit->m_point = p_sphere->m_center + MEVector3(push.m_x, 0.0f, push.m_y);
            MEVector2 normal = -it->m_normal; // name guessed
            MEVector3 hitNormal(normal.m_x, 0.0f, normal.m_y); // name guessed
        p_hit->m_normal = hitNormal;
            p_hit->m_depth = inside;
        }
    }
    return true;
}

// The segment from p_from to p_to against the span: first coming down through
// its top (IntersectsTop), then through the side of each quad edge between the
// edge's ends and above the span's height. With p_hit, fills in the hit; the
// distance it compares and stores is from p_to to the hit found before, as
// in the exe. names guessed
// FUNCTION: GRACHTEN 0x004335b0
bool CBridgeSpan::IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
{
    bool hit = IntersectsTop(p_from, p_to, p_hit);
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
    for (std::vector<CBridgeQuad>::iterator it = m_edges.begin(); it != m_edges.end(); it++) {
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
        float distance = (p_to - p_hit->m_point).Length(); // name guessed
        if (hit && distance <= p_hit->m_depth) {
            continue;
        }
        MEVector3 diff = p_to - p_from; // name guessed
#pragma inline_depth(0) // the exe calls the vector constructor here
        MEVector3 step(diff.m_x * t, diff.m_y * t, diff.m_z * t); // name guessed
        MEVector3 hitPoint(step.m_x + p_from.m_x, step.m_y + p_from.m_y, step.m_z + p_from.m_z); // name guessed
        p_hit->m_point = hitPoint;
#pragma inline_depth()
        MEVector2 normal = -it->m_normal; // name guessed
#pragma inline_depth(0)
        MEVector3 hitNormal(normal.m_x, 0.0f, normal.m_y); // name guessed
        p_hit->m_normal = hitNormal;
#pragma inline_depth()
        p_hit->m_depth = distance;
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
bool CBridgeSpan::IntersectsTop(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit)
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
    for (std::vector<CBridgeQuad>::iterator it = m_edges.begin(); it != m_edges.end(); it++) {
        MEVector2 offset = point - it->m_corner; // name guessed
        if (offset.m_x * it->m_edge.m_y - offset.m_y * it->m_edge.m_x < 0.0f) {
            return false;
        }
    }
    if (!p_hit) {
        return true;
    }
    CBridgeSpanPoint hit(point, m_height); // name guessed
    p_hit->m_point = hit.GetPosition();
    p_hit->m_normal = MEVector3(0.0f, -1.0f, 0.0f);
    p_hit->m_depth = (p_to - p_hit->m_point).Length();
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
    std::vector<CBridgeSpan>::iterator it = m_spans.begin();
    while (it != m_spans.end() && p_point.m_x < it->m_min.m_x) {
        it++;
    }
    for (; it != m_spans.end(); it++) {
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
bool CBridgeBounds::Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    bool found = false; // name guessed
    float maxX = GetSphereRadius(p_ray->m_sphere) + p_ray->m_sphere.m_center.m_x; // name guessed
    float minX = p_ray->m_sphere.m_center.m_x - p_ray->m_sphere.m_radius; // name guessed
    float maxZ = GetSphereRadius(p_ray->m_sphere) + p_ray->m_sphere.m_center.m_z; // name guessed
    float minZ = p_ray->m_sphere.m_center.m_z - p_ray->m_sphere.m_radius; // name guessed
    MEHit hit; // name guessed
    std::vector<CBridgeSpan>::iterator it = m_spans.begin();
    while (it != m_spans.end() && maxX < it->m_min.m_x) {
        it++;
    }
    for (; it != m_spans.end(); it++) {
        if (minX <= it->m_max.m_x && maxZ >= it->m_min.m_y && minZ <= it->m_max.m_y) {
            if (CollideSpan(it, p_ray, p_hit ? &hit : NULL)) {
                if (!p_hit) {
                    return true;
                }
                if (!found || hit.m_depth > p_hit->m_depth) {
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
bool CBridgeBounds::CollideSpan(CBridgeSpan* p_span, MECollisionTree* p_ray, MEHit* p_hit)
{
    if (!p_span->CollideSphere(&p_ray->m_sphere, p_ray->m_children.size() > 0 ? NULL : p_hit)) {
        return false;
    }
    if (p_ray->m_children.empty()) {
        return true;
    }
    if (!p_hit) {
        for (int i = 0; i < p_ray->m_children.size(); i++) {
            if (CollideSpan(p_span, &p_ray->m_children[i], NULL)) {
                return true;
            }
        }
        return false;
    }
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (int j = 0; j < p_ray->m_children.size(); j++) {
        if (CollideSpan(p_span, &p_ray->m_children[j], &hit)) {
            if (!found || hit.m_depth > p_hit->m_depth) {
                found = true;
                *p_hit = hit;
            }
        }
    }
    return found;
}

// FUNCTION: GRACHTEN 0x00434540
bool CBridgeBounds::IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip)
{
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (std::vector<CBridgeSpan>::iterator it = m_spans.begin(); it != m_spans.end(); it++) {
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
        if (it->CollideSphere(&start, NULL)) {
            if (!p_hit) {
                return true;
            }
            p_hit->m_point = p_from;
            p_hit->m_normal = MEVector3(0.0f, 0.0f, 0.0f);
            p_hit->m_depth = (p_to - p_from).Length();
            p_hit->m_control = this;
            return true;
        }
        if (it->IntersectsLine(p_from, p_to, p_hit ? &hit : NULL)) {
            if (!p_hit) {
                return true;
            }
            if (!found || hit.m_depth > p_hit->m_depth) {
                found = true;
                *p_hit = hit;
                p_hit->m_control = this;
            }
        }
    }
    return found;
}

// Keep swap here so its temporary span inlines the quad vector destructor.
// In the loader, the depth used for the backward pass leaves a call instead.
void FUN_span_swap_holder(CBridgeSpan& p_left, CBridgeSpan& p_right) // name guessed
{
#pragma inline_depth(0)
    std::swap(p_left, p_right);
#pragma inline_depth()
}
