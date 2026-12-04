#ifndef CANALBOUNDS_H
#define CANALBOUNDS_H

#include "engine/mecontrol.h"

class CCanalBoundsNode;

// A node of the tree inside CCanalBounds and CBridgeBounds; its helper at
// 0x0043b630 frees the children at 0x10 and 0x14 recursively. The class has
// no RTTI, so every name here is a guess.
// One corner of a node's outline. name guessed
struct CCanalBoundsPoint { // SIZE 0x2c
    MEVector2 m_position;          // 0x00, name guessed
    CCanalBoundsNode* m_neighbour; // 0x08, name guessed: the node on the other side of the edge to the next corner
    undefined m_unk0x0c[0x20];     // 0x0c
};

class CCanalBoundsNode { // SIZE ?, name guessed
public:
    void FUN_0043b630(); // 0x0043b630, not decompiled yet
    bool IsConvex() const; // name guessed
    void* Delete(int p_flags); // 0x0043ba20, name guessed

    float m_unk0x00;                           // 0x00, saved in the CPLG chunk with the next three
    float m_unk0x04;                           // 0x04
    float m_unk0x08;                           // 0x08
    float m_unk0x0c;                           // 0x0c
    CCanalBoundsNode* m_unk0x10;               // 0x10, a child
    CCanalBoundsNode* m_unk0x14;               // 0x14, a child
    std::vector<CCanalBoundsPoint> m_points;   // 0x18, name guessed
};

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed300
// SIZE 0xcc
class CCanalBounds : public MEControl {
public:
    CCanalBounds();
    // FUNCTION: GRACHTEN 0x0043b930
    // CCanalBounds::`scalar deleting destructor'
    virtual ~CCanalBounds();
    CString GetName();                                        // vtable+0x24
    bool VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl*); // vtable+0x30

    bool FUN_0043c970(undefined4 p_unk, MERay* p_ray, MEHit* p_hit); // 0x0043c970, not decompiled yet
    void LinkNodes(CCanalBoundsNode* p_a, CCanalBoundsNode* p_b); // name guessed

    std::vector<undefined4> m_unk0xa0; // 0xa0, element type not known yet
    CCanalBoundsNode* m_unk0xb0;      // 0xb0, the root of the tree
    MEVector3 m_unk0xb4;              // 0xb4, name guessed: the lowest corner, y left at 0
    MEVector3 m_unk0xc0;              // 0xc0, name guessed: the highest corner, y left at 0
};

#endif // CANALBOUNDS_H
