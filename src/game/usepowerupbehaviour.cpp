#include "behaviour.h"

DECOMP_SIZE_ASSERT(CUsePowerupBehaviour, 0x14)

// FUNCTION: GRACHTEN 0x0045c470
CUsePowerupBehaviour::CUsePowerupBehaviour(undefined4 p_unk, undefined4 p_unk2) :
    CBehaviour(p_unk), m_unk0x08(0), m_unk0x0c(0)
{
    m_unk0x10 = p_unk2;
}

// STUB: GRACHTEN 0x0045c4b0
CBehaviourResult CUsePowerupBehaviour::VTable0x04()
{
    // TODO
    return CBehaviourResult();
}
