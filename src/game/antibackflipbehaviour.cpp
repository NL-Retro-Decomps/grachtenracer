#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "engine/mecontrol.h"

// Pushes the boat back when its up axis tips over by more than 30 degrees.
// The original reads the up axis's y from memory for both multiplications;
// here it stays on the FPU (91.84%). name guessed
// FUNCTION: GRACHTEN 0x0045a4a0
void CAntiBackFlipBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    MEVector3 up = ((MEControl*)controller->m_control)->m_matrix.GetAxisZ(); // cast guessed
    float length = up.Length();

    if (-(1.0f / length * up.m_y) > sin(0.5235987715423107)) {
        p_result.m_unk0x08.m_value = 1.0f;
        p_result.m_unk0x08.m_weight = 1.0f;
    }
    if (p_result.m_unk0x08.m_value < 0.0f) {
        p_result.m_unk0x08.m_value = 0.0f;
        return;
    }
    if (p_result.m_unk0x08.m_value > 1.0f) {
        p_result.m_unk0x08.m_value = 1.0f;
    }
}
