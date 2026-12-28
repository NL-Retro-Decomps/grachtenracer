/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "pathvectors.h"
#include "boatcontrol.h"
#include "grachtenapp.h"
#include "engine/menavigator.h"

// How far ahead along the route the bends count.
// GLOBAL: GRACHTEN 0x004edb60
static const float g_lookAhead = 25.0f;

// The lowest speed the limit goes down to.
// GLOBAL: GRACHTEN 0x004edb64
static const float g_minSpeed = 10.0f;

// How far over the limit the boat may go before it brakes.
// GLOBAL: GRACHTEN 0x004edb68
static const float g_brakeMargin = 2.0f;

// The speed in the sharpest bend: 70 km/h.
// GLOBAL: GRACHTEN 0x004edb6c
static const float g_bendSpeed = 19.444445f;

// GLOBAL: GRACHTEN 0x004edb84
static const float g_oneThird = 0.33333334f;

// FUNCTION: GRACHTEN 0x0045b920
CSpeedLimitBehaviour::CSpeedLimitBehaviour(CController* p_controller, CPath* p_path) : CBehaviour(p_controller), m_unk0x0c(false)
{
    m_path = p_path;
}

// The two component stores keep x before y in the initial distance.
static inline float LegLength(const MEVector2& p_to, const MEVector2& p_from)
{
    MEVector2 leg;
    leg.m_x = p_to.m_x - p_from.m_x;
    leg.m_y = p_to.m_y - p_from.m_y;
    return sqrt(leg.LengthSquared());
}

// Opens the throttle while the boat is slower than the speed the route ahead
// allows, and brakes when it is more than a little faster. The limit comes
// down from the boat's top speed (times the difficulty) towards 70 km/h with
// how much the legs within 25 ahead turn, the narrow ones counting more.
// FUNCTION: GRACHTEN 0x0045b950
void CSpeedLimitBehaviour::Decide(CBehaviourResult& p_result)
{
    if (m_path == NULL) {
        return;
    }
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_controller->m_control);
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(boat->m_navigator); // never used
    MEVector2 position = OnWater(boat->m_matrix.GetPosition());
    MEVector2 direction = -Unit(OnWater(boat->m_matrix.GetAxisZ()));
    float speed = MEVector2(boat->m_velocity.m_x, boat->m_velocity.m_z).Dot(direction);

    CPathPosition here;
    m_path->FindNearest(position, here);
    float limit = 0.0f;
    if (direction.Dot(here.GetDirection()) >= 0.0f) {
        float difficulty = 1.0f; // from the app entry's 0x08, 0 to 2
        if (theApp.GetProfile()) {
            switch (theApp.GetProfile()->m_difficulty) {
            case 0:
                difficulty = 0.6f;
                break;
            case 1:
                difficulty = 0.8f;
                break;
            case 2:
                difficulty = 1.0f;
                break;
            }
        }
        float turn = 0.0f;
        float distance = -(LegLength(here.m_to->m_position, here.m_from->m_position) * here.m_t);
        for (int leg = here.m_leg; distance < g_lookAhead; leg++) {
            if (leg >= (int) m_path->m_choices.size() - 1) {
                break;
            }
            CPathNode* node = m_path->GetNode(leg);
            CPathNode* next = m_path->GetEdge(leg)->m_target;
            CPathNode* from = m_path->GetNode(leg);
            distance += LegLength(next->m_position, from->m_position);
            if (distance > g_lookAhead) {
                break;
            }
            float angle = fabs(node->GetTurnAngle(m_path->GetChoice(leg), m_path->GetChoice(leg + 1)));
            float narrow = (node->m_width - 3.0f) * g_oneThird;
            turn += angle / (narrow < 1.0f ? 1.0f : narrow > 2.0f ? 2.0f : narrow);
        }
        // With the 20 degree threshold inline, VC6 skips the comparison
        // when no legs were visited.
        if (turn < 20.0f * 0.017453292f) {
            limit = boat->m_turboTime > 0.0f ? boat->m_turboTopSpeed : boat->GetTopSpeed() * difficulty;
        }
        else {
            float bend = turn * 0.63661975f; // 2 / pi
            float top = boat->m_topSpeed;
            bend = bend < 0.0f ? 0.0f : bend > 1.0f ? 1.0f : bend;
            limit = ((top - g_bendSpeed) * (1.0f - bend) + g_bendSpeed * difficulty) * difficulty;
        }
        limit = max(g_minSpeed, limit);
    }
    else {
        limit = g_minSpeed;
    }

    if (limit > speed) {
        p_result.m_ahead.m_value = 1.0f;
        p_result.m_ahead.m_weight = 1.0f;
    }
    else if (speed > limit + g_brakeMargin) {
        p_result.m_back.m_value = 1.0f;
        p_result.m_back.m_weight = 1.0f;
    }
    if (p_result.m_back.m_value < 0.0f) {
        p_result.m_back.m_value = 0.0f;
    }
    else if (p_result.m_back.m_value > 1.0f) {
        p_result.m_back.m_value = 1.0f;
    }
    if (p_result.m_right.m_value < 0.0f) {
        p_result.m_right.m_value = 0.0f;
    }
    else if (p_result.m_right.m_value > 1.0f) {
        p_result.m_right.m_value = 1.0f;
    }
}
