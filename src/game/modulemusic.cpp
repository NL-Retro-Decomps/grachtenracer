/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <stdlib.h>

#include "game.h"
#include "module.h"

// Picks another of the three music tracks than the one before and starts it;
// m_track becomes -1 when it doesn't play.
// FUNCTION: GRACHTEN 0x0042f7c0
void CModule::PlayRandomTrack() // name guessed
{
    int track;
    do {
        track = rand() % 3 + 1;
    } while (track == m_track);

    m_track = track;
    m_music.Load(track + 1);
    m_music.Play();
    if (!m_music.IsPlaying()) {
        m_track = -1;
    }
    m_lastTime = g_game->m_time;
}

// FUNCTION: GRACHTEN 0x0042f820
int CModule::Update()
{
    if (m_track >= 0 && g_game->m_time - m_lastTime > 5000) {
        if (!m_music.IsPlaying()) {
            bool paused = g_game->m_paused;
            g_game->SetPaused(true);

            int track;
            do {
                track = rand() % 3 + 1;
            } while (track == m_track);

            m_track = track;
            m_music.Load(track + 1);
            m_music.Play();
            if (!m_music.IsPlaying()) {
                m_track = -1;
            }

            m_lastTime = g_game->m_time;
            g_game->SetPaused(paused);
        }
        m_lastTime = g_game->m_time;
    }
    return 0;
}
