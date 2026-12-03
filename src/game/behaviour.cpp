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
    m_unk0x00.Add(p_other.m_unk0x00);
    m_unk0x08.Add(p_other.m_unk0x08);
    m_unk0x10.Add(p_other.m_unk0x10);
    m_unk0x18.Add(p_other.m_unk0x18);
    m_unk0x20.Add(p_other.m_unk0x20);
    m_unk0x28.Add(p_other.m_unk0x28);
}

// The stronger of each two opposite pairs wins, clamped to 0..1: 0x10
// against 0x18 for the steering (0x10 to one side, negative), 0x00 against
// 0x08 for the throttle (0x08 backwards, negative). The switches are on when
// both value and weight of their pair are above one half. names guessed
// FUNCTION: GRACHTEN 0x0045aa50
void CBehaviourResult::FUN_0045aa50(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    float left = m_unk0x10.m_value * m_unk0x10.m_weight;  // name guessed
    float right = m_unk0x18.m_value * m_unk0x18.m_weight; // name guessed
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

    float ahead = m_unk0x00.m_value * m_unk0x00.m_weight; // name guessed
    float back = m_unk0x08.m_value * m_unk0x08.m_weight;  // name guessed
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

    *p_unk3 = m_unk0x20.m_value > 0.5f && m_unk0x20.m_weight > 0.5f;
    *p_unk4 = m_unk0x28.m_value > 0.5f && m_unk0x28.m_weight > 0.5f;
}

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

// Asks every behaviour, the last one first, and adds up what they say.
// FUNCTION: GRACHTEN 0x0045ad50
void CBehaviourSet::VTable0x04(CBehaviourResult& p_result)
{
    if (m_behaviours.size() == 0) {
        return;
    }

    CBehaviourResult total;
    m_behaviours.back()->VTable0x04(total);

    for (std::vector<CBehaviour*>::iterator it = m_behaviours.end() - 1; it != m_behaviours.begin(); it--) {
        CBehaviourResult result;
        it[-1]->VTable0x04(result);
        total.Add(result);
    }

    p_result = total;
}
