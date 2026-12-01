#include "engine/meinput.h"

// GLOBAL: GRACHTEN 0x0050eaf4
float g_mouseScale = 0.01f;

// STUB: GRACHTEN 0x00486f70
MEWindowsMouse::MEWindowsMouse(undefined4 p_unk)
{
    // TODO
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
bool MEWindowsMouse::VTable0x08()
{
    if (GetTickCount() - m_unk0x30 < 20) {
        return true;
    }
    m_unk0x30 = GetTickCount();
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
