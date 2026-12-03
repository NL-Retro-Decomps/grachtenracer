#ifndef BRIDGEBOUNDS_H
#define BRIDGEBOUNDS_H

#include "engine/mecontrol.h"

// An element of CBridgeBounds' inner list. What it holds is not known yet.
// name guessed
struct CBridgeQuad { // SIZE 0x28, name guessed
    undefined4 m_unk0x00[0x0a]; // 0x00
};

// The destructor calls it for each element. The linker kept one copy of all
// the empty one-argument functions: 0x00408f40 is a lone `ret 4`.
// TEMPLATE: GRACHTEN 0x00408f40
// std::allocator<CBridgeQuad>::destroy

// An element of CBridgeBounds' list. name guessed
struct CBridgeSpan { // SIZE 0x24, name guessed
    // Whether the sphere touches the span; with p_hit, where. not decompiled
    // yet; name guessed
    bool FUN_00433420(MERay* p_ray, MEHit* p_hit); // 0x00433420

    undefined4 m_unk0x00;                // 0x00
    std::vector<CBridgeQuad> m_unk0x04; // 0x04
    float m_minX;                        // 0x14, name guessed
    float m_minZ;                        // 0x18, name guessed
    float m_maxX;                        // 0x1c, name guessed
    float m_maxZ;                        // 0x20, name guessed
};

// VTABLE: GRACHTEN 0x004ed200
// SIZE 0xb0
class CBridgeBounds : public MEControl {
public:
    CBridgeBounds();
    // FUNCTION: GRACHTEN 0x00433a70
    // CBridgeBounds::`scalar deleting destructor'
    virtual ~CBridgeBounds();
    CString GetName(); // vtable+0x24
    bool VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, the highest hit on the spans

    bool FUN_004343d0(CBridgeSpan* p_span, MERay* p_ray, MEHit* p_hit); // tests one span's quads

    std::vector<CBridgeSpan> m_unk0xa0; // 0xa0
};

#endif // BRIDGEBOUNDS_H
