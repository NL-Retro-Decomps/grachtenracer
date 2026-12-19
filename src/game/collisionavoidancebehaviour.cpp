#include "behaviour.h"

#include "objectlist.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"

// FUNCTION: GRACHTEN 0x0045ae60
CCollisionAvoidanceBehaviour::CCollisionAvoidanceBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk)
{
    m_unk0x08 = p_unk2;
}

// STUB: GRACHTEN 0x0045ae80
void CCollisionAvoidanceBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    // TODO
}

// The distance between two points; the exe builds the difference through
// CThreeDwords' out-of-line constructor. name guessed
static inline float Distance(const MEVector3& p_a, const MEVector3& p_b)
{
    CThreeDwords difference(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z); // name guessed
    return sqrt(difference.m_unk0x00 * difference.m_unk0x00 + difference.m_unk0x04 * difference.m_unk0x04 + difference.m_unk0x08 * difference.m_unk0x08);
}

// Casts a ray p_length long from p_position along p_direction turned by
// p_angle about the vertical, against the canal's walls. Without a hit 0;
// within p_margin of the wall 1; otherwise the distance to the wall over the
// ray's length, both less the margin. names guessed
// FUNCTION: GRACHTEN 0x0045b1a0
float CCollisionAvoidanceBehaviour::FUN_0045b1a0(const MEVector3& p_position, MEVector3 p_direction, float p_length, float p_margin, float p_angle)
{
    float result = 0.0f; // name guessed
    MEVector3 end = p_position + METransform(MEVector3(0.0f, p_angle, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)).TransformPoint(p_direction) * p_length; // name guessed
    MEHit hit; // name guessed
    if (g_objectList.m_unk0x00->m_unk0x10->VTable0x2c(p_position, end, &hit, NULL)) {
        float distance = Distance(hit.m_unk0x00, p_position); // name guessed
        float range = Distance(end, p_position); // name guessed
        if (distance < p_margin) {
            return 1.0f;
        }
        distance -= p_margin;
        if (p_margin > distance) {
            distance = p_margin;
        }
        range -= p_margin;
        if (p_margin > range) {
            range = p_margin;
        }
        result = distance / range;
    }
    return result;
}
