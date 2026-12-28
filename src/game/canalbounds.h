/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef CANALBOUNDS_H
#define CANALBOUNDS_H

#include "engine/mecontrol.h"

#include <string.h>

class CCanalBoundsNode;

// A node of the tree inside CCanalBounds and CBridgeBounds; its helper at
// 0x0043b630 frees the children at 0x10 and 0x14 recursively. The class has
// no RTTI, so every name here is a guess.
// One corner of a node's outline. name guessed
// The loader (0x0043d350) works out everything after 0x08 from the corners:
// the edge to the next corner, its direction, length and normal, and the
// normal's distance from the origin. Its default constructor clears all but the
// length.
struct CCanalBoundsPoint { // SIZE 0x2c
    CCanalBoundsPoint() : m_position(0.0f, 0.0f), m_neighbour(NULL), m_next(0.0f, 0.0f), m_direction(0.0f, 0.0f), m_normal(0.0f, 0.0f), m_distance(0.0f) {}

    // Project a position from bounds.txt onto the water. Name guessed.
    explicit CCanalBoundsPoint(const MEVector3& p_position) :
        m_position(p_position.m_x, p_position.m_z), m_neighbour(NULL), m_next(0.0f, 0.0f),
        m_direction(0.0f, 0.0f), m_normal(0.0f, 0.0f), m_distance(0.0f) {}

    // Like CBridgeQuad, the point is copy-constructed one member at a time.
    CCanalBoundsPoint(const CCanalBoundsPoint& p_other) // name guessed
    {
        m_position = p_other.m_position;
        m_neighbour = p_other.m_neighbour;
        m_next = p_other.m_next;
        m_direction = p_other.m_direction;
        // ReadNodeContents inserts the point before computing its length.
        memcpy(&m_length, &p_other.m_length, sizeof(m_length));
        m_normal = p_other.m_normal;
        m_distance = p_other.m_distance;
    }

    MEVector2 m_position;          // 0x00, name guessed
    CCanalBoundsNode* m_neighbour; // 0x08, name guessed: the node on the other side of the edge to the next corner
    MEVector2 m_next;              // 0x0c, name guessed: the next corner's position
    MEVector2 m_direction;         // 0x14, name guessed: towards the next corner, length 1
    float m_length;                // 0x1c, name guessed: of the edge
    MEVector2 m_normal;            // 0x20, name guessed
    float m_distance;              // 0x28, name guessed: minus the normal dotted with the position
};

// The insert calls _Construct for each point copied into uninitialized space.
// TEMPLATE: GRACHTEN 0x0043e390
// ?_Construct@std@@YAXPAUCCanalBoundsPoint@@ABU2@@Z

namespace std {
template<>
inline void allocator<CCanalBoundsPoint>::construct(CCanalBoundsPoint* p_dest, const CCanalBoundsPoint& p_point)
{
#pragma inline_depth(0)
    _Construct(p_dest, p_point);
#pragma inline_depth()
}
}

// The single insert used by the bridge loader (0x00433b70) and LoadText.
// TEMPLATE: GRACHTEN 0x00435550
// ?insert@?$vector@UMEVector3@@V?$allocator@UMEVector3@@@std@@@std@@QAEPAUMEVector3@@PAU3@ABU3@@Z

// JoinPass copies the merged node's points into the first node.
// TEMPLATE: GRACHTEN 0x0043dbd0
// std::vector<CCanalBoundsPoint,std::allocator<CCanalBoundsPoint> >::operator=

// The insert that push_back expands to, in the node loader (0x0043d350).
// TEMPLATE: GRACHTEN 0x0043de40
// std::vector<CCanalBoundsPoint,std::allocator<CCanalBoundsPoint> >::insert

// The sphere test at 0x0043c970 clears the visited nodes with a range erase.
// TEMPLATE: GRACHTEN 0x0043de00
// ?erase@?$vector@PAVCCanalBoundsNode@@V?$allocator@PAVCCanalBoundsNode@@@std@@@std@@QAEPAPAVCCanalBoundsNode@@PAPAV3@0@Z

// The insert the visited-node list's push_back expands to (0x0043ccd0).
// TEMPLATE: GRACHTEN 0x004a0da0
// ?insert@?$vector@PAVCCanalBoundsNode@@V?$allocator@PAVCCanalBoundsNode@@@std@@@std@@QAEPAPAVCCanalBoundsNode@@PAPAV3@ABQAV3@@Z

// The box around a node's outline. LoadText needs it to be a class of its own:
// only then does VC6 inline the node's constructor and still call the vector's.
// JoinPass copies the corners one by one, not as one block. Names guessed.
struct CCanalBoundsBox { // SIZE 0x10
    CCanalBoundsBox() : m_min(0.0f, 0.0f), m_max(0.0f, 0.0f) {}
    CCanalBoundsBox& operator=(const CCanalBoundsBox& p_other)
    {
        m_min = p_other.m_min;
        m_max = p_other.m_max;
        return *this;
    }

