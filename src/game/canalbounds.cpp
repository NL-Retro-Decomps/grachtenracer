#include "canalbounds.h"

#include <algorithm>
#include <float.h>

#include "engine/memath.h"
#include "engine/methreedwords.h"

// The game's clear of m_unk0xa0 is the newer STL's out-of-line erase at
// 0x0043de00; this unused call keeps the build emitting that copy, the way
// FUN_anims_iterator_holder in boatcontrol.cpp does for std::list. name guessed
#pragma inline_depth(0)
void FUN_erase_holder(std::vector<CCanalBoundsNode*>& p_list) // name guessed
{
    p_list.erase(p_list.begin(), p_list.end());
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x0043b630
CCanalBoundsNode::~CCanalBoundsNode()
{
    delete m_unk0x10;
    delete m_unk0x14;
}

// FUNCTION: GRACHTEN 0x0043b6b0
void CCanalBoundsNode::AddPoint(const CCanalBoundsPoint& p_point)
{
    m_points.push_back(p_point);
    if (m_points.size() == 1) {
        m_unk0x00 = p_point.m_position.m_x;
        m_unk0x08 = p_point.m_position.m_x;
        m_unk0x04 = p_point.m_position.m_y;
        m_unk0x0c = p_point.m_position.m_y;
        return;
    }
    if (p_point.m_position.m_x < m_unk0x00) {
        m_unk0x00 = p_point.m_position.m_x;
    }
    if (p_point.m_position.m_x > m_unk0x08) {
        m_unk0x08 = p_point.m_position.m_x;
    }
    if (p_point.m_position.m_y < m_unk0x04) {
        m_unk0x04 = p_point.m_position.m_y;
    }
    if (p_point.m_position.m_y > m_unk0x0c) {
        m_unk0x0c = p_point.m_position.m_y;
    }
}

// Whether the outline turns the same way at every corner. name guessed
// FUNCTION: GRACHTEN 0x0043b760
bool CCanalBoundsNode::IsConvex() const
{
    if (m_points.size() < 3) {
        return false;
    }
    for (int i = 1; i < m_points.size(); i++) {
        int j = (i + 1) % m_points.size();
        int k = (j + 1) % m_points.size();
        const CCanalBoundsPoint& corner = m_points[j];
        MEVector2 next = m_points[k].m_position - corner.m_position;
        MEVector2 previous = m_points[i].m_position - corner.m_position;
        if (previous.m_x * next.m_y - previous.m_y * next.m_x <= 0.0f) {
            return false;
        }
    }
    return true;
}

DECOMP_SIZE_ASSERT(CCanalBoundsPoint, 0x2c)
DECOMP_SIZE_ASSERT(CCanalBoundsNode, 0x28)
DECOMP_SIZE_ASSERT(CCanalBounds, 0xcc)

// FUNCTION: GRACHTEN 0x0043b890
CCanalBounds::CCanalBounds() :
    m_unk0xb0(NULL), m_unk0xb4(FLT_MAX, 0.0f, FLT_MAX), m_unk0xc0(FLT_MIN, 0.0f, FLT_MIN)
{
}

// FUNCTION: GRACHTEN 0x0043b900
CString CCanalBounds::GetName()
{
    return "CCanalBounds";
}

// Deletes the root and its children; m_unk0xa0 is freed by its member
// destructor.
// names guessed
// FUNCTION: GRACHTEN 0x0043b950
CCanalBounds::~CCanalBounds()
{
    delete m_unk0xb0;
}

// Looks like the compiler's `scalar deleting destructor', but the destructor
// it calls stores no vtable pointer, so the class is not polymorphic. The
// shape is reproduced with an explicit helper and operator delete.
// The original calls this from ~CCanalBounds without inlining it; /Ob2 would.
// name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0043ba20
void* CCanalBoundsNode::Delete(int p_flags) // name guessed
{
    this->CCanalBoundsNode::~CCanalBoundsNode();
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}
#pragma auto_inline(on)

// The power of two of a float, read from its exponent bits. name guessed
static inline int GetExponent(float p_value)
{
    return (int)((*(unsigned long*)&p_value >> 23) & 0xff) - 0x7f;
}

// For close, nonnegative differences in minimum x, prefer the larger maximum x.
// FUNCTION: GRACHTEN 0x0043bf30
bool ComparePoints(const CCanalBoundsNode* p_a, const CCanalBoundsNode* p_b) // name guessed
{
    float difference = p_a->m_unk0x00 - p_b->m_unk0x00;
    if (difference < 0.0f) {
        return true;
    }
    // Compare the size of the difference through its exponent.
    return GetExponent(difference) <= -15 && p_a->m_unk0x08 > p_b->m_unk0x08;
}

// The loader repeats this pass until no more pairs can be joined. The
// original erases the second pointer without deleting the node.
// The original calls the point vector's _Destroy when merged goes out
// of scope. VC6 inlines that empty loop here. Names guessed.
// FUNCTION: GRACHTEN 0x0043bf80
int CCanalBounds::JoinPass(std::vector<CCanalBoundsNode*>& p_nodes)
{
    int joined = 0; // name guessed
    for (unsigned int i = 0; i < p_nodes.size(); i++) {
        for (unsigned int j = i + 1; j < p_nodes.size(); j++) {
            CCanalBoundsNode merged; // name guessed
            if (TryJoin(p_nodes[i], p_nodes[j], &merged)) {
                joined++;
                *p_nodes[i] = merged;
                p_nodes.erase(p_nodes.begin() + j);
                j--;
            }
        }
    }
    return joined;
}

// names guessed
static inline bool SameCorner(const MEVector2& p_a, const MEVector2& p_b)
{
    return MEExponent(p_a.m_x - p_b.m_x) <= -15 && MEExponent(p_a.m_y - p_b.m_y) <= -15;
}

// Try joining the outlines at a shared edge. Keep only a convex result.
// FUNCTION: GRACHTEN 0x0043c160
bool CCanalBounds::TryJoin(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b, CCanalBoundsNode* p_out)
{
    for (int i = 0; i < p_a->m_points.size(); i++) {
        int nextI = (i + 1) % p_a->m_points.size(); // name guessed
        const CCanalBoundsPoint& point = p_a->m_points[i];
        const CCanalBoundsPoint& next = p_a->m_points[nextI];
        for (int j = 0; j < p_b->m_points.size(); j++) {
            int nextJ = (j + 1) % p_b->m_points.size(); // name guessed
            const CCanalBoundsPoint& otherNext = p_b->m_points[nextJ];
            const CCanalBoundsPoint& other = p_b->m_points[j];
            if (SameCorner(point.m_position, otherNext.m_position) && SameCorner(next.m_position, other.m_position)) {
                JoinNodes(p_a, p_b, i, nextI, j, nextJ, p_out);
                if (p_out->IsConvex()) {
                    return true;
                }
            }
        }
    }
    return false;
}

// JoinNodes copies the first value before it compares, as a function that
// takes the floats by value does. names guessed
inline float MinFloat(float p_a, float p_b)
{
    return p_a < p_b ? p_a : p_b;
}

inline float MaxFloat(float p_a, float p_b)
{
    return p_a > p_b ? p_a : p_b;
}

// FUNCTION: GRACHTEN 0x0043c360
void CCanalBounds::JoinNodes(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b, unsigned int p_aEnd, unsigned int p_aStart,
                             unsigned int p_bEnd, unsigned int p_bStart, CCanalBoundsNode* p_out)
{
    while (p_aStart != p_aEnd) {
        p_out->m_points.push_back(p_a->m_points[p_aStart]);
        p_aStart = (p_aStart + 1) % p_a->m_points.size();
    }
    while (p_bStart != p_bEnd) {
        p_out->m_points.push_back(p_b->m_points[p_bStart]);
        p_bStart = (p_bStart + 1) % p_b->m_points.size();
    }
    p_out->m_unk0x00 = MinFloat(p_a->m_unk0x00, p_b->m_unk0x00);
    p_out->m_unk0x04 = MinFloat(p_a->m_unk0x04, p_b->m_unk0x04);
    p_out->m_unk0x08 = MaxFloat(p_a->m_unk0x08, p_b->m_unk0x08);
    p_out->m_unk0x0c = MaxFloat(p_a->m_unk0x0c, p_b->m_unk0x0c);
}

// Where an edge of p_a is also an edge of p_b (the same corners, the other
// way round), each node becomes the other's neighbour across it. name guessed
// FUNCTION: GRACHTEN 0x0043c4b0
void CCanalBounds::LinkNodes(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b)
{
    for (int i = 0; i < p_a->m_points.size(); i++) {
        const CCanalBoundsPoint& point = p_a->m_points[i];
        const CCanalBoundsPoint& next = p_a->m_points[(i + 1) % p_a->m_points.size()];
        for (int j = 0; j < p_b->m_points.size(); j++) {
            const CCanalBoundsPoint& other = p_b->m_points[j];
            const CCanalBoundsPoint& otherNext = p_b->m_points[(j + 1) % p_b->m_points.size()];
            if (SameCorner(point.m_position, otherNext.m_position) && SameCorner(next.m_position, other.m_position)) {
                p_a->m_points[i].m_neighbour = p_b;
                p_b->m_points[j].m_neighbour = p_a;
            }
        }
    }
}

// The first node is the root. Split the remaining nodes according to
// whether their x range fits inside the root's. Names guessed.
// FUNCTION: GRACHTEN 0x0043c660
CCanalBoundsNode* CCanalBounds::BuildTree(std::vector<CCanalBoundsNode*>& p_nodes)
{
    CCanalBoundsNode* root = p_nodes.front(); // name guessed
    p_nodes.erase(p_nodes.begin());
    std::vector<CCanalBoundsNode*> inside; // name guessed
    std::vector<CCanalBoundsNode*> outside; // name guessed
    while (!p_nodes.empty()) {
        if (p_nodes.front()->m_unk0x00 >= root->m_unk0x00 && p_nodes.front()->m_unk0x08 <= root->m_unk0x08) {
            inside.push_back(p_nodes.front());
        }
        else {
            outside.push_back(p_nodes.front());
        }
        p_nodes.erase(p_nodes.begin());
    }
    root->m_unk0x10 = inside.empty() ? NULL : BuildTree(inside);
    root->m_unk0x14 = outside.empty() ? NULL : BuildTree(outside);
    return root;
}

// FUNCTION: GRACHTEN 0x0043c7f0
CCanalBoundsNode* CCanalBounds::FindNode(const MEVector2& p_point)
{
    return FindNode(m_unk0xb0, p_point);
}

// FUNCTION: GRACHTEN 0x0043c8a0
CCanalBoundsNode* CCanalBounds::FindNode(CCanalBoundsNode* p_node, const MEVector2& p_point)
{
    while (p_node && p_node->m_unk0x00 <= p_point.m_x) {
        if (p_node->m_unk0x08 >= p_point.m_x) {
            if (p_point.m_y >= p_node->m_unk0x04 && p_point.m_y <= p_node->m_unk0x0c && p_node->Contains(p_point)) {
                return p_node;
            }
            CCanalBoundsNode* found = FindNode(p_node->m_unk0x10, p_point); // name guessed
            if (found) {
                return found;
            }
        }
        p_node = p_node->m_unk0x14;
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0043c950
bool CCanalBounds::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl*)
{
    return FUN_0043c970(NULL, p_ray, p_hit);
}

// FUNCTION: GRACHTEN 0x0043c970
bool CCanalBounds::FUN_0043c970(CCanalBoundsNode* p_node, MERay* p_ray, MEHit* p_hit)
{
    MEVector2 center(p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_z); // name guessed
    CCanalBoundsNode* node = NULL; // name guessed
    if (p_node) {
        if (p_node->IsInside(center)) {
            node = p_node;
        }
        else {
            for (std::vector<CCanalBoundsPoint>::iterator it = p_node->m_points.begin(); it != p_node->m_points.end(); it++) {
                if (it->m_neighbour && it->m_neighbour->IsInside(center)) {
                    node = it->m_neighbour;
                    break;
                }
            }
        }
    }
    if (!node) {
        node = FindNode(center);
        if (!node) {
            if (p_hit) {
                p_hit->m_unk0x00 = p_ray->m_sphere.m_center;
                p_hit->m_unk0x0c = MEVector3(0.0f, 0.0f, 0.0f);
                p_hit->m_unk0x18 = p_ray->m_sphere.m_radius;
                p_hit->m_control = this;
            }
            return true;
        }
    }
#pragma inline_depth(0)
    m_unk0xa0.clear();
#pragma inline_depth()
    float radius = p_ray->m_sphere.m_radius; // name guessed
    if (!FUN_0043ccd0(node, center, radius * radius, p_ray->m_children.size() > 0 ? NULL : p_hit)) {
        return false;
    }
    if (p_ray->m_children.size() == 0) {
        if (p_hit) {
            p_hit->m_unk0x00.m_y = p_ray->m_sphere.m_center.m_y;
        }
        return true;
    }
    unsigned int i; // name guessed
    if (!p_hit) {
        for (i = 0; i < p_ray->m_children.size(); i++) {
            if (FUN_0043c970(node, &p_ray->m_children[i], NULL)) {
                return true;
            }
        }
        return false;
    }
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (i = 0; i < p_ray->m_children.size(); i++) {
        if (FUN_0043c970(node, &p_ray->m_children[i], &hit)) {
            if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                *p_hit = hit;
            }
            found = true;
        }
    }
    return found;
}

static inline float Square(float p_value) // name guessed
{
    return p_value * p_value;
}

// FUNCTION: GRACHTEN 0x0043ccd0
bool CCanalBounds::FUN_0043ccd0(CCanalBoundsNode* p_node, const MEVector2& p_center, float p_radiusSquared, MEHit* p_hit)
{
    bool found = false; // name guessed
    m_unk0xa0.push_back(p_node);
    for (std::vector<CCanalBoundsPoint>::iterator it = p_node->m_points.begin(); it != p_node->m_points.end(); it++) {
        MEVector2 offset = p_center - it->m_position;     // name guessed
        float along = offset.m_y * it->m_direction.m_y + offset.m_x * it->m_direction.m_x; // name guessed
        float distance = offset.Dot(offset) - Square(along); // name guessed: squared
        if (distance > p_radiusSquared) {
            continue;
        }
        if (along < 0.0f) {
            MEVector2 corner = it->m_position - p_center; // name guessed
            distance = corner.Dot(corner);
            if (distance > p_radiusSquared) {
                continue;
            }
            along = 0.0f;
        }
        if (along > it->m_length) {
            MEVector2 corner = it->m_next - p_center; // name guessed
            distance = corner.Dot(corner);
            if (distance > p_radiusSquared) {
                continue;
            }
            along = it->m_length;
        }
        if (it->m_neighbour == NULL) {
            if (!p_hit) {
                return true;
            }
            float depth = sqrt(p_radiusSquared) - (distance < 0.0f ? 0.0 : sqrt(distance)); // name guessed
            if (!found || depth > p_hit->m_unk0x18) {
                MEVector2 step = along * it->m_direction; // name guessed
                MEVector2 point(step.m_x + it->m_position.m_x, step.m_y + it->m_position.m_y); // name guessed
                p_hit->m_unk0x00 = MEVector3(point.m_x, 0.0f, point.m_y);
                p_hit->m_unk0x0c = MEVector3(it->m_normal.m_x, 0.0f, it->m_normal.m_y);
                p_hit->m_unk0x18 = depth;
                p_hit->m_control = this;
            }
            found = true;
        }
        else if (std::find(m_unk0xa0.begin(), m_unk0xa0.end(), it->m_neighbour) == m_unk0xa0.end()
                 && FUN_0043ccd0(it->m_neighbour, p_center, p_radiusSquared, p_hit)) {
            found = true;
        }
    }
    return found;
}

// VTable0x2c below runs out of VC6's inline budget: it inlines the vector
// difference and Length but calls what is inside them, the constructor
// 0x00413490 (see engine/methreedwords.h) and LengthSquared (0x00423230).
// These two stand in for them there. names guessed
static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

#pragma inline_depth(0)
static inline float LengthOf(const CThreeDwords& p_vector)
{
    return sqrt(((const MEVector3&) p_vector).LengthSquared());
}
#pragma inline_depth()

// The segment from p_from to p_to, seen from above: from the node the start
// lies in, through the edges it crosses, to the nodes behind them. It is free
// when its end lies in a node it reaches; an edge without a node behind it is
// a wall, and p_hit gets the point where the segment meets it. names guessed
// FUNCTION: GRACHTEN 0x0043cf30
bool CCanalBounds::VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl*)
{
    MEVector2 from(p_from.m_x, p_from.m_z); // name guessed
    MEVector2 to(p_to.m_x, p_to.m_z);       // name guessed
    MEVector2 delta = to - from;            // name guessed
    // The exe calls the search here, where FindNode(const MEVector2&) inlines
    // its first level.
    CCanalBoundsNode* node; // name guessed
#pragma inline_depth(0)
    node = FindNode(m_unk0xb0, from);
#pragma inline_depth()
    if (!node) {
        if (p_hit) {
            p_hit->m_unk0x00 = p_from;
            p_hit->m_unk0x0c = MEVector3(0.0f, 0.0f, 0.0f);
            p_hit->m_unk0x18 = LengthOf(Difference(p_to, p_from));
            p_hit->m_control = this;
        }
        return true;
    }
    float t; // name guessed: how far along the segment it crosses the edge
    std::vector<CCanalBoundsPoint>::iterator it;
    if (MEExponent(delta.m_x * delta.m_x + delta.m_y * delta.m_y) > -15) {
        while (!node->IsInside(to)) {
            for (it = node->m_points.begin();; it++) {
                if (it == node->m_points.end()) {
                    return false;
                }
                float facing = delta.Dot(it->m_normal); // name guessed
                // The exe compares with a float constant (0x004ed350). A new float
            // constant puts the link order's vtables 4 bytes off the
            // original's and costs CCharacterMenu::VTable0x2c (0x00416170) its
            // float label (see charactermenu.cpp), so the double stands in.
            if (facing > -1e-08) {
                    continue;
                }
                t = -(from.Dot(it->m_normal) + it->m_distance) / facing;
                if (t < 0.0f || t > 1.0f) {
                    continue;
                }
                MEVector2 scaled(delta.m_x * t, delta.m_y * t);                // name guessed
                MEVector2 point(from.m_x + scaled.m_x, from.m_y + scaled.m_y); // name guessed
                float along = (point - it->m_position).Dot(it->m_direction);   // name guessed
                if (along >= 0.0f && along <= it->m_length) {
                    break;
                }
            }
            node = it->m_neighbour;
            if (!node) {
                if (p_hit) {
                    p_hit->m_unk0x00 = t * (const MEVector3&) Difference(p_to, p_from) + p_from;
                    p_hit->m_unk0x0c = (const MEVector3&) CThreeDwords(it->m_normal.m_x, 0.0f, it->m_normal.m_y);
                    p_hit->m_unk0x18 = LengthOf(Difference(p_to, p_hit->m_unk0x00));
                    p_hit->m_control = this;
                }
                return true;
            }
        }
    }
    return false;
}
