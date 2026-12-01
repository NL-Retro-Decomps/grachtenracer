#include "behaviour.h"

DECOMP_SIZE_ASSERT(CBehaviour, 0x08)
DECOMP_SIZE_ASSERT(CBehaviourSet, 0x18)

// FUNCTION: GRACHTEN 0x0045ac00
CBehaviour::CBehaviour(undefined4 p_unk) : m_unk0x04(p_unk)
{
}

// FUNCTION: GRACHTEN 0x0045ac40
CBehaviourSet::CBehaviourSet(undefined4 p_unk) : CBehaviour(p_unk)
{
}

// FUNCTION: GRACHTEN 0x0045ac90
CBehaviourSet::~CBehaviourSet()
{
    while (m_behaviours.size() != 0) {
        delete m_behaviours.back();
        m_behaviours.back() = NULL;
        m_behaviours.pop_back();
    }
}
