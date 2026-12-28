/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "racemodule.h"
#include "engine/meinput.h"
#include "shuttercontrol.h"
#include "textboxcontrol.h"

// Slot 0x14 calls this while the question is open. The arrow keys move the
// highlight and space or return takes the selection. names guessed
// FUNCTION: GRACHTEN 0x00420920
void CGameModule::HandleQuestionKeys()
{
    if (g_activeInput && g_keyboard) {
        if (g_keyboard->IsKeyDown(VK_UP)) {
            m_questionBox.m_ptr->SetHighlight(0);
        }
        if (g_keyboard->IsKeyDown(VK_DOWN)) {
            m_questionBox.m_ptr->SetHighlight(1);
        }
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (m_questionBox.m_ptr->m_highlight == 0) {
                m_shutter.m_ptr->Lower();
                m_shutter.m_ptr->ShowTexts(false);
                m_state = 4;
            }
            ShowQuestion(false);
        }
    }
}

// GLOBAL: GRACHTEN 0x00520a28
static DWORD g_lastKeyTick; // name guessed

// GLOBAL: GRACHTEN 0x00520a2c
static unsigned char g_escapeDown; // name guessed

// GLOBAL: GRACHTEN 0x00520a2d
static bool g_pauseDown; // name guessed

// The timer and the guard for its first use. name guessed
// GLOBAL: GRACHTEN 0x00520a08
// ?s_delay@?1??KeyDelay@@YAAAMM@Z@4MA

// GLOBAL: GRACHTEN 0x00520a0c
// ??_B?1??KeyDelay@@YAAAMM@Z@51

inline float& KeyDelay(float p_initial)
{
    static float s_delay = p_initial; // name guessed
    return s_delay;
}

// Slot 0x14 handles the help and question boxes separately. The pause and
// escape keys have their own latches. Holding F1 or F11 keeps the delay
// before the next check. names guessed
// FUNCTION: GRACHTEN 0x004209b0
void CGameModule::HandleKeys()
{
    DWORD now = GetTickCount(); // name guessed
    if (now < g_lastKeyTick) {
        g_lastKeyTick = now;
    }
    float& delay = KeyDelay(0.3f); // name guessed
    float elapsed = (now - g_lastKeyTick) * 0.001f; // name guessed
    if (0.3f < elapsed) {
        elapsed = 0.3f;
    }
    g_lastKeyTick = now;
    if (delay > 0.0f) {
        delay -= elapsed;
        return;
    }
    delay = 0.3f;

    if ((g_keyboard->IsKeyDown('P') || g_keyboard->IsKeyDown(VK_TAB) || g_keyboard->IsKeyDown(VK_PAUSE)) && !g_pauseDown) {
        if (m_state == 2 && m_canPause) {
            TogglePause();
            g_pauseDown = true;
        }
    }
    else {
        g_pauseDown = g_keyboard->IsKeyDown('P') || g_keyboard->IsKeyDown(VK_PAUSE) || g_keyboard->IsKeyDown(VK_TAB);
    }

    if (g_keyboard->IsKeyDown(VK_ESCAPE) && m_state == 2 && !g_escapeDown) {
        if (!m_paused) {
            if (m_asksToQuit) {
                ShowQuestion(true);
            }
            else {
                m_shutter.m_ptr->Lower();
                m_shutter.m_ptr->ShowTexts(false);
                m_state = 4;
            }
        }
        else {
            TogglePause();
            g_escapeDown = true;
            g_pauseDown = true;
        }
    }
    else {
        g_escapeDown = g_keyboard->IsKeyDown(VK_ESCAPE);
    }

    if (g_keyboard->IsKeyDown(VK_F1)) {
        ShowHelp(true);
    }
    else if (g_keyboard->IsKeyDown(VK_F11)) {
        m_debugText->m_visible = !m_debugText->m_visible;
    }
    else {
        delay = 0.0f;
    }
}
