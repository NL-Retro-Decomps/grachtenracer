#include "aicontroller.h"
#include "behaviour.h"
#include "boatcontrol.h"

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
void CRacerAIController::VTable0x0c(undefined4 p_unk)
{
    m_unk0x0c = p_unk;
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

// FUNCTION: GRACHTEN 0x00460180
bool CRacerAIController::VTable0x08(int p_unk)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if ((!boat || !boat->m_unk0xd0 || boat->m_unk0xd0->m_unk0x08) && !p_unk) {
        return true;
    }
    return false;
}
