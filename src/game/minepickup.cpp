/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "minecontrol.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x00462d80
CMinePickUp::CMinePickUp() : CPickUp(3)
{
    m_count = 2;
}

// FUNCTION: GRACHTEN 0x00462dc0
void CMinePickUp::LoadName()
{
    g_stringTable.GetString(10000);
}

// FUNCTION: GRACHTEN 0x00462dd0
void CMinePickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\GoMineBoat.wav", (MEObject*) p_boat);
        source->Play(false);
        source->Release(true);
        g_world->AddChild(new CMineControl(p_boat->m_matrix, p_boat));
    }
    m_count--;
}
