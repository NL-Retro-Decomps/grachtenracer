/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

#include <dinput.h>

// The build does not link dinput.lib, so the mouse's GUIDs and data format are
// written out.

// GLOBAL: GRACHTEN 0x004ef380
extern "C" const GUID GUID_XAxis = {0xa36d02e0, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef390
extern "C" const GUID GUID_YAxis = {0xa36d02e1, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef3a0
extern "C" const GUID GUID_ZAxis = {0xa36d02e2, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef430
extern "C" const GUID GUID_SysMouse = {0x6f1d2b60, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x00512288
DIOBJECTDATAFORMAT c_rgodfDIMouse[7] = {
    {&GUID_XAxis, 0x00, 0x00ffff03, 0},
    {&GUID_YAxis, 0x04, 0x00ffff03, 0},
    {&GUID_ZAxis, 0x08, 0x80ffff03, 0},
    {NULL, 0x0c, 0x00ffff0c, 0},
    {NULL, 0x0d, 0x00ffff0c, 0},
    {NULL, 0x0e, 0x80ffff0c, 0},
    {NULL, 0x0f, 0x80ffff0c, 0},
};

// GLOBAL: GRACHTEN 0x004ef710
extern "C" const DIDATAFORMAT c_dfDIMouse = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_RELAXIS, sizeof(DIMOUSESTATE), 7, c_rgodfDIMouse};

typedef HRESULT(WINAPI* MEDirectInputCreateProc)(HINSTANCE, DWORD, IMEDirectInput**, IUnknown*);

// FUNCTION: GRACHTEN 0x00487f60
MEDirectInputMouse::MEDirectInputMouse(HWND p_hwnd, HINSTANCE p_instance, bool p_exclusive)
    : m_hwnd(p_hwnd), m_library(NULL), m_input(NULL), m_device(NULL)
{
    m_library = LoadLibrary("DINPUT.DLL");
    if (m_library) {
        MEDirectInputCreateProc create = (MEDirectInputCreateProc) GetProcAddress(m_library, "DirectInputCreateA");
        if (create) {
            m_result = create(p_instance, 0x700, &m_input, NULL);
            if (FAILED(m_result)) {
                CString message;
                message.Format("DirectInput error %x in function \"%s\" in Class \"MEDirectInputMouse\"", m_result, "DirectInputCreate");
            }
            else if (Init(p_exclusive)) {
                return;
            }
        }
    }
    m_available = false;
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
    m_available = false;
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

// As a helper with an if, the level is computed in eax, as in the exe; with ?:
// VC6 takes ecx.
static inline DWORD CooperativeLevel(bool p_exclusive)
{
    if (p_exclusive) {
        return DISCL_EXCLUSIVE | DISCL_FOREGROUND;
    }
    return DISCL_NONEXCLUSIVE | DISCL_FOREGROUND;
}

// FUNCTION: GRACHTEN 0x00488180
bool MEDirectInputMouse::Init(bool p_exclusive)
{
    m_result = m_input->CreateDevice(GUID_SysMouse, (IUnknown**) &m_device, NULL);
    if (!CheckResult(m_result, "CreateDevice")) {
        return false;
    }
    m_result = m_device->SetDataFormat(&c_dfDIMouse);
    if (!CheckResult(m_result, "SetDataFormat")) {
        return false;
    }
    m_result = m_device->SetCooperativeLevel(m_hwnd, CooperativeLevel(p_exclusive));
    if (!CheckResult(m_result, "SetCooperativeLevel")) {
        return false;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00488210
bool MEDirectInputMouse::SetActive(bool p_active)
{
    if (!m_available) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (p_active) {
        m_device->Acquire();
    }
    else {
        m_device->Unacquire();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00488250
bool MEDirectInputMouse::Read()
{
    if (!m_available) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (GetTickCount() - m_lastReadTime >= 20) {
        m_lastReadTime = GetTickCount();
        MEMouseState state;
        m_result = m_device->GetDeviceState(sizeof(state), &state);
        if (!CheckResult(m_result, "GetDeviceState")) {
            SetActive(true);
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
