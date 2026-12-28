/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0045a440
CAntiBackFlipBehaviour::CAntiBackFlipBehaviour(CController* p_controller) : CBehaviour(p_controller)
{
}

// GLOBAL: GRACHTEN 0x004edb00
static const double g_maxPitch = 0.5235987715423107; // 30 degrees in radians

// Pushes the boat back when its up axis tips over by more than 30 degrees.
// The length is written out with y first: MEVector3::Length keeps y on the
// FPU (91.84%), x first gives the sum in another order (an effective match).
// FUNCTION: GRACHTEN 0x0045a4a0
void CAntiBackFlipBehaviour::Decide(CBehaviourResult& p_result)
{
    CController* controller = m_controller;
    MEVector3 up = controller->m_control->m_matrix.GetAxisZ();
    float length = sqrt(up.m_y * up.m_y + up.m_x * up.m_x + up.m_z * up.m_z);

    if (-(1.0f / length * up.m_y) > sin(g_maxPitch)) {
        p_result.m_back.m_value = 1.0f;
        p_result.m_back.m_weight = 1.0f;
    }
    if (p_result.m_back.m_value < 0.0f) {
        p_result.m_back.m_value = 0.0f;
        return;
    }
    if (p_result.m_back.m_value > 1.0f) {
        p_result.m_back.m_value = 1.0f;
    }
}