    MEVector2 m_min; // 0x00
    MEVector2 m_max; // 0x08
};

class CCanalBoundsNode { // SIZE 0x28, name guessed
public:
    // The link loader (0x0043e110) and LoadText build nodes with `new' (0x28
    // bytes) and this inline constructor.
    CCanalBoundsNode() : m_inside(NULL), m_outside(NULL) {}
    // FUNCTION: GRACHTEN 0x0043b630
    ~CCanalBoundsNode()
    {
        delete m_inside;
        delete m_outside;
    }
    // Adds a corner to the outline and grows the box around it. name guessed
    void AddPoint(const CCanalBoundsPoint& p_point);
    bool IsConvex() const; // name guessed
    // Whether the point is on the inner side of every edge. name guessed
    // FUNCTION: GRACHTEN 0x0043cc80
    bool Contains(const MEVector2& p_point)
    {
        for (std::vector<CCanalBoundsPoint>::iterator it = m_points.begin(); it != m_points.end(); it++) {
            MEVector2 offset = p_point - it->m_position; // name guessed
            if (offset.m_y * it->m_direction.m_x - offset.m_x * it->m_direction.m_y > 0.0f) {
                return false;
            }
        }
        return true;
    }
    // Inside the box and the outline. name guessed
    bool IsInside(const MEVector2& p_point)
    {
        if (p_point.m_x >= m_box.m_min.m_x && p_point.m_x <= m_box.m_max.m_x && p_point.m_y >= m_box.m_min.m_y
            && p_point.m_y <= m_box.m_max.m_y) {
            return Contains(p_point);
        }
        return false;
    }
    void* Delete(int p_flags); // 0x0043ba20, name guessed

    CCanalBoundsBox m_box;                   // 0x00, name guessed: saved in the CPLG chunk
    CCanalBoundsNode* m_inside;              // 0x10, a child
    CCanalBoundsNode* m_outside;             // 0x14, a child
    std::vector<CCanalBoundsPoint> m_points; // 0x18, name guessed
};

bool ComparePoints(const CCanalBoundsNode* p_a, const CCanalBoundsNode* p_b); // name guessed

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed300
// SIZE 0xcc
class CCanalBounds : public MEControl {
public:
    CCanalBounds();
    // FUNCTION: GRACHTEN 0x0043b930
    // CCanalBounds::`scalar deleting destructor'
    virtual ~CCanalBounds();
    CString GetName();                                              // vtable+0x24
    bool IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl*); // vtable+0x2c, the wall the segment meets
    bool Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl*); // vtable+0x30
    bool LoadText(const char* p_path); // name guessed: bounds.txt in the level editor

    // Whether the sphere tree touches the canal's walls; p_node is where to
    // look first. With p_hit, the deepest touch. name guessed
    bool CollideTree(CCanalBoundsNode* p_node, MECollisionTree* p_ray, MEHit* p_hit);
    // The circle against the walls of p_node, and through its open edges the
    // nodes beyond; with p_hit, the deepest touch. name guessed
    bool CollideCircle(CCanalBoundsNode* p_node, const MEVector2& p_center, float p_radiusSquared, MEHit* p_hit);
    void LinkNodes(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b); // name guessed
    int JoinPass(std::vector<CCanalBoundsNode*>& p_nodes); // name guessed
    CCanalBoundsNode* BuildTree(std::vector<CCanalBoundsNode*>& p_nodes); // name guessed
    // Looks for an edge p_a and p_b share and, for the first one whose join
    // is convex, leaves that join in p_out. False when there is none.
    // name guessed
    bool TryJoin(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b, CCanalBoundsNode* p_out);
    // Fills p_out with p_a's corners from p_aStart round to p_aEnd, then
    // p_b's from p_bStart round to p_bEnd, and the box around both. names guessed
    void JoinNodes(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b, unsigned int p_aEnd, unsigned int p_aStart,
                   unsigned int p_bEnd, unsigned int p_bStart, CCanalBoundsNode* p_out);
    // The node from p_node on (its children, then the next ones) whose box and
    // outline hold the point; NULL when none does. name guessed
    CCanalBoundsNode* FindNode(CCanalBoundsNode* p_node, const MEVector2& p_point);
    // The same search from the root of the tree. name guessed
    CCanalBoundsNode* FindNode(const MEVector2& p_point);

    std::vector<CCanalBoundsNode*> m_visited; // 0xa0, the nodes the sphere test has visited
    CCanalBoundsNode* m_root;                 // 0xb0, the root of the tree
    MEVector3 m_min;                          // 0xb4, the lowest corner, y left at 0
    MEVector3 m_max;                          // 0xc0, the highest corner, y left at 0
};

// The canal reader registers its locale facets after the chunk IDs.
// SYNTHETIC: GRACHTEN 0x0043e3e0
// $E560

#endif // CANALBOUNDS_H
