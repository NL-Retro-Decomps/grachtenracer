#include "canalbounds.h"

#include <float.h>

// A node of the tree inside CCanalBounds and CBridgeBounds; its helper at
// 0x0043b630 frees the children at 0x10 and 0x14 recursively. The class has
// no RTTI, so every name here is a guess.
// One corner of a node's outline. name guessed
struct CCanalBoundsPoint { // SIZE 0x2c
    MEVector2 m_position;      // 0x00, name guessed
    undefined m_unk0x08[0x24]; // 0x08
};

class CCanalBoundsNode { // SIZE ?, name guessed
public:
    void FUN_0043b630(); // 0x0043b630, not decompiled yet
    bool IsConvex() const; // name guessed
    void* Delete(int p_flags); // 0x0043ba20, name guessed

    undefined m_unk0x00[0x10];                 // 0x00
    CCanalBoundsNode* m_unk0x10;               // 0x10, a child
    CCanalBoundsNode* m_unk0x14;               // 0x14, a child
    std::vector<CCanalBoundsPoint> m_points;   // 0x18, name guessed
};

// STUB: GRACHTEN 0x0043b630
void CCanalBoundsNode::FUN_0043b630()
{
    // TODO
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

// STUB: GRACHTEN 0x0043b950
CCanalBounds::~CCanalBounds()
{
    // TODO
}

// Looks like the compiler's `scalar deleting destructor', but the destructor
// it calls stores no vtable pointer, so the class is not polymorphic. The
// shape is reproduced with an explicit helper and operator delete.
// name guessed
// FUNCTION: GRACHTEN 0x0043ba20
void* CCanalBoundsNode::Delete(int p_flags) // name guessed
{
    FUN_0043b630();
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}

// Orders two points for the tree inside CCanalBounds: p_a is not before p_b
// when its x (the float at +0x00) is larger; points within about 2^-14 of
// each other count as equal and are ordered by the float at +0x08.
// Free function, no class known. name guessed
// The power of two of a float, read from its exponent bits. name guessed
static inline int GetExponent(float p_value)
{
    return (int)((*(unsigned long*)&p_value >> 23) & 0xff) - 0x7f;
}

// FUNCTION: GRACHTEN 0x0043bf30
bool ComparePoints(const float* p_a, const float* p_b) // name guessed
{
    float difference = p_a[0] - p_b[0];
    if (difference < 0.0f) {
        return true;
    }
    // Compare the size of the difference through its exponent.
    return GetExponent(difference) <= -15 && p_a[2] > p_b[2];
}

// FUNCTION: GRACHTEN 0x0043c950
bool CCanalBounds::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl*)
{
    return FUN_0043c970(0, p_ray, p_hit);
}
