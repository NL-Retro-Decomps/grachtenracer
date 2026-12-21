#ifndef BRIDGEBOUNDS_H
#define BRIDGEBOUNDS_H

#include "engine/mecontrol.h"

// The eight-byte corner, edge or normal coordinates of a quad. The exe keeps
// the copy out of line where the inline depth stops (0x0043ad50). name guessed
struct CBridgeQuadVector { // SIZE 0x08, name guessed
    CBridgeQuadVector() : m_x(0.0f), m_y(0.0f) {}
    CBridgeQuadVector(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}
    CBridgeQuadVector(const CBridgeQuadVector& p_other) throw() : m_x(p_other.m_x), m_y(p_other.m_y)
    {
    }

    operator const MEVector2&() const { return *(const MEVector2*) this; }
    MEVector2 operator-() const
    {
        MEVector2 result;
        result.m_x = -m_x;
        result.m_y = -m_y;
        return result;
    }
    float Dot(const MEVector2& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y; }

    float m_x; // 0x00
    float m_y; // 0x04
};

// An element of CBridgeBounds' inner list. What it holds is not known yet.
// name guessed
struct CBridgeQuad { // SIZE 0x28, name guessed
    CBridgeQuad() {}
    CBridgeQuad(float p_x, float p_y) : m_corner(p_x, p_y) {}

    CBridgeQuadVector m_corner; // 0x00, x and z on the ground plane, name guessed
    CBridgeQuadVector m_unk0x08; // 0x08, name guessed
    CBridgeQuadVector m_edge;   // 0x10, the edge's direction, name guessed
    float m_length;             // 0x18, the edge's length, name guessed
    CBridgeQuadVector m_normal; // 0x1c, the edge's inward normal, name guessed
    float m_distance;           // 0x24, the edge line's offset along m_normal, name guessed
};

// The destructor calls it for each element. The linker kept one copy of all
// the empty one-argument functions: 0x00408f40 is a lone `ret 4`.
// TEMPLATE: GRACHTEN 0x00408f40
// std::allocator<CBridgeQuad>::destroy

// An element of CBridgeBounds' list. name guessed
struct CBridgeSpan { // SIZE 0x24, name guessed
    // The compiler's destructor of one span; the vector's operations call
    // it. The static list in bridgebounds.cpp keeps the copy in the build.
    // SYNTHETIC: GRACHTEN 0x00434180
    // CBridgeSpan::~CBridgeSpan

    // The compiler's assignment; the holder in bridgebounds.cpp keeps it.
    // SYNTHETIC: GRACHTEN 0x00436080
    // CBridgeSpan::operator=

    // The holder in bridgebound_span_copy.cpp keeps the compiler's copy constructor.
    // SYNTHETIC: GRACHTEN 0x00436290
    // ??0CBridgeSpan@@QAE@ABU0@@Z

    // Whether the sphere reaches up through the span's height inside all its
    // quad edges; with p_hit, the shallowest push out. name guessed
    bool FUN_00433420(const MESphere* p_sphere, MEHit* p_hit);
    // The segment against the span's top and the sides of its quad edges;
    // with p_hit, where. name guessed
    bool FUN_004335b0(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Whether the segment from p_from to p_to comes down through the span's
    // height inside all its quad edges; with p_hit, where. name guessed
    bool FUN_00433860(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Inside every quad edge, on the ground plane. name guessed
    bool IsInside(const MEVector3& p_point)
    {
        for (std::vector<CBridgeQuad>::iterator it = m_unk0x04.begin(); it != m_unk0x04.end(); it++) {
            if (MEVector2(p_point.m_x, p_point.m_z).Dot(it->m_normal) + it->m_distance < 0.0f) {
                return false;
            }
        }
        return true;
    }

    // Fills p_count quads at p_out with p_in; the insert (0x00435345, not
    // decompiled yet) calls it with this = the quad list below. The owner is
    // the game's vector, which this build cannot express; the member is
    // guessed. name guessed
    void FillQuads(CBridgeQuad* p_out, unsigned int p_count, const CBridgeQuad& p_in);

    float m_height;                     // 0x00, name guessed
    std::vector<CBridgeQuad> m_unk0x04; // 0x04
    CBridgeQuadVector m_min;            // 0x14, minimum x and z, name guessed
    CBridgeQuadVector m_max;            // 0x1c, maximum x and z, name guessed
};

// The size of the quad list above. The exe keeps it out of line (0x00435520,
// called by the span swap at 0x0043a7a0 and by the list's insert at
// 0x00435320); the holder in bridgebounds.cpp keeps the copy in our build.
// names guessed
// TEMPLATE: GRACHTEN 0x00435520
// std::vector<CBridgeQuad,std::allocator<CBridgeQuad> >::size

// The quad list's _Ucopy, which the insert calls per range; kept out of line
// by the holder in bridgebounds.cpp. names guessed
// TEMPLATE: GRACHTEN 0x00435dd0
// ?_Ucopy@?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@IAEPAUCBridgeQuad@@PBU3@0PAU3@@Z

// The quad list's element construct, which the fill loop at 0x00435e10 and
// the _Ucopy call per element; the copy constructor above keeps VC6 from
// turning it into a rep movsd. Kept out of line by taking its address in
// bridgebounds.cpp.
// TEMPLATE: GRACHTEN 0x00435f50
// ?_Construct@std@@YAXPAUCBridgeQuad@@ABU2@@Z

// The span list's insert of n copies; the holder in bridgebounds.cpp keeps it
// until the bridge loader is decompiled.
// TEMPLATE: GRACHTEN 0x004359f0
// ?insert@?$vector@UCBridgeSpan@@V?$allocator@UCBridgeSpan@@@std@@@std@@QAEXPAUCBridgeSpan@@IABU3@@Z

// The span list's element construct, which the span list's insert (0x004359f0)
// calls per entry; the holder in bridgebounds.cpp keeps it
// out of line. names guessed
// TEMPLATE: GRACHTEN 0x00435fa0
// ?_Construct@std@@YAXPAUCBridgeSpan@@ABU2@@Z

// The quad list's operator=, called by the span list's insert and swap.
// CBridgeQuadVectorHolder::Keep in bridgebounds.cpp keeps it out of line.
// TEMPLATE: GRACHTEN 0x00436380
// ??4?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@QAEAAV01@ABV01@@Z

// The backward pass of the bridge loader swaps adjacent spans. Names guessed.
// TEMPLATE: GRACHTEN 0x0043a7a0
// ?swap@std@@YAXAAUCBridgeSpan@@0@Z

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
    bool Load(const char* p_path); // 0x00433b70, name guessed: false when the file can't be read

    std::vector<CBridgeSpan> m_unk0xa0; // 0xa0
};

#endif // BRIDGEBOUNDS_H
