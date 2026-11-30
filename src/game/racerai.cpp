#include "aicontroller.h"
#include "boatcontrol.h"

// STUB: GRACHTEN 0x0045f8f0
CRacerAIController::CRacerAIController()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0045fe50
void CRacerAIController::VTable0x0c(undefined4 p_unk)
{
    m_unk0x0c = p_unk;
}

// STUB: GRACHTEN 0x0045ff60
CRacerAIController::~CRacerAIController()
{
    // TODO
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
