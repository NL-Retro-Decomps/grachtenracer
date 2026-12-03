#include "aicontroller.h"
#include "engine/memath.h"

#include <float.h>

DECOMP_SIZE_ASSERT(CPathPosition, 0x1c)
DECOMP_SIZE_ASSERT(CPath, 0x1c)

// The AI's route through the waypoint graph. Every name here is a guess.

// FUNCTION: GRACHTEN 0x0045dd40
float CPathPosition::GetWidth() const
{
    return (1.0f - m_t) * m_from->m_width + m_to->m_width * m_t;
}

// 81.63%: the original stores y and reloads the scale; no shape tried here
// (operator-, a constructor, Dot, scaling in place) gives its order.
// FUNCTION: GRACHTEN 0x0045dd60
MEVector2 CPathPosition::GetDirection() const
{
    MEVector2 leg(m_to->m_position.m_x - m_from->m_position.m_x, m_to->m_position.m_y - m_from->m_position.m_y);
    float scale = 1.0f / (float) sqrt(leg.Dot(leg));
    return MEVector2(leg.m_x * scale, leg.m_y * scale);
}

// FUNCTION: GRACHTEN 0x0045e980
CPath::CPath() : m_start(NULL), m_unk0x14(0), m_unk0x18(0)
{
}

// FUNCTION: GRACHTEN 0x0045e9a0
CPath::~CPath()
{
}

// The waypoint the route reaches after p_leg legs.
// FUNCTION: GRACHTEN 0x0045e9d0
CPathNode* CPath::GetNode(int p_leg)
{
    return NodeAt(p_leg);
}

// FUNCTION: GRACHTEN 0x0045ea20
CPathEdge* CPath::GetEdge(int p_leg)
{
    if (p_leg < 0 || p_leg >= m_choices.size()) {
        return NULL;
    }
    CPathEdge* edge = NULL;
    CPathNode* node = NodeAt(p_leg);
    if (node) {
        edge = &node->m_edges[m_choices[p_leg]];
    }
    return edge;
}

// FUNCTION: GRACHTEN 0x0045eaa0
int CPath::GetChoice(int p_leg)
{
    if (p_leg < 0 || p_leg >= m_choices.size()) {
        return 0;
    }
    return m_choices[p_leg];
}

// FUNCTION: GRACHTEN 0x0045ead0
void CPath::FindNearest(const MEVector2& p_point, CPathPosition& p_pos)
{
    CPathNode* from = m_start;
    p_pos.m_distance = FLT_MAX;
    for (int i = 0; i < m_choices.size(); i++) {
        CPathNode* to = from->m_edges[m_choices[i]].m_target;
        float t = MEProjectOnSegment(from->m_position, to->m_position, p_point);
        MEVector2 leg = to->m_position - from->m_position;
        MEVector2 scaled(leg.m_x * t, leg.m_y * t);
        MEVector2 point(scaled.m_x + from->m_position.m_x, scaled.m_y + from->m_position.m_y);
        MEVector2 offset = p_point - point;
        float distance = offset.m_x * offset.m_x + offset.m_y * offset.m_y;
        if (distance < p_pos.m_distance) {
            p_pos.m_distance = distance;
            p_pos.m_from = from;
            p_pos.m_to = to;
            p_pos.m_t = t;
            p_pos.m_point = point;
            p_pos.m_leg = i;
        }
        from = to;
    }
    p_pos.m_distance = (float) sqrt(p_pos.m_distance);
}

// Moves p_pos p_distance further along the route; past the end it stops on
// the last waypoint. 96.92%: where the point lands, the original keeps the
// leg's x in memory and loads it back.
// FUNCTION: GRACHTEN 0x0045ebc0
void CPath::Advance(float p_distance, CPathPosition& p_pos)
{
    CPathNode* from = p_pos.m_from;
    int leg = p_pos.m_leg;
    MEVector2 offset = from->m_position - p_pos.m_point;
    float left = (float) sqrt(offset.m_x * offset.m_x + offset.m_y * offset.m_y) + p_distance;
    CPathNode* to = p_pos.m_to;
    for (; leg < m_choices.size(); leg++) {
        to = from->m_edges[m_choices[leg]].m_target;
        MEVector2 step = to->m_position - from->m_position;
        float length = (float) sqrt(step.m_x * step.m_x + step.m_y * step.m_y);
        if (left < length) {
            float t = left / length;
            p_pos.m_t = t;
            MEVector2 along(to->m_position.m_x - from->m_position.m_x, to->m_position.m_y - from->m_position.m_y);
            MEVector2 scaled(along.m_x * t, along.m_y * t);
            p_pos.m_point = MEVector2(scaled.m_x + from->m_position.m_x, scaled.m_y + from->m_position.m_y);
            p_pos.m_to = to;
            p_pos.m_from = from;
            p_pos.m_leg = leg;
            return;
        }
        left -= length;
        if (leg < m_choices.size() - 1) {
            from = to;
        }
    }
    p_pos.m_t = 1.0f;
    p_pos.m_point = to->m_position;
    p_pos.m_from = from;
    p_pos.m_to = to;
    p_pos.m_leg = m_choices.size() - 1;
}
