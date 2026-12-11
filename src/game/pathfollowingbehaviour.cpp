#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/methreedwords.h"

// GLOBAL: GRACHTEN 0x004edb58
static const float g_unk0x4edb58 = 60.0f;

// GLOBAL: GRACHTEN 0x004edb5c
static const float g_unk0x4edb5c = 0.01f;

// FUNCTION: GRACHTEN 0x0045b420
CPathFollowingBehaviour::CPathFollowingBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk)
{
    m_unk0x08 = p_unk2;
}

// Steers towards the route: it looks a little ahead along the path (further
// the faster the boat goes), turns the boat's forward and side axes by where
// its spin takes them, and steers by how much the leg ahead lies to the side.
// Going backwards swaps the two steering pairs. names guessed
// FUNCTION: GRACHTEN 0x0045b440
void CPathFollowingBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    if (m_unk0x08 == NULL) {
        return;
    }
    MEControl* control = ((CController*) m_unk0x04)->m_control; // name guessed
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(control->m_navigator); // name guessed
    MEVector2 position = MEVector2(control->m_matrix.m_unk0x00[3], control->m_matrix.m_unk0x00[11]); // name guessed
    MEVector2 axis = MEVector2(control->m_matrix.m_unk0x00[2], control->m_matrix.m_unk0x00[10]); // name guessed
    float length = sqrt(axis.LengthSquared()); // name guessed
    MEVector2 forward = -(axis / length); // name guessed
    axis = MEVector2(control->m_matrix.m_unk0x00[0], control->m_matrix.m_unk0x00[8]);
    length = sqrt(axis.LengthSquared());
    axis = -(axis / length);
    float speed = MEVector2(control->m_unk0x94.m_x, control->m_unk0x94.m_z).Dot(forward); // name guessed

    CPathPosition here; // name guessed
    ((CPath*) m_unk0x08)->FindNearest(position, here);
    CPathPosition ahead = here; // name guessed
    ((CPath*) m_unk0x08)->Advance(speed * g_unk0x4edb5c * g_unk0x4edb58 + 10.0f, ahead);

    // Worked out and never used. names guessed
    MEVector2 toEnd = here.m_to->m_position - here.m_point;
    MEVector2 offset = position - here.m_point;

    MEVector2 leg(ahead.m_to->m_position.m_x - ahead.m_from->m_position.m_x, ahead.m_to->m_position.m_y - ahead.m_from->m_position.m_y); // name guessed
    float scale = 1.0f / sqrt(leg.LengthSquared()); // name guessed
    MEVector2 legDirection = leg * scale; // name guessed
    MEVector2 across(-legDirection.m_y, legDirection.m_x); // name guessed
    scale = 1.0f / sqrt(across.LengthSquared());
    MEVector2 normal = across * scale; // name guessed
    if (legDirection.m_x * normal.m_y - legDirection.m_y * normal.m_x > 0.0f) {
        normal = -normal;
    }
    MEVector2 leg2(ahead.m_to->m_position.m_x - ahead.m_from->m_position.m_x, ahead.m_to->m_position.m_y - ahead.m_from->m_position.m_y); // name guessed
    scale = 1.0f / sqrt(leg2.LengthSquared());
    MEVector2 target = leg2 * scale; // name guessed

    CThreeDwords spin((const CThreeDwords&) physics->m_spin); // name guessed
    float angle = spin.m_unk0x04 * 0.3f; // name guessed
    float c = cos(angle); // name guessed
    float s = sin(angle); // name guessed
    MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s); // name guessed
    MEVector2 turnedSide(axis.m_y * s + axis.m_x * c, axis.m_y * c - axis.m_x * s); // name guessed
    float side = turnedSide.m_y * target.m_y + target.m_x * turnedSide.m_x; // name guessed
    if (target.m_y * turned.m_y + target.m_x * turned.m_x >= -0.3) {
        if (side > 0.0f) {
            p_result.m_unk0x18.m_value += side * 4.0f;
            p_result.m_unk0x18.m_weight = 1.0f;
            p_result.m_unk0x08.m_weight = 1.0f;
            p_result.m_unk0x08.m_value = fabs(side);
        }
        else {
            p_result.m_unk0x10.m_value -= side * 4.0f;
            p_result.m_unk0x10.m_weight = 1.0f;
            p_result.m_unk0x08.m_weight = 1.0f;
            p_result.m_unk0x08.m_value = fabs(side);
        }
    }
    if (speed < 0.0f) {
        CBehaviourPair swap = p_result.m_unk0x10; // name guessed
        p_result.m_unk0x10 = p_result.m_unk0x18;
        p_result.m_unk0x18 = swap;
    }
    if (p_result.m_unk0x10.m_value < 0.0f) {
        p_result.m_unk0x10.m_value = 0.0f;
    }
    else if (p_result.m_unk0x10.m_value > 1.0f) {
        p_result.m_unk0x10.m_value = 1.0f;
    }
    if (p_result.m_unk0x18.m_value < 0.0f) {
        p_result.m_unk0x18.m_value = 0.0f;
    }
    else if (p_result.m_unk0x18.m_value > 1.0f) {
        p_result.m_unk0x18.m_value = 1.0f;
    }
    if (p_result.m_unk0x08.m_value < 0.0f) {
        p_result.m_unk0x08.m_value = 0.0f;
    }
    else if (p_result.m_unk0x08.m_value > 1.0f) {
        p_result.m_unk0x08.m_value = 1.0f;
    }
}
