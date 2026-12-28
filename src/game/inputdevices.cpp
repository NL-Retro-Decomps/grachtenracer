/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "inputdevices.h"
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x00414510
bool CreateInputDevices(int p_type, CWnd* p_window) // name guessed
{
    if (p_type == 1) {
        new MEDirectInputMouse(p_window->m_hWnd, AfxGetApp()->m_hInstance, false);
        new MEDirectInputJoystick(p_window->m_hWnd, AfxGetApp()->m_hInstance, false, false);
        new MEDirectInputKeyboard(p_window->m_hWnd, AfxGetApp()->m_hInstance, false);
    }
    else if (p_type == 0) {
        new MEWindowsMouse(p_window->m_hWnd);
        new MEWindowsJoystick();
        new MEWindowsKeyboard();
    }
    g_activeInput = g_keyboard;
    return true;
}
