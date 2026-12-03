#include "behaviour.h"

// The source file of 0x0045ce30, a helper that CUsePowerupBehaviour calls and that
// looks at a control's MEPhysicsNavigator. Its class is not known yet; so far only
// the file's two speed constants are here. Names guessed.

// km/h to m/s. Being a named constant, VC6 multiplies at start-up instead of
// folding the products below.
// GLOBAL: GRACHTEN 0x004edbb0
static const float g_kmhToMs = 1.0f / 3.6f; // name guessed

// GLOBAL: GRACHTEN 0x00522248
static float g_unk0x522248 = g_kmhToMs * 20.0f; // name guessed: 20 km/h

// GLOBAL: GRACHTEN 0x00522244
static float g_unk0x522244 = g_kmhToMs * 35.0f; // name guessed: 35 km/h

// STUB: GRACHTEN 0x0045ce30
bool CUsePowerupBehaviour::FUN_0045ce30(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}

// STUB: GRACHTEN 0x0045d3b0
bool CUsePowerupBehaviour::FUN_0045d3b0()
{
    // TODO
    return false;
}
