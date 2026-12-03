#include "behaviour.h"

#include <math.h>

#include "game.h"

// A slow wave on the throttle. name guessed
// FUNCTION: GRACHTEN 0x0045fea0
void CMachoBehaviour::VTable0x04(CBehaviourResult& p_result)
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
