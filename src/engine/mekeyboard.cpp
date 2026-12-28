/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

// GLOBAL: GRACHTEN 0x005229c8
MEKeyboard* g_keyboard;

// GLOBAL: GRACHTEN 0x0050f1cc
float g_keyStep = 0.1f; // how far an arrow key moves the axis

// GLOBAL: GRACHTEN 0x0050f1ec
float g_axisScale = 0.1f; // the joystick and the Windows keyboard scale by it

// FUNCTION: GRACHTEN 0x004731d0
MEKeyboard::MEKeyboard()
{
    if (g_keyboard) {
        delete g_keyboard;
    }
    g_keyboard = this;
    for (int i = 0; i < 0x100; i++) {
        m_keysHeld[i] = 0;
        m_keysPressed[i] = 0;
    }
}

// FUNCTION: GRACHTEN 0x00473270
MEKeyboard::~MEKeyboard()
{
    g_keyboard = NULL;
}

// FUNCTION: GRACHTEN 0x00473290
void MEKeyboard::Clear()
{
    for (int i = 0; i < 0x100; i++) {
        m_keysHeld[i] = 0;
        m_keysPressed[i] = 0;
    }
}

// FUNCTION: GRACHTEN 0x004732c0
bool MEKeyboard::Read()
{
    m_x = 0;
    if (IsKeyDown(VK_LEFT)) {
        m_x = -g_keyStep;
    }
    if (IsKeyDown(VK_RIGHT)) {
        m_x = g_keyStep;
    }
    m_y = 0;
    if (IsKeyDown(VK_UP)) {
        m_y = -g_keyStep;
    }
    if (IsKeyDown(VK_DOWN)) {
        m_y = g_keyStep;
    }
    m_buttons[0] = IsKeyDown(VK_CONTROL);
    m_buttons[1] = IsKeyDown(VK_SHIFT);
    return true;
}
