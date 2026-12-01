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

// FUNCTION: GRACHTEN 0x00488090
MEDirectInputMouse::~MEDirectInputMouse()
{
    if (m_device) {
        m_device->Unacquire();
        m_device->Release();
        m_device = NULL;
    }
    if (m_input) {
        m_input->Release();
        m_input = NULL;
    }
    if (m_library) {
        FreeLibrary(m_library);
        m_library = NULL;
    }
    m_unk0x04 = false;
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

// FUNCTION: GRACHTEN 0x00488210
bool MEDirectInputMouse::VTable0x0c(bool p_on)
{
    if (!m_unk0x04) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (p_on) {
        m_device->Acquire();
    }
    else {
        m_device->Unacquire();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00488250
bool MEDirectInputMouse::VTable0x08()
{
    if (!m_unk0x04) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (GetTickCount() - m_unk0x30 >= 20) {
        m_unk0x30 = GetTickCount();
        MEMouseState state;
        m_result = m_device->GetState(sizeof(state), &state);
        if (!CheckResult(m_result, "GetDeviceState")) {
            VTable0x0c(true);
            return false;
        }
        m_x = state.m_x * g_mouseScale;
        m_y = state.m_y * g_mouseScale;
        for (int i = 0; i < 32; i++) {
            m_buttons[i] = state.m_buttons[i] >> 7;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00488300
bool MEDirectInputMouse::CheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result >= 0) {
        return true;
    }
    CString message;
    message.Format("DirectInput error %x in function \"%s\" in Class \"MEDirectInputMouse\"", p_result, p_function);
    return false;
}
