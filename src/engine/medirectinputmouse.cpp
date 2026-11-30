#include "engine/meinput.h"

// STUB: GRACHTEN 0x00487f60
MEDirectInputMouse::MEDirectInputMouse(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00488040
CString MEDirectInputMouse::GetName()
{
    return "DirectInput Mouse";
}

// STUB: GRACHTEN 0x00488090
MEDirectInputMouse::~MEDirectInputMouse()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00488120
void MEDirectInputMouse::GetPosition(MEVector2& p_pos)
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
