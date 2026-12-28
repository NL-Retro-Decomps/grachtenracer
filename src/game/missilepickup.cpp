/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "missilecontrol.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x00463af0
void CMissilePickUp::LoadName()
{
    g_stringTable.GetString(10003);
}

// The first column, like GetAxisX but inlined here. Names guessed.
static inline MEVector3 SideAxis(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_values[0], p_matrix.m_values[4], p_matrix.m_values[8]);
}

// Fires two missiles, one from each side of the boat, at the same target.
// Get copies x with mov. Binding the other two components by reference lets
// VC6 load both on the FPU before storing either of them. Names guessed.
// FUNCTION: GRACHTEN 0x00463b00
void CMissilePickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\GoHMissileBoat.wav", (MEObject*) p_boat);
        source->Play(false);
        source->Release(true);
        MEVector3 side = SideAxis(p_boat->m_matrix); // name guessed
        METransform matrix = p_boat->m_matrix;
        const float& y = matrix.m_values[7];
        const float& z = matrix.m_values[11];
        matrix.SetPosition(MEVector3(matrix.Get(0, 3), y, z));
        CBoat* target = CMissileControl::FindTarget(p_boat); // name guessed
        g_world->AddChild(new CMissileControl(matrix, MEVector3(side.m_x * -2.0f, 4.0f, side.m_z * -2.0f) + p_boat->m_velocity, p_boat, target, false));
        g_world->AddChild(new CMissileControl(matrix, MEVector3(side.m_x * 2.0f, 4.0f, side.m_z * 2.0f) + p_boat->m_velocity, p_boat, target, true));
    }
    m_count--;
}
