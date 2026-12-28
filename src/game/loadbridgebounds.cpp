/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// Both bounds readers include the stream specializations first.
#include "library/newfstream.h"
#include "engine/mecontrol.h"
#pragma inline_depth(1)
#include "bridgebounds.h"
#pragma inline_depth()

#include <algorithm>

// Emit the out-of-line basic_ios::init used by the streams (0x00467980).
template class std::basic_ios<char, std::char_traits<char> >;

// With the three position reads grouped below, VC6 otherwise calls the quad
// vector constructor. The chained assignment clears the start pointer first.
namespace std {
template <>
__forceinline vector<CBridgeQuad>::vector(const allocator_type& p_alloc) : allocator(p_alloc)
{
    _End = _Last = _First = NULL;
}
}

inline CBridgeQuad::CBridgeQuad(const MEVector3& p_point) : m_corner(p_point.m_x, p_point.m_z)
{
}

inline MEVector2 CBridgeQuadVector::operator-(const CBridgeQuadVector& p_other) const
{
    return MEVector2(m_x - p_other.m_x, m_y - p_other.m_y);
}

// Sweep both ways in order of increasing minimum X. Names guessed.
static inline void SortSpans(CBridgeSpan* p_first, CBridgeSpan* p_end)
{
    if (p_end - p_first <= 1) {
        return;
    }
    CBridgeSpan* low = p_first;
    CBridgeSpan* last = p_end - 1;
    CBridgeSpan* high = p_end - 1;
    while (low < high) {
        CBridgeSpan* swapped = NULL;
        CBridgeSpan* p;
        for (p = low; p < high; p++) {
            if (p[1].m_min.m_x < p[0].m_min.m_x) {
                std::swap(p[0], p[1]);
                swapped = p;
            }
        }
        high = swapped;
        swapped = last;
        for (p = high; p > low; p--) {
            if (p[0].m_min.m_x < p[-1].m_min.m_x) {
#pragma inline_depth(0)
                std::swap(p[-1], p[0]);
#pragma inline_depth()
                swapped = p;
            }
        }
        low = swapped;
    }
}

// name guessed
static inline MEVector2 SpanDirection(const CBridgeQuadVector& p_from, const CBridgeQuadVector& p_to)
{
    MEVector2 delta(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y);
    float length = sqrt(delta.LengthSquared());
    float scale = 1.0f / length;
    return delta * scale;
}

// name guessed
static inline void ReadPosition(std::istream& p_file, MEVector3& p_position)
{
    p_file >> p_position.m_x >> p_position.m_y >> p_position.m_z;
}

// Each span indexes the position list. The last corner gives the height.
// Names guessed.
// FUNCTION: GRACHTEN 0x00433b70
bool CBridgeBounds::Load(const char* p_path)
{
    std::ifstream file(p_path);
    if (!file.is_open()) {
        return false;
    }

    std::vector<MEVector3> positions;
    int positionCount;
    file >> positionCount;
    for (int i = 0; i < positionCount; i++) {
        MEVector3 position(0.0f, 0.0f, 0.0f);
        ReadPosition(file, position);
        positions.push_back(position);
    }

    int spanCount;
    file >> spanCount;
    for (int j = 0; j < spanCount; j++) {
        CBridgeSpan span;
        int pointCount;
        file >> pointCount;
        for (int k = 0; k < pointCount; k++) {
            int index;
            file >> index;
            span.m_edges.push_back(CBridgeQuad(positions[index]));
            span.m_height = positions[index].m_y;
        }
        for (unsigned int n = 0; n < span.m_edges.size(); n++) {
            CBridgeQuad& quad = span.m_edges[n];
            quad.m_nextCorner = span.m_edges[(n + 1) % span.m_edges.size()].m_corner;
            quad.m_edge = SpanDirection(quad.m_corner, quad.m_nextCorner);
            quad.m_length = (quad.m_nextCorner - quad.m_corner).Length();
            quad.m_normal = CBridgeQuadVector(quad.m_edge.m_y, -quad.m_edge.m_x);
            quad.m_distance = -quad.m_corner.Dot(quad.m_normal);

            if (n == 0) {
                span.m_min = quad.m_corner;
                span.m_max = quad.m_corner;
            }
            else {
                if (span.m_min.m_x > quad.m_corner.m_x) {
                    span.m_min.m_x = quad.m_corner.m_x;
                }
                if (span.m_min.m_y > quad.m_corner.m_y) {
                    span.m_min.m_y = quad.m_corner.m_y;
                }
                if (span.m_max.m_x < quad.m_corner.m_x) {
                    span.m_max.m_x = quad.m_corner.m_x;
                }
                if (span.m_max.m_y < quad.m_corner.m_y) {
                    span.m_max.m_y = quad.m_corner.m_y;
                }
            }
        }
        m_spans.push_back(span);
    }
    SortSpans(m_spans.begin(), m_spans.end());
    return true;
}
