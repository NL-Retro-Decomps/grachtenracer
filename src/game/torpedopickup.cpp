/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "torpedocontrol.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x00464b60
CTorpedoPickUp::CTorpedoPickUp() : CPickUp(1)
{
    m_count = 3;
}

// FUNCTION: GRACHTEN 0x00464b90
void CTorpedoPickUp::LoadName()
{
    g_stringTable.GetString(10002);
}

// FUNCTION: GRACHTEN 0x00464ba0
void CTorpedoPickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\GoTorpedoBoat.wav", (MEObject*) p_boat);
        source->Play(false);
        source->Release(true);
        g_world->AddChild(new CTorpedoControl(p_boat->m_matrix, p_boat));
    }
    m_count--;
}
