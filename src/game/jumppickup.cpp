/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "engine/menavigator.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x004628d0
void CJumpPickUp::LoadName()
{
    g_stringTable.GetString(10001);
}

// FUNCTION: GRACHTEN 0x004628e0
void CJumpPickUp::Use(CBoat* p_boat)
{
    MEVector3 jump(0.0f, 5000.0f, -5000.0f);
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\Jump.wav", (MEObject*) p_boat);
        source->Play(false);
        source->Release(true);
        MEPhysicsNavigator* navigator = (MEPhysicsNavigator*) p_boat->m_navigator;
        navigator->ApplyImpulse(p_boat->m_matrix.TransformPoint(jump));
    }
    m_count--;
}
