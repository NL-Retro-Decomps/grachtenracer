#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "boatcontrol.h"
#include "grachtenapp.h"
#include "engine/menavigator.h"

// How far ahead along the route the bends count. name guessed
// GLOBAL: GRACHTEN 0x004edb60
static const float g_lookAhead = 25.0f;

// The lowest speed the limit goes down to. name guessed
// GLOBAL: GRACHTEN 0x004edb64
static const float g_minSpeed = 10.0f;

// How far over the limit the boat may go before it brakes. name guessed
// GLOBAL: GRACHTEN 0x004edb68
static const float g_brakeMargin = 2.0f;

// The speed in the sharpest bend: 70 km/h. name guessed
// GLOBAL: GRACHTEN 0x004edb6c
static const float g_bendSpeed = 19.444445f;

// Less turning than this (20 degrees) is a straight. name guessed
// GLOBAL: GRACHTEN 0x004edb80
static const float g_minTurn = 0.34906584f;

// GLOBAL: GRACHTEN 0x004edb84
static const float g_oneThird = 0.33333334f; // name guessed

// FUNCTION: GRACHTEN 0x0045b920
CSpeedLimitBehaviour::CSpeedLimitBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk), m_unk0x0c(false)
{
    m_unk0x08 = p_unk2;
}

// Opens the throttle while the boat is slower than the speed the route ahead
// allows, and brakes when it is more than a little faster. The limit comes
// down from the boat's top speed (times the difficulty) towards 70 km/h with
// how much the legs within 25 ahead turn, the narrow ones counting more.
// names guessed
// FUNCTION: GRACHTEN 0x0045b950
void CSpeedLimitBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    if (m_unk0x08 == NULL) {
        return;
    }
    CBoatControl* boat = dynamic_cast<CBoatControl*>(((CController*) m_unk0x04)->m_control); // name guessed
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(boat->m_navigator); // never used, name guessed
    MEVector2 position = MEVector2(boat->m_matrix.m_unk0x00[3], boat->m_matrix.m_unk0x00[11]); // name guessed
    MEVector2 forward = MEVector2(boat->m_matrix.m_unk0x00[2], boat->m_matrix.m_unk0x00[10]); // name guessed
    float scale = 1.0f / (float) sqrt(forward.LengthSquared()); // name guessed
    MEVector2 direction = -(forward * scale); // name guessed
    float speed = MEVector2(boat->m_unk0x94.m_x, boat->m_unk0x94.m_z).Dot(direction); // name guessed

    CPathPosition here; // name guessed
    ((CPath*) m_unk0x08)->FindNearest(position, here);
    float limit; // name guessed
    if (direction.Dot(here.GetDirection()) >= 0.0f) {
        float difficulty = 1.0f; // name guessed: from the app entry's 0x08, 0 to 2
        if (theApp.FUN_00405cc0()) {
            switch (theApp.FUN_00405cc0()->m_unk0x08) {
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
        float turn = 0.0f; // name guessed
        float distance = -(sqrt(MEVector2(here.m_to->m_position.m_x - here.m_from->m_position.m_x, here.m_to->m_position.m_y - here.m_from->m_position.m_y).LengthSquared()) * here.m_t); // name guessed
        for (int leg = here.m_leg; distance < g_lookAhead; leg++) { // name guessed
            if (leg >= (int) ((CPath*) m_unk0x08)->m_choices.size() - 1) {
                break;
            }
            CPathNode* node = ((CPath*) m_unk0x08)->GetNode(leg); // name guessed
            CPathNode* next = ((CPath*) m_unk0x08)->GetEdge(leg)->m_target; // name guessed
            CPathNode* from = ((CPath*) m_unk0x08)->GetNode(leg); // name guessed
            distance += sqrt(MEVector2(next->m_position.m_x - from->m_position.m_x, next->m_position.m_y - from->m_position.m_y).LengthSquared());
            if (distance > g_lookAhead) {
                break;
            }
            float angle = fabs(node->GetTurnAngle(((CPath*) m_unk0x08)->GetChoice(leg), ((CPath*) m_unk0x08)->GetChoice(leg + 1))); // name guessed
            float narrow = (node->m_width - 3.0f) * g_oneThird; // name guessed
            turn += angle / (narrow < 1.0f ? 1.0f : narrow > 2.0f ? 2.0f : narrow);
        }
        if (turn < g_minTurn) {
            limit = boat->m_turboTime > 0.0f ? boat->m_unk0x128 : boat->GetUnk0x124() * difficulty;
        }
        else {
            float bend = turn * 0.63661975f; // 2 / pi, name guessed
            float top = boat->m_unk0x124; // name guessed
            bend = bend < 0.0f ? 0.0f : bend > 1.0f ? 1.0f : bend;
            limit = ((top - g_bendSpeed) * (1.0f - bend) + g_bendSpeed * difficulty) * difficulty;
        }
        limit = max(g_minSpeed, limit);
    }
    else {
        limit = g_minSpeed;
    }

    if (limit > speed) {
        p_result.m_unk0x00.m_value = 1.0f;
        p_result.m_unk0x00.m_weight = 1.0f;
    }
    else if (speed > limit + g_brakeMargin) {
        p_result.m_unk0x08.m_value = 1.0f;
        p_result.m_unk0x08.m_weight = 1.0f;
    }
    if (p_result.m_unk0x08.m_value < 0.0f) {
        p_result.m_unk0x08.m_value = 0.0f;
    }
    else if (p_result.m_unk0x08.m_value > 1.0f) {
        p_result.m_unk0x08.m_value = 1.0f;
    }
    if (p_result.m_unk0x18.m_value < 0.0f) {
        p_result.m_unk0x18.m_value = 0.0f;
    }
    else if (p_result.m_unk0x18.m_value > 1.0f) {
        p_result.m_unk0x18.m_value = 1.0f;
    }
}
