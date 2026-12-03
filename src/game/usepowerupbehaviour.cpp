#include "behaviour.h"

#include "aicontroller.h"
#include "boatcontrol.h"
#include "game.h"
#include "engine/memath.h"

DECOMP_SIZE_ASSERT(CUsePowerupBehaviour, 0x14)

// FUNCTION: GRACHTEN 0x0045c470
CUsePowerupBehaviour::CUsePowerupBehaviour(undefined4 p_unk, undefined4 p_unk2) :
    CBehaviour(p_unk), m_unk0x08(0), m_unk0x0c(0)
{
    m_unk0x10 = p_unk2;
}

// Waits a while after each power-up, then asks the helper for the kind of
// power-up the boat holds whether to use it now. name guessed
// FUNCTION: GRACHTEN 0x0045c4b0
void CUsePowerupBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    CBoatControl* boat = dynamic_cast<CBoatControl*>(controller->m_control);

    if (boat->m_unk0xd0 == NULL) {
        return;
    }

    int frameTime = g_game->m_frameTime;
    if (m_unk0x08 > 0) {
        m_unk0x08 -= frameTime;
        if (m_unk0x08 <= 0) {
            m_unk0x08 = 0;
            m_unk0x0c = 0;
        }
        return;
    }

    m_unk0x0c += frameTime;
    if (FUN_0045d3b0() && boat->m_unk0xd0->m_unk0x08 > 0 && boat->m_unk0xd0->m_unk0x08 <= 3) {
        p_result.m_unk0x28.m_value = 1.0f;
        p_result.m_unk0x28.m_weight = 1.0f;
        return;
    }

    bool used;
    switch (boat->m_unk0xd0->m_unk0x08) {
    case 0:
        used = FUN_0045c5f0(boat, p_result);
        break;
    case 1:
        used = FUN_0045c830(boat, p_result);
        break;
    case 2:
        used = FUN_0045ca60(boat, p_result);
        break;
    case 3:
        used = FUN_0045cc00(boat, p_result);
        break;
    case 4:
        used = FUN_0045ce30(boat, p_result);
        break;
    default:
        return;
    }

    if (used) {
        int wait = MERandom(700);
        m_unk0x08 = wait;
        if (boat->m_unk0xd0->m_unk0x08 == 3 && boat->m_unk0xd0->m_unk0x04 > 1) {
            m_unk0x08 = wait * 2;
        }
    }
}

// STUB: GRACHTEN 0x0045c5f0
bool CUsePowerupBehaviour::FUN_0045c5f0(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}

// STUB: GRACHTEN 0x0045c830
bool CUsePowerupBehaviour::FUN_0045c830(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}

// STUB: GRACHTEN 0x0045ca60
bool CUsePowerupBehaviour::FUN_0045ca60(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}

// STUB: GRACHTEN 0x0045cc00
bool CUsePowerupBehaviour::FUN_0045cc00(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}
