#ifndef PEDALTOTHEMETALBEHAVIOUR_H
#define PEDALTOTHEMETALBEHAVIOUR_H

#include "behaviour.h"

// VTABLE: GRACHTEN 0x004edc10
class CPedalToTheMetalBehaviour : public CBehaviour {
public:
    CPedalToTheMetalBehaviour(CController* p_controller) : CBehaviour(p_controller) {}

    // FUNCTION: GRACHTEN 0x0045fe60
    void Decide(CBehaviourResult& p_result) // vtable+0x04
    {
        p_result.m_ahead.m_value = 1.0f;
        p_result.m_ahead.m_weight = 1.0f;
    }
};

#endif // PEDALTOTHEMETALBEHAVIOUR_H
