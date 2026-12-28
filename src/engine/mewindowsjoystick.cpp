/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x00486cc0
MEWindowsJoystick::MEWindowsJoystick()
{
    m_id = JOYSTICKID1;
    m_result = joyGetDevCaps(JOYSTICKID1, &m_caps, sizeof(m_caps));
    if (m_result) {
        MEDebugPrint("Joystick Error %i in Function %s in class \"MEWindowsJoystick\" \n", m_result, "joyGetDevCaps");
        m_id = JOYSTICKID2;
        m_result = joyGetDevCaps(JOYSTICKID2, &m_caps, sizeof(m_caps));
        if (m_result) {
            MEDebugPrint("Joystick Error %i in Function %s in class \"MEWindowsJoystick\" \n", m_result, "joyGetDevCaps");
            m_available = false;
        }
    }
}

// FUNCTION: GRACHTEN 0x00486d80
CString MEWindowsJoystick::GetName()
{
    return "Windows Joystick";
}

// FUNCTION: GRACHTEN 0x00486dd0
MEWindowsJoystick::~MEWindowsJoystick()
{
}

// FUNCTION: GRACHTEN 0x00486de0
bool MEWindowsJoystick::Read()
{
    if (!m_available) {
        return false;
    }
    JOYINFOEX info;
    info.dwSize = sizeof(info);
    info.dwFlags = JOY_RETURNX | JOY_RETURNY | JOY_RETURNZ | JOY_RETURNBUTTONS;
    m_result = joyGetPosEx(m_id, &info);
    if (m_result != JOYERR_NOERROR) {
        MEDebugPrint("Joystick Error %i in Function %s in class \"MEWindowsJoystick\" \n", m_result, "joyGetPosEx");
        return false;
    }
    m_x = ((info.dwXpos - m_caps.wXmin) * 2.0f) / (m_caps.wXmax - m_caps.wXmin) - 1.0f;
    m_y = (info.dwYpos - m_caps.wYmin) * 2.0f / (m_caps.wYmax - m_caps.wYmin) - 1.0f;
    m_x *= g_axisScale;
    m_y *= g_axisScale;
    if (m_x < -1.0f) {
        m_x = -1.0f;
    }
    else if (m_x > 1.0f) {
        m_x = 1.0f;
    }
    if (m_y < -1.0f) {
        m_y = -1.0f;
    }
    else if (m_y > 1.0f) {
        m_y = 1.0f;
    }
    for (int i = 0; i < 32; i++) {
        m_buttons[i] = (info.dwButtons & (1 << i)) != 0;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00486f40
bool MEWindowsJoystick::SetActive(bool p_active)
{
    return true;
}
