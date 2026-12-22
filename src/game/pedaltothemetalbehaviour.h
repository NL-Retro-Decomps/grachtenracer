#ifndef PEDALTOTHEMETALBEHAVIOUR_H
#define PEDALTOTHEMETALBEHAVIOUR_H

#include "behaviour.h"

// VTABLE: GRACHTEN 0x004edc10
class CPedalToTheMetalBehaviour : public CBehaviour {
public:
    CPedalToTheMetalBehaviour(undefined4 p_unk) : CBehaviour(p_unk) {} // name guessed

    // FUNCTION: GRACHTEN 0x0045fe60
    void VTable0x04(CBehaviourResult& p_result) // vtable+0x04
    {
        p_result.m_unk0x00.m_value = 1.0f;
        p_result.m_unk0x00.m_weight = 1.0f;
    }
};

#endif // PEDALTOTHEMETALBEHAVIOUR_H
