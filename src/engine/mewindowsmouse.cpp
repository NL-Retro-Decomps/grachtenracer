/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"
#include "engine/me3dapi.h"

// GLOBAL: GRACHTEN 0x0050eaf4
float g_mouseScale = 0.01f;

// FUNCTION: GRACHTEN 0x00486f70
MEWindowsMouse::MEWindowsMouse(HWND p_hwnd) : m_hwnd(p_hwnd)
{
    if (g_3dAPI && !g_3dAPI->m_windowed) {
        m_centerX = g_3dAPI->m_width / 2;
        m_centerY = g_3dAPI->m_height / 2;
    }
    else {
        RECT rect;
        GetWindowRect(m_hwnd, &rect);
        m_centerX = (rect.left + rect.right) / 2;
        m_centerY = (rect.top + rect.bottom) / 2;
    }
    m_x = 0.0f;
    m_lastX = m_centerX;
    m_lastY = m_centerY;
    m_y = 0.0f;
    SetCursorPos(m_lastX, m_lastY);
}

// FUNCTION: GRACHTEN 0x00487010
CString MEWindowsMouse::GetName()
{
    return "Windows Mouse";
}

// FUNCTION: GRACHTEN 0x00487060
MEWindowsMouse::~MEWindowsMouse()
{
    // Bring the cursor's display count back to zero.
    int diff = -ShowCursor(TRUE);
    if (diff != 0) {
        if (diff < 0) {
            for (int i = 0; i < -diff; i++) {
                ShowCursor(FALSE);
            }
        }
        else if (diff > 0) {
            for (int j = 0; j < diff; j++) {
                ShowCursor(TRUE);
            }
        }
    }
    ReleaseCapture();
}

// FUNCTION: GRACHTEN 0x004870c0
void MEWindowsMouse::GetPosition(MEVector2& p_pos)
{
    POINT cursor;
    GetCursorPos(&cursor);
    int x = cursor.x;
    int y = cursor.y;
    RECT rect;
    GetWindowRect(m_hwnd, &rect);
    x -= rect.left;
    y -= rect.top;
    p_pos.m_x = x;
    p_pos.m_y = y;
}

// FUNCTION: GRACHTEN 0x00487120
bool MEWindowsMouse::Read()
{
    if (GetTickCount() - m_lastReadTime < 20) {
        return true;
    }
    m_lastReadTime = GetTickCount();
    POINT cursor;
    GetCursorPos(&cursor);
    LONG x = cursor.x;
    LONG y = cursor.y;
    m_x = (x - m_lastX) * g_mouseScale;
    m_y = (y - m_lastY) * g_mouseScale;
    if (x < m_centerX - 50) {
        x += 100;
    }
    else if (x > m_centerX + 50) {
        x -= 100;
    }
    if (y < m_centerY - 50) {
        y += 100;
    }
    else if (y > m_centerY + 50) {
        y -= 100;
    }
    if (x != m_lastX || y != m_lastY) {
        m_lastX = x;
        m_lastY = y;
        SetCursorPos(x, y);
    }
    m_buttons[0] = ((WORD) GetKeyState(VK_LBUTTON) >> 12) & 1;
    m_buttons[1] = ((WORD) GetKeyState(VK_RBUTTON) >> 12) & 1;
    return true;
}

// FUNCTION: GRACHTEN 0x00487200
bool MEWindowsMouse::SetActive(bool p_active)
{
    // Bring the cursor's display count to 0 (shown) or -1 (hidden).
    bool show = !p_active;
    int count = ShowCursor(show);
    int diff;
    if (show) {
        diff = 0 - count;
    }
    else {
        diff = -1 - count;
    }
    if (diff != 0) {
        if (diff < 0) {
            for (int i = 0; i < -diff; i++) {
                ShowCursor(FALSE);
            }
        }
        else if (diff > 0) {
            for (int j = 0; j < diff; j++) {
                ShowCursor(TRUE);
            }
        }
    }
    if (p_active) {
        SetCapture(m_hwnd);
        if (g_3dAPI && !g_3dAPI->m_windowed) {
            m_centerX = g_3dAPI->m_width / 2;
            m_centerY = g_3dAPI->m_height / 2;
        }
        else {
            RECT rect;
            GetWindowRect(m_hwnd, &rect);
            m_centerX = (rect.left + rect.right) / 2;
            m_centerY = (rect.top + rect.bottom) / 2;
        }
        m_x = 0.0f;
        m_lastX = m_centerX;
        m_lastY = m_centerY;
        m_y = 0.0f;
        SetCursorPos(m_lastX, m_lastY);
    }
    else {
        ReleaseCapture();
    }
    return true;
}
