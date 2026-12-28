/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <stdlib.h>

class CGame {
public:
    char pad[0x10];
    unsigned int m_time;
    bool m_paused;
    void SetPaused(bool paused);
};
extern CGame* g_game;

class CMusic {
public:
    bool IsPlaying();
    void Load(int track);
    void Play();
    char pad[0xc];
};

class CModule {
public:
    virtual ~CModule();
    int UpdateMusic();
    CMusic m_music;
    int m_track;
    unsigned int m_lastTime;
};

int CModule::UpdateMusic()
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
            if (!m_music.IsPlaying())
                m_track = -1;
            m_lastTime = g_game->m_time;
            g_game->SetPaused(paused);
        }
        m_lastTime = g_game->m_time;
    }
    return 0;
}
