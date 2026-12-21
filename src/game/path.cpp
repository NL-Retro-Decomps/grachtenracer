#include "aicontroller.h"
#include "engine/memath.h"
#include "engine/mevector3.h"
#include "gameinfo.h"

#include <float.h>

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The set of visited nodes
// builds its tree with it; the exe folded its constructor into the set of
// faces' (0x00496a50), which meface.cpp gives the same order.
template<>
inline void _Tree<CPathNode*, CPathNode*, set<CPathNode*, less<CPathNode*>, allocator<CPathNode*> >::_Kfn,
    less<CPathNode*>, allocator<CPathNode*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// Name guessed. A coloured line from p_a to p_b, drawn once; CPathNode::DrawEdge
// draws two of them. Defined in engine/meutil.cpp. Declared here rather than in
// engine/meutil.h: adding it there changed the instruction scheduling of
// CTrackMenu::VTable0x0c in other files (a regression), so it stays local.
void FUN_0048dc40(MEVector3* p_a, MEVector3* p_b, MEColor* p_color); // 0x0048dc40

DECOMP_SIZE_ASSERT(CPathPosition, 0x1c)
DECOMP_SIZE_ASSERT(CPath, 0x1c)
DECOMP_SIZE_ASSERT(CPath::Point, 0x08)
DECOMP_SIZE_ASSERT(CPathEdge, 0x08)
DECOMP_SIZE_ASSERT(CPathNode, 0x20)

// The AI's route through the waypoint graph. Every name here is a guess.

// FUNCTION: GRACHTEN 0x0045dd40
float CPathHit::GetWidth() const
{
    return (1.0f - m_t) * m_from->m_width + m_to->m_width * m_t;
}

// The length with the first square in parentheses: VC6 keeps parentheses
// around a float expression as their own node, and only this form stores y
// and squares x first, as the original does here. name guessed
static inline float LegLength(const MEVector2& p_leg)
{
    return sqrt((p_leg.m_x * p_leg.m_x) + p_leg.m_y * p_leg.m_y);
}

// The unit vector along p_leg; the scale in its own local, as
// MEVector2::Normalized has it. name guessed
static inline MEVector2 LegDirection(const MEVector2& p_leg)
{
    float scale = 1.0f / LegLength(p_leg); // name guessed
    return MEVector2(scale * p_leg.m_x, scale * p_leg.m_y);
}

// FUNCTION: GRACHTEN 0x0045dd60
MEVector2 CPathHit::GetDirection() const
{
    MEVector2 leg(m_to->m_position.m_x - m_from->m_position.m_x, m_to->m_position.m_y - m_from->m_position.m_y); // name guessed
    return LegDirection(leg);
}

// The racer AI calls it at 0x0045bbaa.
// The nodes a walk over the graph has seen; the graph has cycles. name guessed
// GLOBAL: GRACHTEN 0x00522260
std::set<CPathNode*> CPathNode::s_visitedNodes; // name guessed

// FUNCTION: GRACHTEN 0x0045dec0
void CPathNode::DeleteGraph()
{
    s_visitedNodes.clear();
    s_visitedNodes.insert(this);
    delete this;
}

// Deletes the nodes its edges lead to that no node has deleted yet.
// FUNCTION: GRACHTEN 0x0045dfb0
CPathNode::~CPathNode()
{
    for (unsigned int i = 0; i < m_edges.size(); i++) {
        if (s_visitedNodes.insert(m_edges[i].m_target).second) {
            delete m_edges[i].m_target;
        }
    }
}

// FUNCTION: GRACHTEN 0x0045e060
void CPathNode::UpdateTurns() // name guessed
{
    s_visitedNodes.clear();
    FUN_0045e120();
}

// The leg scaled by p_scale, inline here where the exe has an out-of-line
// MEVector2::operator* (0x00423210) for the other callers. The parentheses
// around y and around the first product keep VC6 from reordering the float
// operands, as in LegLength above. names guessed
static inline MEVector2 Scaled(float p_scale, const MEVector2& p_vector)
{
    MEVector2 result;
    result.m_x = p_vector.m_x * p_scale;
    result.m_y = (p_vector.m_y) * p_scale;
    return result;
}

static inline float DotProduct(const MEVector2& p_a, const MEVector2& p_b) // name guessed
{
    return (p_a.m_x * p_b.m_x) + p_a.m_y * p_b.m_y;
}

