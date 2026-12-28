/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "pathvectors.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"

// GLOBAL: GRACHTEN 0x004edb58
static const float g_lookAheadPercent = 60.0f;

// GLOBAL: GRACHTEN 0x004edb5c
static const float g_percent = 0.01f;

// FUNCTION: GRACHTEN 0x0045b420
CPathFollowingBehaviour::CPathFollowingBehaviour(CController* p_controller, CPath* p_path) : CBehaviour(p_controller)
{
    m_path = p_path;
}

// The first column is inlined here. The other callers of GetAxisX call
// it out of line. Helper and parameter
static inline MEVector3 SideAxis(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_values[0], p_matrix.m_values[4], p_matrix.m_values[8]);
}

static inline MEVector2 Difference(const MEVector2& p_a, const MEVector2& p_b)
{
    return MEVector2(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y);
}

// How many of the offsets have both parts above zero. The exe has only the
// stores of the offsets, so what the original did with them is a guess: any
// unused total that a loop keeps up to date gives the same code.
static inline int CountPositive(const MEVector2* p_offsets, int p_count)
{
    int count = 0;
    for (int i = 0; i < p_count; i++) {
        if (p_offsets[i].m_x > 0.0f && p_offsets[i].m_y > 0.0f) {
            count++;
        }
    }
    return count;
}

// Steers towards the route: it looks a little ahead along the path (further
// the faster the boat goes), turns the boat's forward and side axes by where
// its spin takes them, and steers by how much the leg ahead lies to the side.
// Going backwards swaps the two steering pairs.
// FUNCTION: GRACHTEN 0x0045b440
void CPathFollowingBehaviour::Decide(CBehaviourResult& p_result)
{
    if (m_path == NULL) {
        return;
    }
    MEControl* control = m_controller->m_control;
    MENavigator* navigator = control->m_navigator;
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(navigator);
    const METransform& matrix = control->m_matrix;
    MEVector2 position = OnWater(matrix.GetPosition());
    MEVector2 forward = -AxisDirection(OnWater(matrix.GetAxisZ()));
    MEVector2 axis = -AxisDirection(OnWater(SideAxis(matrix)));
    float speed = Along(OnWater(control->m_velocity), forward);

    CPathPosition here(-1);
    m_path->FindNearest(position, here);
    CPathPosition ahead = here;
    float look = speed;
    look *= g_percent;
    look *= g_lookAheadPercent;
    m_path->Advance((look + 10.0f), ahead);

    // Both counts are computed and never used.
    {
        MEVector2 toEnd = Difference(here.m_to->m_position, here.m_point);
        int count = CountPositive(&toEnd, 1);
    }
    {
        MEVector2 offset = Difference(position, here.m_point);
        int count = CountPositive(&offset, 1);
    }

    MEVector2 legDirection = Unit(Leg(ahead));
    MEVector2 normal = Unit(MEVector2(-legDirection.m_y, legDirection.m_x));
    if (Cross(legDirection, normal) > 0.0f) {
        normal = -normal;
    }
    MEVector2 target = Unit(Leg(ahead));

    float angle = SpinAngle(physics->m_spin);
    float c = cos(angle);
    float s = sin(angle);
    MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s);
    MEVector2 turnedSide(axis.m_y * s + axis.m_x * c, axis.m_y * c - axis.m_x * s);
    float side = Along(target, turnedSide);
    if (Along(target, turned) >= -0.3) {
        if (side > 0.0f) {
            p_result.m_right.m_value += side * 4.0f;
            p_result.m_right.m_weight = 1.0f;
            p_result.m_back.m_weight = 1.0f;
            p_result.m_back.m_value = fabs(side);
        }
        else {
            p_result.m_left.m_value -= side * 4.0f;
            p_result.m_left.m_weight = 1.0f;
            p_result.m_back.m_weight = 1.0f;
            p_result.m_back.m_value = fabs(side);
        }
    }
    if (speed < 0.0f) {
        std::swap(p_result.m_left, p_result.m_right);
    }
    if (p_result.m_left.m_value < 0.0f) {
        p_result.m_left.m_value = 0.0f;
    }
    else if (p_result.m_left.m_value > 1.0f) {
        p_result.m_left.m_value = 1.0f;
    }
    if (p_result.m_right.m_value < 0.0f) {
        p_result.m_right.m_value = 0.0f;
    }
    else if (p_result.m_right.m_value > 1.0f) {
        p_result.m_right.m_value = 1.0f;
    }
    if (p_result.m_back.m_value < 0.0f) {
        p_result.m_back.m_value = 0.0f;
    }
    else if (p_result.m_back.m_value > 1.0f) {
        p_result.m_back.m_value = 1.0f;
    }
}
