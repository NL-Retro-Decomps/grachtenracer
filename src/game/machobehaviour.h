/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    // Each boat gets its own phase of the wave.
    CMachoBehaviour(CController* p_controller) : CBehaviour(p_controller) { m_phase = MERandomFloat(6.28f); }

    // A slow wave on the throttle.
    // FUNCTION: GRACHTEN 0x0045fea0
    void Decide(CBehaviourResult& p_result) // vtable+0x04
    {
        float value = sin(0.0025f * g_game->m_time + m_phase);
        p_result.m_ahead.m_value = value;
        if (value < 0.0f) {
            p_result.m_ahead.m_value = 0.0f;
            p_result.m_ahead.m_weight = 1.0f;
            return;
        }
        if (value > 1.0f) {
            p_result.m_ahead.m_value = 1.0f;
        }
        p_result.m_ahead.m_weight = 1.0f;
    }

    float m_phase; // 0x08, added to a slow wave
};

#endif // MACHOBEHAVIOUR_H