// Take the incoming direction by reference so VC6 passes the result of
// Normalized straight to Dot. Names guessed.
static inline float TurnAngle(const MEVector2& p_in, const MEVector2& p_out)
{
#pragma inline_depth(0)
    return fabs(acos(p_in.Dot(p_out)));
#pragma inline_depth()
}

// The turn value the walk gives to each node it reaches: at every target of
// this node, the sharpest turn from the way in to a way out, scaled down the
// more the graph turns. Names guessed.
// FUNCTION: GRACHTEN 0x0045e120
void CPathNode::FUN_0045e120() // name guessed
{
    if (!s_visitedNodes.insert(this).second) {
        return;
    }
    for (unsigned int i = 0; i < m_edges.size(); i++) {
        float best = 0.0f; // name guessed
        for (unsigned int j = 0; ; j++) {
            CPathNode* target = m_edges[i].m_target; // name guessed
            if (j >= target->m_edges.size()) {
                break;
            }
            CPathNode* next = target->m_edges[j].m_target; // name guessed
            MEVector2 v; // name guessed
            v.m_x = next->m_position.m_x - target->m_position.m_x; // name guessed
            v.m_y = next->m_position.m_y - target->m_position.m_y;
            float length = sqrt(v.LengthSquared()); // name guessed
            MEVector2 unit = v / length; // name guessed
            float angle = TurnAngle(target->m_position.Difference(m_position).Normalized(), unit); // name guessed
            if (best <= angle) {
                best = angle;
            }
        }
        if (best < 0.2617994f) { // name guessed
            m_edges[i].m_target->m_unk0x0c = 500.0f / 9.0f; // name guessed
        }
        else {
            // The parentheses keep VC6 from folding the two constants into one,
            // as the exe has two multiplies here (probed).
            m_edges[i].m_target->m_unk0x0c = (100.0f - (best * 0.63661975f) * 50.0f) * 0.27777778f; // name guessed
        }
        m_edges[i].m_target->FUN_0045e120();
    }
}

// FUNCTION: GRACHTEN 0x0045e290
float CPathNode::GetTurnAngle(int p_edge, int p_next)
{
    CPathNode* node = m_edges[p_edge].m_target;
    CPathNode* next = node->m_edges[p_next].m_target;
    MEVector2 out = next->m_position - node->m_position;
    out = (1.0f / LegLength(out)) * out;
    MEVector2 in = node->m_position - m_position;
    in = Scaled(1.0f / in.Length(), in);
    return acos(DotProduct(in, out));
}

// FUNCTION: GRACHTEN 0x0045e340
void CPathNode::FindNearest(const MEVector2& p_point, CPathHit& p_hit)
{
    s_visitedNodes.clear();
    p_hit.m_distance = FLT_MAX;
    FindNearestRecursive(p_point, p_hit);
    p_hit.m_distance = sqrt(p_hit.m_distance);
}

// FUNCTION: GRACHTEN 0x0045e410
void CPathNode::FindNearestRecursive(const MEVector2& p_point, CPathHit& p_hit)
{
    if (!s_visitedNodes.insert(this).second) {
        return;
    }
    for (unsigned int i = 0; i < m_edges.size(); i++) {
        float t = MEProjectOnSegment(m_position, m_edges[i].m_target->m_position, p_point); // name guessed
        MEVector2 step = t * (m_edges[i].m_target->m_position - m_position); // name guessed
        MEVector2 point;                                                      // name guessed
        point.m_x = step.m_x + m_position.m_x;
        point.m_y = step.m_y + m_position.m_y;
        MEVector2 offset = p_point - point; // name guessed
        float distance = offset.m_x * offset.m_x + offset.m_y * offset.m_y; // name guessed
        if (distance < p_hit.m_distance) {
            p_hit.m_from = this;
            p_hit.m_to = m_edges[i].m_target;
            p_hit.m_distance = distance;
            p_hit.m_t = t;
            p_hit.m_point = point;
        }
        m_edges[i].m_target->FindNearestRecursive(p_point, p_hit);
    }
}

void ReadPathNodeLink(CGameInfoParams& p_params, CGameInfoFile& p_file, CPathNode** p_out); // 0x00413370, name guessed

