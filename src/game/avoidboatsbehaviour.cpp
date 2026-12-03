#include "behaviour.h"

#include "aicontroller.h"
#include "boatcontrol.h"

// STUB: GRACHTEN 0x0045a560
float CAvoidBoatsBehaviour::FUN_0045a560(CBoatControl* p_boat)
{
    // TODO
    return 0.0f;
}

// GLOBAL: GRACHTEN 0x004edb08
static const float g_unk0x4edb08 = 2.0f;

// Finds the boat through dynamic_cast; 0x45a560 says how far it is.
// name guessed
// FUNCTION: GRACHTEN 0x0045a910
void CAvoidBoatsBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    CBoatControl* boat = dynamic_cast<CBoatControl*>(controller->m_control);

    if (boat != NULL) {
        float distance = FUN_0045a560(boat);
        if (distance >= 0.0f) {
            p_result.m_unk0x10.m_value = 1.0f;
            p_result.m_unk0x10.m_weight = 1.0f;
            p_result.m_unk0x18.m_value = 1.0f;
            p_result.m_unk0x18.m_weight = 1.0f;
            if (distance < 0.5f) {
                p_result.m_unk0x08.m_value = 1.0f - distance / g_unk0x4edb08;
                p_result.m_unk0x08.m_weight = 1.0f;
            }
        }
    }
}
