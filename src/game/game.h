/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef GAME_H
#define GAME_H

#include <afx.h>

#include "decomp.h"

// Class name not known yet.
class CGame { // SIZE 0x20
public:
    CGame();
    ~CGame();
    void SetPaused(bool p_paused); // name guessed
    void Update();                 // name guessed: once a frame, measures the frame time
    unsigned int GetTime() const { return m_time; } // name guessed

    int m_frameCount;          // 0x00, name guessed
    DWORD m_lastTick;          // 0x04, name guessed: GetTickCount when it was made
    int m_frameTime;           // 0x08, milliseconds since the last frame (name guessed)
    int m_averageFrameTime;    // 0x0c, name guessed: over the last 30 frames
    unsigned int m_time;       // 0x10, milliseconds
    bool m_paused;             // 0x14, name guessed
    bool m_unk0x15;            // 0x15
    CString m_unk0x18[2];      // 0x18
};

extern CGame* g_game;

#endif // GAME_H