// Reads a waypoint's contents: its four floats (PROP), then one chunk per
// edge with the edge's float and the link to the waypoint it leads to.
// names guessed
// FUNCTION: GRACHTEN 0x0045e520
void ReadPathNodeContents(CGameInfoParams& p_params, CGameInfoFile& p_file, CPathNode* p_node) // name guessed
{
    CGameInfoFile prop(p_params); // name guessed
    ReadParamValue(p_params, &p_node->m_position.m_x);
    ReadParamValue(p_params, &p_node->m_position.m_y);
    ReadParamValue(p_params, &p_node->m_width);
    ReadParamValue(p_params, &p_node->m_unk0x0c);
    prop.Close();
    if (p_file.NextChunk()) {
        do {
            CGameInfoFile chunk(p_params); // name guessed
            p_node->m_edges.push_back(CPathEdge());
            CPathEdge& edge = p_node->m_edges.back(); // name guessed
            CGameInfoFile value(p_params); // name guessed
            ReadParamValue(p_params, &edge.m_unk0x00);
            value.Close();
            CGameInfoFile link(p_params); // name guessed
            ReadPathNodeLink(p_params, link, &edge.m_target);
            link.Close();
            chunk.Close();
            chunk.Close();
        } while (p_file.NextChunk());
    }
    p_file.Close();
}

// FUNCTION: GRACHTEN 0x0045e630
void CPathNode::DrawGraph()
{
    s_visitedNodes.clear();
    DrawLegs();
}

// FUNCTION: GRACHTEN 0x0045e740
inline void CPathNode::DrawLegs()
{
    if (s_visitedNodes.insert(this).second) {
        for (unsigned int i = 0; i < m_edges.size(); i++) {
            DrawEdge(i);
            m_edges[i].m_target->DrawLegs();
        }
    }
}

// The scale goes through a local before the out-of-line multiply. Names guessed.
static inline MEVector2 UnitEdge(const MEVector2& p_delta)
{
    float scale = 1.0f / (float) sqrt(p_delta.LengthSquared());
    return p_delta * scale;
}

// Build the first line with the two-float constructor. The parentheses
// here and on the perpendicular affect when VC6 loads the renderer.
// Helper and parameter names guessed.
static inline MEVector2 Shift(const MEVector2& p_normal, float p_width)
{
    return MEVector2((p_normal.m_x * p_width), p_normal.m_y * p_width);
}

// The two-float constructor also puts the node store in the right place
// in Append and DropFirst. Names guessed.
static inline MEVector2 Difference(const MEVector2& p_point, const MEVector2& p_delta)
{
    return MEVector2(p_point.m_x - p_delta.m_x, p_point.m_y - p_delta.m_y);
}

// Inline addition for the other side of the edge. Names guessed.
static inline MEVector2 Offset(const MEVector2& p_point, const MEVector2& p_delta)
{
    return MEVector2(p_point.m_x + p_delta.m_x, p_point.m_y + p_delta.m_y);
}

// Draws the edge to m_edges[p_edge].m_target as two parallel lines, one on
// each side of the leg, offset by the two nodes' widths along the leg's
// perpendicular; the 2D points become 3D with a zero y. names guessed
// FUNCTION: GRACHTEN 0x0045e7a0
void CPathNode::DrawEdge(int p_edge) // p_edge name guessed
{
    CPathNode* p_target = m_edges[p_edge].m_target; // name guessed
    MEVector2 dir = UnitEdge(Difference(m_position, p_target->m_position)); // name guessed
    MEVector2 normal = UnitEdge(MEVector2((-dir.m_y), dir.m_x)); // name guessed
    MEVector2 pA = Difference(m_position, Shift(normal, m_width)); // name guessed
    MEVector2 pB = Difference(p_target->m_position, Shift(normal, p_target->m_width)); // name guessed
    MEVector2 pC = Offset(m_position, m_width * normal); // name guessed
    MEVector2 pD = Offset(p_target->m_position, p_target->m_width * normal); // name guessed
    g_unk0x522e6c->FUN_00479850();
    g_unk0x522e6c->VTable0x18(METransform());
    {
        MEVector3 vB(pB.m_x, 0.0f, pB.m_y); // name guessed
        MEVector3 vA(pA.m_x, 0.0f, pA.m_y); // name guessed
        FUN_0048dc40(&vA, &vB, &g_colorWhite);
    }
    {
        // Only the second line calls the three-float constructor out of line.
#pragma inline_depth(0)
        MEVector3 vD(pD.m_x, 0.0f, pD.m_y); // name guessed
        MEVector3 vC(pC.m_x, 0.0f, pC.m_y); // name guessed
#pragma inline_depth()
        FUN_0048dc40(&vC, &vD, &g_colorWhite);
    }
    g_unk0x522e6c->FUN_00479870();
}

