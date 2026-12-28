/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

#include <dinput.h>

// Like the mouse's, the keyboard's GUIDs and data format are written out, as
// the build does not link dinput.lib.

// GLOBAL: GRACHTEN 0x004ef400
extern "C" const GUID GUID_Key = {0x55728220, 0xd33c, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef440
extern "C" const GUID GUID_SysKeyboard = {0x6f1d2b61, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// One entry per key: the key's byte in the state and an optional button.
#define ME_KEY(p_index) {&GUID_Key, p_index, ME_DIDFT_OPTIONAL | DIDFT_BUTTON | DIDFT_MAKEINSTANCE(p_index), 0}
#define ME_KEYS4(p_index) ME_KEY(p_index), ME_KEY(p_index + 1), ME_KEY(p_index + 2), ME_KEY(p_index + 3)
#define ME_KEYS16(p_index) ME_KEYS4(p_index), ME_KEYS4(p_index + 4), ME_KEYS4(p_index + 8), ME_KEYS4(p_index + 12)
#define ME_KEYS64(p_index) ME_KEYS16(p_index), ME_KEYS16(p_index + 16), ME_KEYS16(p_index + 32), ME_KEYS16(p_index + 48)

// GLOBAL: GRACHTEN 0x005123a8
DIOBJECTDATAFORMAT c_rgodfDIKeyboard[256] = {ME_KEYS64(0), ME_KEYS64(64), ME_KEYS64(128), ME_KEYS64(192)};

// GLOBAL: GRACHTEN 0x004ef740
extern "C" const DIDATAFORMAT c_dfDIKeyboard = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_RELAXIS, 256, 256, c_rgodfDIKeyboard};

typedef HRESULT(WINAPI* MEDirectInputCreateProc)(HINSTANCE, DWORD, IMEDirectInput**, IUnknown*);

// FUNCTION: GRACHTEN 0x00487330
MEDirectInputKeyboard::MEDirectInputKeyboard(HWND p_hwnd, HINSTANCE p_instance, bool p_exclusive)
    : m_library(NULL), m_input(NULL), m_device(NULL), m_hwnd(p_hwnd)
{
    MEKeyboard::Clear();
    m_library = LoadLibrary("DINPUT.DLL");
    if (m_library) {
        MEDirectInputCreateProc create = (MEDirectInputCreateProc) GetProcAddress(m_library, "DirectInputCreateA");
        if (create) {
            m_result = create(p_instance, 0x700, &m_input, NULL);
            if (SUCCEEDED(m_result)) {
                if (Init(p_exclusive)) {
                    return;
                }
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
            }
        }
    }
    m_available = false;
}

// FUNCTION: GRACHTEN 0x00487440
CString MEDirectInputKeyboard::GetName()
{
    return "DirectInput Keyboard";
}

// FUNCTION: GRACHTEN 0x00487490
MEDirectInputKeyboard::~MEDirectInputKeyboard()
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

// FUNCTION: GRACHTEN 0x00487530
bool MEDirectInputKeyboard::Init(bool p_exclusive)
{
    m_result = m_input->CreateDevice(GUID_SysKeyboard, (IUnknown**) &m_device, NULL);
    if (FAILED(m_result)) {
        return false;
    }
    m_result = m_device->SetDataFormat(&c_dfDIKeyboard);
    if (FAILED(m_result)) {
        return false;
    }
    if (p_exclusive) {
        m_result = m_device->SetCooperativeLevel(m_hwnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    }
    else {
        m_result = m_device->SetCooperativeLevel(m_hwnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    }
    if (FAILED(m_result)) {
        return false;
    }
    DIPROPDWORD bufferSize;
    bufferSize.diph.dwSize = sizeof(DIPROPDWORD);
    bufferSize.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    bufferSize.diph.dwObj = 0;
    bufferSize.diph.dwHow = DIPH_DEVICE;
    bufferSize.dwData = 16;
    m_result = m_device->SetProperty(DIPROP_BUFFERSIZE, &bufferSize.diph);
    return true;
}

// FUNCTION: GRACHTEN 0x00487600
bool MEDirectInputKeyboard::SetActive(bool p_active)
{
    // The original has this check the wrong way round: it only goes on
    // without a device, and then calls through the null pointer.
    if (m_device) {
        return false;
    }
    if (p_active) {
        m_result = m_device->Acquire();
        if (FAILED(m_result)) {
            return false;
        }
    }
    else {
        m_result = m_device->Unacquire();
        if (FAILED(m_result)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00487640
bool MEDirectInputKeyboard::Read()
{
    Clear();
    if (!m_device) {
        return false;
    }

    DWORD count = 16;
    DIDEVICEOBJECTDATA data[16];
    m_result = m_device->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), data, &count, 0);
    if (FAILED(m_result)) {
        m_device->Acquire();
        m_result = m_device->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), data, &count, 0);
        if (FAILED(m_result)) {
            return false;
        }
    }
    for (DWORD i = 0; i < count; i++) {
        DIDEVICEOBJECTDATA& entry = data[i];
        if (entry.dwData & 0x80) {
            m_keysPressed[entry.dwOfs] = true;
        }
    }

    unsigned char state[256];
    m_result = m_device->GetDeviceState(sizeof(state), state);
    if (FAILED(m_result)) {
        m_device->Acquire();
        m_result = m_device->GetDeviceState(sizeof(state), state);
        if (FAILED(m_result)) {
            return false;
        }
    }
    for (int key = 0; key < 256; key++) {
        m_keysHeld[key] = state[key] >> 7;
        if (m_keysHeld[key]) {
            m_keysPressed[key] = true;
        }
    }
    return MEKeyboard::Read();
}
