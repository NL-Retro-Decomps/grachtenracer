/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

DECOMP_SIZE_ASSERT(CBehaviour, 0x08)
DECOMP_SIZE_ASSERT(CBehaviourSet, 0x18)
DECOMP_SIZE_ASSERT(CBehaviourPair, 0x08)
DECOMP_SIZE_ASSERT(CBehaviourResult, 0x30)

// FUNCTION: GRACHTEN 0x0045a9b0
CBehaviourPair::CBehaviourPair()
{
    m_value = 0.0f;
    m_weight = 0.0f;
}

// FUNCTION: GRACHTEN 0x0045a9c0
void CBehaviourResult::Add(const CBehaviourResult& p_other)
{
    m_ahead.Add(p_other.m_ahead);
    m_back.Add(p_other.m_back);
    m_left.Add(p_other.m_left);
    m_right.Add(p_other.m_right);
    m_usePickUp.Add(p_other.m_usePickUp);
    m_dropPickUp.Add(p_other.m_dropPickUp);
}

// The stronger of each two opposite pairs wins, clamped to 0..1: 0x10
// against 0x18 for the steering (0x10 to one side, negative), 0x00 against
// 0x08 for the throttle (0x08 backwards, negative). The switches are on when
// both value and weight of their pair are above one half.
// FUNCTION: GRACHTEN 0x0045aa50
void CBehaviourResult::GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop)
{
    float left = m_left.m_value * m_left.m_weight;
    float right = m_right.m_value * m_right.m_weight;
    if (left > right) {
        if (left < 0.0f) {
            left = 0.0f;
        }
        else if (left > 1.0f) {
            left = 1.0f;
        }
        *p_steering = -left;
    }
    else {
        if (right < 0.0f) {
            right = 0.0f;
        }
        else if (right > 1.0f) {
            right = 1.0f;
        }
        *p_steering = right;
    }

    float ahead = m_ahead.m_value * m_ahead.m_weight;
    float back = m_back.m_value * m_back.m_weight;
    if (ahead > back) {
        if (ahead < 0.0f) {
            ahead = 0.0f;
        }
        else if (ahead > 1.0f) {
            ahead = 1.0f;
        }
        *p_throttle = ahead;
    }
    else {
        if (back < 0.0f) {
            back = 0.0f;
        }
        else if (back > 1.0f) {
            back = 1.0f;
        }
        *p_throttle = -back;
    }

    *p_use = m_usePickUp.m_value > 0.5f && m_usePickUp.m_weight > 0.5f;
    *p_drop = m_dropPickUp.m_value > 0.5f && m_dropPickUp.m_weight > 0.5f;
}

// FUNCTION: GRACHTEN 0x0045ac00
CBehaviour::CBehaviour(CController* p_controller) : m_controller(p_controller)
{
}
