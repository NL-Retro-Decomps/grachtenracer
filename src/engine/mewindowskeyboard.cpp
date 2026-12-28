/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x00486b90
MEWindowsKeyboard::MEWindowsKeyboard()
{
    // Reading every key once clears the "pressed since the last call" bits.
    for (int i = 0; i < 0x100; i++) {
        GetAsyncKeyState(i);
    }
}

// FUNCTION: GRACHTEN 0x00486bc0
CString MEWindowsKeyboard::GetName()
{
    return "Windows Keyboard";
}

// FUNCTION: GRACHTEN 0x00486c10
MEWindowsKeyboard::~MEWindowsKeyboard()
{
}

// FUNCTION: GRACHTEN 0x00486c20
bool MEWindowsKeyboard::SetActive(bool)
{
    Clear();
    return true;
}

// FUNCTION: GRACHTEN 0x00486c30
void MEWindowsKeyboard::Clear()
{
    for (int i = 0; i < 0x100; i++) {
        GetAsyncKeyState(i);
    }
}

// FUNCTION: GRACHTEN 0x00486c50
bool MEWindowsKeyboard::Read()
{
    for (int i = 0; i < 0x100; i++) {
        unsigned int state = GetAsyncKeyState(i);
        m_keysHeld[i] = (state >> 15) & 1;
        m_keysPressed[i] = (state & 0x8001) != 0;
    }
    return MEKeyboard::Read();
}
