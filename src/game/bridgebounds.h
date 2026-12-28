/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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

    CBridgeQuadVector& operator=(const MEVector2& p_vector)
    {
        m_x = p_vector.m_x;
        m_y = p_vector.m_y;
        return *this;
    }
    operator const MEVector2&() const { return *(const MEVector2*) this; }
    MEVector2 operator-(const CBridgeQuadVector& p_other) const;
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
    explicit CBridgeQuad(const MEVector3& p_point);

    CBridgeQuadVector m_corner;     // 0x00, x and z on the ground plane, name guessed
    CBridgeQuadVector m_nextCorner; // 0x08
    CBridgeQuadVector m_edge;       // 0x10, the edge's direction, name guessed
    float m_length;                 // 0x18, the edge's length, name guessed
    CBridgeQuadVector m_normal;     // 0x1c, the edge's inward normal, name guessed
    float m_distance;               // 0x24, the edge line's offset along m_normal, name guessed
};

// The destructor calls it for each element. The linker kept one copy of all
// the empty one-argument functions: 0x00408f40 is a lone `ret 4`.
// TEMPLATE: GRACHTEN 0x00408f40
// std::allocator<CBridgeQuad>::destroy

// An element of CBridgeBounds' list. name guessed
struct CBridgeSpan { // SIZE 0x24, name guessed
    __forceinline CBridgeSpan();
    ~CBridgeSpan();

    // The forward pass in Load assigns two spans.
    // SYNTHETIC: GRACHTEN 0x00436080
    // CBridgeSpan::operator=

    // The loader copies a span in the forward pass of the sort.
    // SYNTHETIC: GRACHTEN 0x00436290
    // ??0CBridgeSpan@@QAE@ABU0@@Z

    // Whether the sphere reaches up through the span's height inside all its
    // quad edges; with p_hit, the shallowest push out. name guessed
    bool CollideSphere(const MESphere* p_sphere, MEHit* p_hit);
    // The segment against the span's top and the sides of its quad edges;
    // with p_hit, where. name guessed
    bool IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Whether the segment from p_from to p_to comes down through the span's
    // height inside all its quad edges; with p_hit, where. name guessed
    bool IntersectsTop(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit);

    // Inside every quad edge, on the ground plane. name guessed
    bool IsInside(const MEVector3& p_point)
    {
        for (std::vector<CBridgeQuad>::iterator it = m_edges.begin(); it != m_edges.end(); it++) {
            if (MEVector2(p_point.m_x, p_point.m_z).Dot(it->m_normal) + it->m_distance < 0.0f) {
                return false;
            }
        }
        return true;
    }

    float m_height;                   // 0x00, name guessed
    std::vector<CBridgeQuad> m_edges; // 0x04
    CBridgeQuadVector m_min;          // 0x14, minimum x and z, name guessed
    CBridgeQuadVector m_max;          // 0x1c, maximum x and z, name guessed
};

// FUNCTION: GRACHTEN 0x00434180
inline CBridgeSpan::~CBridgeSpan() {}
#pragma inline_depth(2)
__forceinline CBridgeSpan::CBridgeSpan() {}
#pragma inline_depth()

// The single-quad insert called by Load.
// TEMPLATE: GRACHTEN 0x00435320
// ?insert@?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@QAEPAUCBridgeQuad@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x00435e10
// ?_Ufill@?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@IAEXPAUCBridgeQuad@@IABU3@@Z

// The span swap and the quad insert both call size out of line.
// TEMPLATE: GRACHTEN 0x00435520
// std::vector<CBridgeQuad,std::allocator<CBridgeQuad> >::size

// The quad insert copies ranges through _Ucopy.
// TEMPLATE: GRACHTEN 0x00435dd0
// ?_Ucopy@?$vector@UCBridgeQuad@@V?$allocator@UCBridgeQuad@@@std@@@std@@IAEPAUCBridgeQuad@@PBU3@0PAU3@@Z

// The quad list's element construct, which the fill loop at 0x00435e10 and
// the _Ucopy call per element; the copy constructor above keeps VC6 from
// turning it into a rep movsd.
// TEMPLATE: GRACHTEN 0x00435f50
// ?_Construct@std@@YAXPAUCBridgeQuad@@ABU2@@Z

// The loader inserts a single span through the count overload.
// TEMPLATE: GRACHTEN 0x004359f0
// ?insert@?$vector@UCBridgeSpan@@V?$allocator@UCBridgeSpan@@@std@@@std@@QAEXPAUCBridgeSpan@@IABU3@@Z

// The span list's element construct, which the span list's insert (0x004359f0)
// calls per entry.
// TEMPLATE: GRACHTEN 0x00435fa0
// ?_Construct@std@@YAXPAUCBridgeSpan@@ABU2@@Z

// The quad list's operator=, called by the span list's insert and swap.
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
    bool IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, the farthest hit on the spans
    bool Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, the highest hit on the spans

    bool CollideSpan(CBridgeSpan* p_span, MECollisionTree* p_ray, MEHit* p_hit); // tests one span's quads
    bool Contains(const MEVector3& p_point); // name guessed: on or under a span, inside its quads
    bool Load(const char* p_path); // 0x00433b70, name guessed: false when the file can't be read

    std::vector<CBridgeSpan> m_spans; // 0xa0
};

// The formatted input stream in loadbridgebounds.cpp registers four locale facets.
// SYNTHETIC: GRACHTEN 0x0043a8f0
// $E61

#endif // BRIDGEBOUNDS_H
