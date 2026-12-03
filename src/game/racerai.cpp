#include "aicontroller.h"
#include "behaviour.h"
#include "boatcontrol.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/me3dapi.h"
#include <math.h>

// Nothing to update for the player, who steers the boat himself. The exe
// folds this with the same always-false slot of the ME3DAPI classes.
// name guessed
// FUNCTION: GRACHTEN 0x004036c0
bool CUserController::VTable0x08(int p_unk) // name guessed
{
    return false;
}

// The mine's explosion calls this with its position and three numbers. In
// which source file it is is not known. name guessed
// STUB: GRACHTEN 0x00459d60
void FUN_00459d60(const MEVector3& p_position, float p_unk1, float p_unk2, float p_unk3)
{
    // TODO
}

// The controller starts without the boat it steers.
// FUNCTION: GRACHTEN 0x0045a020
CController::CController() : m_control(NULL) {}

// The player's input. names guessed
// STUB: GRACHTEN 0x0045a050
void CUserController::VTable0x04(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    // TODO
}

// STUB: GRACHTEN 0x0045f8f0
CRacerAIController::CRacerAIController()
{
    // TODO
    // The original builds its behaviours here. Until that is written out, this
    // keeps CMachoBehaviour's vtable and its implicit destructor (0x0045ff10)
    // in the build.
    new CMachoBehaviour(NULL);
}

// FUNCTION: GRACHTEN 0x0045fe50
void CRacerAIController::VTable0x0c(CPathGraph* p_graph)
{
    m_unk0x0c = p_graph;
}

// FUNCTION: GRACHTEN 0x0045ff60
CRacerAIController::~CRacerAIController()
{
    delete m_unk0x38;
    m_unk0x38 = NULL;
    delete m_unk0x3c;
    m_unk0x3c = NULL;
    delete m_unk0x40;
    m_unk0x40 = NULL;
}

// Picks the behaviour for the current state, lets it fill in a result and
// turns that into the outputs. A boat that should reverse while it still
// moves forward slower than 3 gets a little throttle instead. names guessed
// FUNCTION: GRACHTEN 0x0045fff0
void CRacerAIController::VTable0x04(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if (boat) {
        m_unk0x54 = boat->GetUnk0x124() * 0.25;
        m_unk0x2c = boat->GetUnk0x124() * 10.0f;
    }

    if (!m_unk0x0c) {
        return;
    }

    FUN_004604b0();
    FUN_004601d0();

    switch (m_unk0x34) {
    case 0:
        m_unk0x08 = m_unk0x38;
        break;
    case 1:
        m_unk0x08 = m_unk0x3c;
        break;
    case 2:
        m_unk0x08 = m_unk0x40;
        break;
    }

    {
        CBehaviourResult result; // name guessed
        m_unk0x08->VTable0x04(result);
        result.FUN_0045aa50(p_throttle, p_steering, p_unk3, p_unk4);
    }

    MEVector3 axis = m_control->m_matrix.GetAxisZ(); // name guessed
    MEVector2 heading(axis.m_x, axis.m_z);            // name guessed
    {
        MEVector2 direction = heading * (1.0f / (float) sqrt(heading.Dot(heading))); // name guessed
        MEVector2 forward(-direction.m_x, -direction.m_y); // name guessed
        const MEVector3& velocity = m_control->m_unk0x94; // name guessed
        MEVector2 speed(velocity.m_x, velocity.m_z);      // name guessed
        if (*p_throttle < 0.0f && speed.Dot(forward) < 3.0f) {
            *p_throttle = 0.2f;
        }
    }
}

// FUNCTION: GRACHTEN 0x00460180
bool CRacerAIController::VTable0x08(int p_unk)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if ((!boat || !boat->m_unk0xd0 || boat->m_unk0xd0->m_unk0x08) && !p_unk) {
        return true;
    }
    return false;
}

// STUB: GRACHTEN 0x004601d0
void CRacerAIController::FUN_004601d0()
{
    // TODO
}

// Keeps the route in step with the boat. Without a route it starts one on
// the nearest leg of the graph; otherwise it drops the legs the boat has
// left behind. names guessed
// 75.51%: the original keeps this in ebp and builds IsOnLeg's point argument
// with sub esp/mov instead of two pushes.
// FUNCTION: GRACHTEN 0x004604b0
void CRacerAIController::FUN_004604b0()
{
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(m_control->m_navigator); // name guessed
    MEVector3 origin = m_control->m_matrix.GetPosition(); // name guessed
    MEVector2 position(origin.m_x, origin.m_z);           // name guessed

    if (m_unk0x10.m_start == NULL) {
        CPathHit hit; // name guessed
        m_unk0x0c->FindNearest(position, hit);
        m_unk0x10.Reset(hit.m_from);
        for (unsigned int i = 0; i < hit.m_from->m_edges.size(); i++) {
            if (hit.m_from->m_edges[i].m_target == hit.m_to) {
                m_unk0x10.Append(i);
            }
        }
    }
    else {
        int leg; // name guessed
        for (leg = 0; leg < (int) m_unk0x10.m_choices.size(); leg++) {
            if (m_unk0x10.IsOnLeg(leg, position)) {
                break;
            }
        }
        for (; leg > 0; leg--) {
            m_unk0x10.DropFirst();
        }
    }

    FUN_004605e0();
}

// STUB: GRACHTEN 0x004605e0
void CRacerAIController::FUN_004605e0()
{
    // TODO
}
