#include "behaviour.h"

#include "aicontroller.h"
#include "objectlist.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"

// FUNCTION: GRACHTEN 0x0045ae60
CCollisionAvoidanceBehaviour::CCollisionAvoidanceBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk)
{
    m_unk0x08 = p_unk2;
}

// GLOBAL: GRACHTEN 0x004edb38
static const double g_steeringThreshold = 0.1; // name guessed

// The boat's wall-avoidance step. It turns the boat's forward axis to a
// horizontal direction, casts five rays against the canal's walls and writes
// a steering value for the left, the middle and the right. When the boat is
// on its route (within the route's width) it writes nothing. Names guessed.
// FUNCTION: GRACHTEN 0x0045ae80
void CCollisionAvoidanceBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    MEControl* boat = controller->m_control;

    dynamic_cast<MEPhysicsNavigator*>(boat->m_navigator); // name guessed: the result is not used

    MEVector3 position = boat->m_matrix.GetPosition();

    if (m_unk0x08 != 0) {
        CPathPosition pathPosition;
        MEVector2 point(position.m_x, position.m_z);
        ((CPath*)m_unk0x08)->FindNearest(point, pathPosition);
        if (pathPosition.m_distance < pathPosition.GetWidth()) {
            return;
        }
    }

    MEVector3 direction = -boat->m_matrix.GetAxisZ(); // name guessed
    direction.m_y = 0.0f;
    float length; // name guessed
#pragma inline_depth(0)
    length = (float) sqrt(direction.LengthSquared());
#pragma inline_depth()
    direction.Scale(1.0f / length);

    // The second ray on each side has half the weight.
    float left = FUN_0045b1a0(position, direction, 25.0f, 10.0f, -0.61086524f); // name guessed
    left += FUN_0045b1a0(position, direction, 25.0f, 10.0f, -0.30543262f) * 0.5;
    float center = FUN_0045b1a0(position, direction, 25.0f, 10.0f, 0.0f); // name guessed
    float right = FUN_0045b1a0(position, direction, 25.0f, 10.0f, 0.30543262f); // name guessed
    right += FUN_0045b1a0(position, direction, 25.0f, 10.0f, 0.61086524f) * 0.5;

    if (center > 0.0f) {
        if (left < g_steeringThreshold) {
            p_result.m_unk0x10.m_value = 1.0f - left;
            p_result.m_unk0x10.m_weight = 1.0f;
        }
        if (right < g_steeringThreshold) {
            p_result.m_unk0x18.m_value = 1.0f - right;
            p_result.m_unk0x18.m_weight = 1.0f;
        }
        p_result.m_unk0x08.m_value = 1.0f - center;
        p_result.m_unk0x08.m_weight = 1.0f;
    } else {
        if (left > g_steeringThreshold) {
            p_result.m_unk0x10.m_value = -left;
            p_result.m_unk0x10.m_weight = 1.0f;
        }
        if (right > g_steeringThreshold) {
            p_result.m_unk0x18.m_value = -right;
            p_result.m_unk0x18.m_weight = 1.0f;
        }
    }

    if (p_result.m_unk0x10.m_value < 0.0f) {
        p_result.m_unk0x10.m_value = 0.0f;
    } else if (p_result.m_unk0x10.m_value > 1.0f) {
        p_result.m_unk0x10.m_value = 1.0f;
    }
    if (p_result.m_unk0x18.m_value < 0.0f) {
        p_result.m_unk0x18.m_value = 0.0f;
    } else if (p_result.m_unk0x18.m_value > 1.0f) {
        p_result.m_unk0x18.m_value = 1.0f;
    }
    if (p_result.m_unk0x08.m_value < 0.0f) {
        p_result.m_unk0x08.m_value = 0.0f;
    } else if (p_result.m_unk0x08.m_value > 1.0f) {
        p_result.m_unk0x08.m_value = 1.0f;
    }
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
    MEVector3 end = p_position + METransform(MEVector3(p_angle, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)).TransformPoint(p_direction) * p_length; // name guessed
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
