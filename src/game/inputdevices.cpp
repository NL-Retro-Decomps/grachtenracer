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
    g_unk0x5226d4 = g_keyboard;
    return true;
}
