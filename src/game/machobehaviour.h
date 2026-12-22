#ifndef MACHOBEHAVIOUR_H
#define MACHOBEHAVIOUR_H

#include "behaviour.h"
#include "game.h"
#include <math.h>

// The implicit destructor; the exe folds it with the ones of the other
// behaviours, which all restore CBehaviour's vtable pointer.
// SYNTHETIC: GRACHTEN 0x0045ff10
// CMachoBehaviour::~CMachoBehaviour

// VTABLE: GRACHTEN 0x004edc28
class CMachoBehaviour : public CBehaviour {
public:
    // The folded copy calls the destructor at 0x0045ff10.
    // FUNCTION: GRACHTEN 0x0045fe80
    // CMachoBehaviour::`scalar deleting destructor'
    // Each boat gets its own phase of the wave. name guessed
    CMachoBehaviour(undefined4 p_unk) : CBehaviour(p_unk) { m_unk0x08 = MERandomFloat(6.28f); }

    // A slow wave on the throttle. name guessed
    // FUNCTION: GRACHTEN 0x0045fea0
    void VTable0x04(CBehaviourResult& p_result) // vtable+0x04
    {
        float value = sin(0.0025f * g_game->m_time + m_unk0x08);
        p_result.m_unk0x00.m_value = value;
        if (value < 0.0f) {
            p_result.m_unk0x00.m_value = 0.0f;
            p_result.m_unk0x00.m_weight = 1.0f;
            return;
        }
        if (value > 1.0f) {
            p_result.m_unk0x00.m_value = 1.0f;
        }
        p_result.m_unk0x00.m_weight = 1.0f;
    }

    float m_unk0x08; // 0x08, name guessed: added to a slow wave
};

#endif // MACHOBEHAVIOUR_H