// FUNCTION: GRACHTEN 0x0045e980
CPath::CPath() : m_start(NULL), m_end(NULL), m_length(0.0f)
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
// the last waypoint. The two-float offset constructor puts the independent
// p_pos.m_to load after the squares, and the volatile stores keep both leg
// components in memory, so the point lands in the original's order.
// FUNCTION: GRACHTEN 0x0045ebc0
void CPath::Advance(float p_distance, CPathPosition& p_pos)
{
    CPathNode* from = p_pos.m_from;
    int leg = p_pos.m_leg;
    MEVector2 offset(from->m_position.m_x - p_pos.m_point.m_x, from->m_position.m_y - p_pos.m_point.m_y);
    float left = (float) sqrt(offset.m_x * offset.m_x + offset.m_y * offset.m_y) + p_distance;
    CPathNode* to = p_pos.m_to;
    for (; leg < m_choices.size(); leg++) {
        to = from->m_edges[m_choices[leg]].m_target;
        MEVector2 step = to->m_position - from->m_position;
        float length = (float) sqrt(step.m_x * step.m_x + step.m_y * step.m_y);
        if (left < length) {
            float t = left / length;
            p_pos.m_t = t;
            MEVector2 along;
            *(volatile float*) &along.m_x = to->m_position.m_x - from->m_position.m_x;
            *(volatile float*) &along.m_y = to->m_position.m_y - from->m_position.m_y;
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

// Starts the route again at p_start, without legs.
// FUNCTION: GRACHTEN 0x0045ed10
void CPath::Reset(CPathNode* p_start)
{
    m_choices.clear();
    m_start = p_start;
    m_end = p_start;
    m_length = 0.0f;
}

// Adds the leg along edge p_choice of the last node.
// FUNCTION: GRACHTEN 0x0045ed50
void CPath::Append(int p_choice)
{
    CPathNode* next = m_end->m_edges[p_choice].m_target;
    m_choices.push_back(p_choice);
    MEVector2 leg = Difference(next->m_position, m_end->m_position);
    m_end = next;
    m_length += (float) sqrt(leg.Dot(leg));
}

// Drops the first leg: the route starts at its second node.
// FUNCTION: GRACHTEN 0x0045edb0
void CPath::DropFirst()
{
    if (m_choices.size() > 0) {
        CPathNode* next = m_start->m_edges[m_choices.front()].m_target;
        MEVector2 leg = Difference(next->m_position, m_start->m_position);
        m_length -= (float) sqrt(leg.Dot(leg));
        m_start = next;
        m_choices.erase(m_choices.begin());
    }
}

// FUNCTION: GRACHTEN 0x0045ee20
float CPath::GetLength()
{
    return m_length;
}

// FUNCTION: GRACHTEN 0x0045ee30
CPathNode* CPath::GetEnd()
{
    return m_end;
}

// True when p_point lies beside leg p_leg, within the route's width there.
// FUNCTION: GRACHTEN 0x0045ee40
bool CPath::IsOnLeg(int p_leg, Point p_point)
{
    CPathNode* from = NodeAt(p_leg);
    CPathNode* to = NodeAt(p_leg + 1);
    MEVector2 leg(to->m_position.m_x - from->m_position.m_x, to->m_position.m_y - from->m_position.m_y);
    float t = (p_point - from->m_position).Dot(leg) / (leg.m_x * leg.m_x + (leg.m_y * leg.m_y));
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    float width = (1.0f - t) * from->m_width + to->m_width * t;
    MEVector2 along(leg.m_x * t, leg.m_y * t);                                                   // name guessed
    MEVector2 nearest(along.m_x + from->m_position.m_x, along.m_y + from->m_position.m_y);        // name guessed
    MEVector2 offset(p_point.m_x - nearest.m_x, p_point.m_y - nearest.m_y);                     // name guessed
    return width * width >= offset.Dot(offset);
}
