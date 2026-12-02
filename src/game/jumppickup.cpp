#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "engine/menavigator.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x004628d0
void CJumpPickUp::VTable0x04()
{
    g_stringTable.GetString(10001);
}

// FUNCTION: GRACHTEN 0x004628e0
void CJumpPickUp::Use(CBoat* p_boat)
{
    MEVector3 jump(0.0f, 5000.0f, -5000.0f);
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\Jump.wav", (MEObject*) p_boat);
        source->VTable0x1c(false);
        source->Release(true);
        MEPhysicsNavigator* navigator = (MEPhysicsNavigator*) p_boat->m_navigator;
        navigator->FUN_004940e0(p_boat->m_matrix.TransformPoint(jump));
    }
    m_count--;
}
