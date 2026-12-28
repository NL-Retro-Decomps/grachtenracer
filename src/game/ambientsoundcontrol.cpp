/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "ambientsoundcontrol.h"

#include "engine/memath.h"
#include "game/game.h"

DECOMP_SIZE_ASSERT(CAmbientSoundControl, 0xcc)

// FUNCTION: GRACHTEN 0x0040ee30
void CAmbientSoundControl::EnableWithWaits() // name guessed
{
    m_enabled = true;
    m_minWait = 1000;
    m_randomWait = 5000;
    m_wait = 0;
}

// FUNCTION: GRACHTEN 0x0040ee60
MEBoundingBox CAmbientSoundControl::GetBounds()
{
    MEVector3 position = m_matrix.GetPosition();
    return MEBoundingBox(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f).Moved(position);
}

// FUNCTION: GRACHTEN 0x0040eec0
void CAmbientSoundControl::Update()
{
    if (!m_enabled) {
        return;
    }
    if (m_sound && !m_sound->IsPlaying()) {
        m_wait -= g_game->m_frameTime;
        if (m_wait < 0) {
            m_sound->Play(false);
            m_wait = MERandom(m_randomWait) + m_minWait;
        }
    }
    MEModelControl::Update();
}

// The inlined ~MEModelControl releases the vector's elements through an
// out-of-line MEReferencable::Release. The original linker folded that copy
// into the identical 0x00404530; ours (/DEBUG, no /OPT:ICF) keeps it apart, so
// that one call differs.
// FUNCTION: GRACHTEN 0x0040ef50
CAmbientSoundControl::~CAmbientSoundControl()
{
    delete m_sound;
    m_sound = NULL;
}
