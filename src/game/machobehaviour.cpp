#include "behaviour.h"

#include <math.h>

#include "game.h"

// The original uses an inline sine (fsin in the exe); sin() here becomes a
// call to the C library, so this function cannot be a byte match. name guessed
// FUNCTION: GRACHTEN 0x0045fea0
CBehaviourResult CMachoBehaviour::VTable0x04()
{
    CBehaviourResult result;

    result.m_a = sin(0.0025f * g_game->m_time + m_unk0x08);
    if (result.m_a < 0.0f) {
        return CBehaviourResult(0.0f, 1.0f);
    }
    if (result.m_a > 1.0f) {
        result.m_a = 1.0f;
    }
    result.m_b = 1.0f;
    return result;
}
