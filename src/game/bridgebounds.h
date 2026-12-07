#ifndef BRIDGEBOUNDS_H
#define BRIDGEBOUNDS_H

#include "engine/mecontrol.h"

// An element of CBridgeBounds' inner list. What it holds is not known yet.
// name guessed
struct CBridgeQuad { // SIZE 0x28, name guessed
    // The loader zeroes the four vectors; the length and the offset stay
    // unset until it computes them.
    CBridgeQuad() : m_corner(0.0f, 0.0f), m_next(0.0f, 0.0f), m_edge(0.0f, 0.0f), m_normal(0.0f, 0.0f) {}

    MEVector2 m_corner;         // 0x00, x and z on the ground plane, name guessed
    MEVector2 m_next;           // 0x08, the next quad's corner, name guessed
    MEVector2 m_edge;           // 0x10, the edge's direction, name guessed
    float m_length;             // 0x18, the edge's length, name guessed
    MEVector2 m_normal;         // 0x1c, the edge's inward normal, name guessed
    float m_distance;           // 0x24, the edge line's offset along m_normal, name guessed
};

// The destructor calls it for each element. The linker kept one copy of all
// the empty one-argument functions: 0x00408f40 is a lone `ret 4`.
// TEMPLATE: GRACHTEN 0x00408f40
// std::allocator<CBridgeQuad>::destroy

// An element of CBridgeBounds' list. name guessed
struct CBridgeSpan { // SIZE 0x24, name guessed
    CBridgeSpan() : m_minX(0.0f), m_minZ(0.0f), m_maxX(0.0f), m_maxZ(0.0f) {}

    // Whether the sphere reaches up through the span's height inside all its
    // quad edges; with p_hit, the shallowest push out. name guessed
    bool FUN_00433420(const MESphere* p_sphere, MEHit* p_hit);
    // The segment against the span's quads; with p_hit, where. not decompiled
    // yet; name guessed
    bool FUN_004335b0(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Whether the segment from p_from to p_to comes down through the span's
    // height inside all its quad edges; with p_hit, where. name guessed
    bool FUN_00433860(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Inside every quad edge, on the ground plane. name guessed
    bool IsInside(float p_x, float p_z)
    {
        for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
            if (p_x * it->m_normal.m_x + p_z * it->m_normal.m_y + it->m_distance < 0.0f) {
                return false;
            }
        }
        return true;
    }

    float m_height;                      // 0x00, name guessed
    std::vector<CBridgeQuad> m_unk0x04; // 0x04
    float m_minX;                        // 0x14, name guessed
    float m_minZ;                        // 0x18, name guessed
    float m_maxX;                        // 0x1c, name guessed
    float m_maxZ;                        // 0x20, name guessed
};

// The size of the quad list above. The exe keeps it out of line (0x00435520,
// called by the span copy at 0x0043a7a0 and by the list's insert at
// 0x00435320); the holder in bridgebounds.cpp keeps the copy in our build.
// names guessed
// TEMPLATE: GRACHTEN 0x00435520
// std::vector<CBridgeQuad,std::allocator<CBridgeQuad> >::size

// The helpers of CBridgeBounds::Load's vectors. names guessed
// TEMPLATE: GRACHTEN 0x00435550
// ?insert@?$vector@UMEVector3@@V?$allocator@UMEVector3@@@std@@@std@@QAEPAUMEVector3@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x00435dd0
// ?_Ucopy@?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@IAEPAUCBridgeQuad@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x00435f50
// ?_Construct@std@@YAXPAUCBridgeQuad@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x00436380
// ??4?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x004359f0
// ?insert@?$vector@UCBridgeSpan@@V?$allocator@UCBridgeSpan@@@std@@@std@@QAEXPAUCBridgeSpan@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00435fa0
// ?_Construct@std@@YAXPAUCBridgeSpan@@ABU2@@Z

// The compiler's assignment of the span: the vector's operator= inlined.
// FUNCTION: GRACHTEN 0x00436080
// CBridgeSpan::operator=

// VTABLE: GRACHTEN 0x004ed200
// SIZE 0xb0
class CBridgeBounds : public MEControl {
public:
    CBridgeBounds();
    // FUNCTION: GRACHTEN 0x00433a70
    // CBridgeBounds::`scalar deleting destructor'
    virtual ~CBridgeBounds();
    CString GetName(); // vtable+0x24
    bool VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, the farthest hit on the spans
    bool VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, the highest hit on the spans

    bool FUN_004343d0(CBridgeSpan* p_span, MERay* p_ray, MEHit* p_hit); // tests one span's quads
    bool Contains(const MEVector3& p_point); // name guessed: on or under a span, inside its quads
    bool Load(const char* p_name);           // name guessed: reads the spans from a file

    std::vector<CBridgeSpan> m_unk0xa0; // 0xa0
};

#endif // BRIDGEBOUNDS_H
