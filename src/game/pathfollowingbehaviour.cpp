#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "pathvectors.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"

// GLOBAL: GRACHTEN 0x004edb58
static const float g_unk0x4edb58 = 60.0f;

// GLOBAL: GRACHTEN 0x004edb5c
static const float g_unk0x4edb5c = 0.01f;

// FUNCTION: GRACHTEN 0x0045b420
CPathFollowingBehaviour::CPathFollowingBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk)
{
    m_unk0x08 = p_unk2;
}

// The first column is inlined here. The other callers of GetAxisX call
// it out of line. Helper and parameter names guessed.
static inline MEVector3 SideAxis(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_unk0x00[0], p_matrix.m_unk0x00[4], p_matrix.m_unk0x00[8]);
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
    MENavigator* navigator = control->m_navigator; // name guessed
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(navigator); // name guessed
    const METransform& matrix = control->m_matrix; // name guessed
    MEVector2 position = OnWater(matrix.GetPosition()); // name guessed
    MEVector2 forward = -AxisDirection(OnWater(matrix.GetAxisZ())); // name guessed
    MEVector2 axis = -AxisDirection(OnWater(SideAxis(matrix))); // name guessed
    float speed = Along(OnWater(control->m_unk0x94), forward); // name guessed

    CPathPosition here(-1); // name guessed
    ((CPath*) m_unk0x08)->FindNearest(position, here);
    CPathPosition ahead = here; // name guessed
    float look = speed; // name guessed
    look *= g_unk0x4edb5c;
    look *= g_unk0x4edb58;
    ((CPath*) m_unk0x08)->Advance(look + 10.0f, ahead);

    // The game computes both offsets and discards them. Keep their stores
    // in the same temporary slot. Names guessed.
    {
        volatile MEVector2 toEnd;
        toEnd.m_x = here.m_to->m_position.m_x - here.m_point.m_x;
        toEnd.m_y = here.m_to->m_position.m_y - here.m_point.m_y;
    }
    {
        volatile MEVector2 offset;
        offset.m_x = position.m_x - here.m_point.m_x;
        offset.m_y = position.m_y - here.m_point.m_y;
    }

    MEVector2 legDirection = Unit(Leg(ahead)); // name guessed
    MEVector2 normal = Unit(MEVector2(-legDirection.m_y, legDirection.m_x)); // name guessed
    if (Cross(legDirection, normal) > 0.0f) {
        normal = -normal;
    }
    MEVector2 target = Unit(Leg(ahead)); // name guessed

    float angle = SpinAngle(physics->m_spin); // name guessed
    float c = cos(angle); // name guessed
    float s = sin(angle); // name guessed
    MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s); // name guessed
    MEVector2 turnedSide(axis.m_y * s + axis.m_x * c, axis.m_y * c - axis.m_x * s); // name guessed
    float side = Along(target, turnedSide); // name guessed
    if (Along(target, turned) >= -0.3) {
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
        std::swap(p_result.m_unk0x10, p_result.m_unk0x18);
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
