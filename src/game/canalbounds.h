#ifndef CANALBOUNDS_H
#define CANALBOUNDS_H

#include "engine/mecontrol.h"

class CCanalBoundsNode;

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
