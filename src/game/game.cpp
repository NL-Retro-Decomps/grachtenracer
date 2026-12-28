/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "game.h"
#include <istream> // VC6 ctype initialization for the game clock

// GLOBAL: GRACHTEN 0x005230c0
CGame* g_game;

// GLOBAL: GRACHTEN 0x005230c4
static unsigned int g_ticks; // name guessed: milliseconds of the frames counted so far

// GLOBAL: GRACHTEN 0x005230c8
static int g_frames; // name guessed

DECOMP_SIZE_ASSERT(CGame, 0x20)

// FUNCTION: GRACHTEN 0x00481570
CGame::CGame()
    : m_frameCount(0), m_lastTick(0), m_frameTime(0), m_averageFrameTime(0), m_time(0), m_paused(false), m_unk0x15(true)
{
    g_game = this;
    m_lastTick = GetTickCount();
}

// FUNCTION: GRACHTEN 0x004815d0
CGame::~CGame()
{
    g_game = NULL;
}

// FUNCTION: GRACHTEN 0x004815f0
void CGame::SetPaused(bool p_paused)
{
    if (m_paused != p_paused) {
        m_paused = p_paused;
        if (!p_paused) {
            m_lastTick = GetTickCount();
        }
    }
}

// FUNCTION: GRACHTEN 0x00481610
void CGame::Update()
{
    if (!m_paused) {
        m_frameCount++;
        DWORD now = GetTickCount(); // name guessed
        if (now < m_lastTick) {
            m_lastTick = now;
        }
        m_frameTime = now - m_lastTick;
        m_lastTick = now;
        m_time += m_frameTime;

        g_ticks += m_frameTime;
        g_frames++;
        if (g_frames == 30) {
            m_averageFrameTime = g_ticks * (1.0f / 30.0f);
            g_ticks = 0;
            g_frames = 0;
        }
    }
    else {
        m_frameTime = 0;
    }
}
