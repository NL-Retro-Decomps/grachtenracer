/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

#include "aicontroller.h"
#include "objectlist.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"

// FUNCTION: GRACHTEN 0x0045ae60
CCollisionAvoidanceBehaviour::CCollisionAvoidanceBehaviour(CController* p_controller, CPath* p_path) : CBehaviour(p_controller)
{
    m_path = p_path;
}

// GLOBAL: GRACHTEN 0x004edb38
static const double g_steeringThreshold = 0.1;

// The boat's wall-avoidance step. It turns the boat's forward axis to a
// horizontal direction, casts five rays against the canal's walls and writes
// a steering value for the left, the middle and the right. When the boat is
// on its route (within the route's width) it writes nothing.
// FUNCTION: GRACHTEN 0x0045ae80
void CCollisionAvoidanceBehaviour::Decide(CBehaviourResult& p_result)
{
    CController* controller = m_controller;
    MEControl* boat = controller->m_control;

    dynamic_cast<MEPhysicsNavigator*>(boat->m_navigator); // the result is not used

    MEVector3 position = boat->m_matrix.GetPosition();

    if (m_path != 0) {
        CPathPosition pathPosition;
        MEVector2 point(position.m_x, position.m_z);
        m_path->FindNearest(point, pathPosition);
        if (pathPosition.m_distance < pathPosition.GetWidth()) {
            return;
        }
    }

    MEVector3 direction = -boat->m_matrix.GetAxisZ();
    direction.m_y = 0.0f;
    float length;
#pragma inline_depth(0)
    length = (float) sqrt(direction.LengthSquared());
#pragma inline_depth()
    direction.Scale(1.0f / length);

    // The second ray on each side has half the weight.
    float left = ProbeWall(position, direction, 25.0f, 10.0f, -0.61086524f);
    left += ProbeWall(position, direction, 25.0f, 10.0f, -0.30543262f) * 0.5;
    float center = ProbeWall(position, direction, 25.0f, 10.0f, 0.0f);
    float right = ProbeWall(position, direction, 25.0f, 10.0f, 0.30543262f);
    right += ProbeWall(position, direction, 25.0f, 10.0f, 0.61086524f) * 0.5;

    if (center > 0.0f) {
        if (left < g_steeringThreshold) {
            p_result.m_left.m_value = 1.0f - left;
            p_result.m_left.m_weight = 1.0f;
        }
        if (right < g_steeringThreshold) {
            p_result.m_right.m_value = 1.0f - right;
            p_result.m_right.m_weight = 1.0f;
        }
        p_result.m_back.m_value = 1.0f - center;
        p_result.m_back.m_weight = 1.0f;
    } else {
        if (left > g_steeringThreshold) {
            p_result.m_left.m_value = -left;
            p_result.m_left.m_weight = 1.0f;
        }
        if (right > g_steeringThreshold) {
            p_result.m_right.m_value = -right;
            p_result.m_right.m_weight = 1.0f;
        }
    }

    if (p_result.m_left.m_value < 0.0f) {
        p_result.m_left.m_value = 0.0f;
    } else if (p_result.m_left.m_value > 1.0f) {
        p_result.m_left.m_value = 1.0f;
    }
    if (p_result.m_right.m_value < 0.0f) {
        p_result.m_right.m_value = 0.0f;
    } else if (p_result.m_right.m_value > 1.0f) {
        p_result.m_right.m_value = 1.0f;
    }
    if (p_result.m_back.m_value < 0.0f) {
        p_result.m_back.m_value = 0.0f;
    } else if (p_result.m_back.m_value > 1.0f) {
        p_result.m_back.m_value = 1.0f;
    }
}

// The distance between two points; the exe builds the difference through
// CThreeDwords' out-of-line constructor.
static inline float Distance(const MEVector3& p_a, const MEVector3& p_b)
{
    CThreeDwords difference(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
    return sqrt(difference.m_x * difference.m_x + difference.m_y * difference.m_y + difference.m_z * difference.m_z);
}

// Casts a ray p_length long from p_position along p_direction turned by
// p_angle about the vertical, against the canal's walls. Without a hit 0;
// within p_margin of the wall 1; otherwise the distance to the wall over the
// ray's length, both less the margin.
// FUNCTION: GRACHTEN 0x0045b1a0
float CCollisionAvoidanceBehaviour::ProbeWall(const MEVector3& p_position, MEVector3 p_direction, float p_length, float p_margin, float p_angle)
{
    float result = 0.0f;
    MEVector3 end = p_position + METransform(MEVector3(p_angle, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)).TransformPoint(p_direction) * p_length;
    MEHit hit;
    if (g_objectList.m_scenery->m_canalBounds->IntersectsLine(p_position, end, &hit, NULL)) {
        float distance = Distance(hit.m_point, p_position);
        float range = Distance(end, p_position);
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
