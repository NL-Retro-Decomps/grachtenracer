#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "engine/mecontrol.h"

// The original uses an inline sine (fsin in the exe); sin() here becomes a
// call to the C library, so this function cannot be a byte match. name guessed
// FUNCTION: GRACHTEN 0x0045a4a0
CBehaviourResult CAntiBackFlipBehaviour::VTable0x04()
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    MEVector3 up = ((MEControl*)controller->m_control)->m_matrix.GetAxisZ(); // cast guessed
    float length = up.Length();
    CBehaviourResult result;

    if (sin(0.5235987715423107) < -(1.0f / length * up.m_y)) {
        result.m_unk0x08 = 1.0f;
        result.m_unk0x0c = 1.0f;
    }
    if (result.m_unk0x08 < 0.0f) {
        result.m_unk0x08 = 0.0f;
        return result;
    }
    if (result.m_unk0x08 > 1.0f) {
        result.m_unk0x08 = 1.0f;
    }
    return result;
}
