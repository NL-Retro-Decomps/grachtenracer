#include "behaviour.h"

#include "aicontroller.h"
#include "boatcontrol.h"

// STUB: GRACHTEN 0x0045a560
float CAvoidBoatsBehaviour::FUN_0045a560(CBoatControl* p_boat)
{
    // TODO
    return 0.0f;
}

// Finds the boat through dynamic_cast; 0x45a560 says how far it is.
// name guessed
// FUNCTION: GRACHTEN 0x0045a910
CBehaviourResult CAvoidBoatsBehaviour::VTable0x04()
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    CBoatControl* boat = dynamic_cast<CBoatControl*>(controller->m_control);
    CBehaviourResult result;

    if (boat != NULL) {
        float distance = FUN_0045a560(boat);
        if (distance < 0.0f) {
            result.m_unk0x10 = 1.0f;
            result.m_unk0x14 = 1.0f;
            result.m_unk0x18 = 1.0f;
            result.m_unk0x1c = 1.0f;
            if (distance < 0.5f) {
                result.m_unk0x0c = 1.0f;
                result.m_unk0x08 = 1.0f - distance / 2.0f;
            }
        }
    }
    return result;
}
