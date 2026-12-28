/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

#include <dinput.h>
#include <math.h>

// GLOBAL: GRACHTEN 0x004ee8f0
static const float g_minForce = -10000.0f;

// Like the mouse's, the joystick's GUIDs and data format are written out, as
// the build does not link dinput.lib. GUID_XAxis to GUID_ZAxis are in
// engine/medirectinputmouse.cpp.

// GLOBAL: GRACHTEN 0x004ef3b0
extern "C" const GUID GUID_RxAxis = {0xa36d02f4, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef3c0
extern "C" const GUID GUID_RyAxis = {0xa36d02f5, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef3d0
extern "C" const GUID GUID_RzAxis = {0xa36d02e3, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef3e0
extern "C" const GUID GUID_Slider = {0xa36d02e4, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef410
extern "C" const GUID GUID_POV = {0xa36d02f2, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// GLOBAL: GRACHTEN 0x004ef4a0
extern "C" const GUID GUID_ConstantForce = {0x13541c20, 0x8e33, 0x11d0, {0x9a, 0xd0, 0x00, 0xa0, 0xc9, 0xa0, 0x6e, 0x35}};

#define ME_JOYSTICK_AXIS(p_guid, p_offset) {&p_guid, p_offset, ME_DIDFT_OPTIONAL | DIDFT_AXIS | DIDFT_ANYINSTANCE, DIDOI_ASPECTPOSITION}
#define ME_JOYSTICK_POV(p_offset) {&GUID_POV, p_offset, ME_DIDFT_OPTIONAL | DIDFT_POV | DIDFT_ANYINSTANCE, 0}
#define ME_JOYSTICK_BUTTON(p_index) {NULL, DIJOFS_BUTTON(p_index), ME_DIDFT_OPTIONAL | DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0}

// GLOBAL: GRACHTEN 0x005133a8
DIOBJECTDATAFORMAT c_rgodfDIJoy[44] = {
    ME_JOYSTICK_AXIS(GUID_XAxis, DIJOFS_X),
    ME_JOYSTICK_AXIS(GUID_YAxis, DIJOFS_Y),
    ME_JOYSTICK_AXIS(GUID_ZAxis, DIJOFS_Z),
    ME_JOYSTICK_AXIS(GUID_RxAxis, DIJOFS_RX),
    ME_JOYSTICK_AXIS(GUID_RyAxis, DIJOFS_RY),
    ME_JOYSTICK_AXIS(GUID_RzAxis, DIJOFS_RZ),
    ME_JOYSTICK_AXIS(GUID_Slider, DIJOFS_SLIDER(0)),
    ME_JOYSTICK_AXIS(GUID_Slider, DIJOFS_SLIDER(1)),
    ME_JOYSTICK_POV(DIJOFS_POV(0)),
    ME_JOYSTICK_POV(DIJOFS_POV(1)),
    ME_JOYSTICK_POV(DIJOFS_POV(2)),
    ME_JOYSTICK_POV(DIJOFS_POV(3)),
    ME_JOYSTICK_BUTTON(0),  ME_JOYSTICK_BUTTON(1),  ME_JOYSTICK_BUTTON(2),  ME_JOYSTICK_BUTTON(3),
    ME_JOYSTICK_BUTTON(4),  ME_JOYSTICK_BUTTON(5),  ME_JOYSTICK_BUTTON(6),  ME_JOYSTICK_BUTTON(7),
    ME_JOYSTICK_BUTTON(8),  ME_JOYSTICK_BUTTON(9),  ME_JOYSTICK_BUTTON(10), ME_JOYSTICK_BUTTON(11),
    ME_JOYSTICK_BUTTON(12), ME_JOYSTICK_BUTTON(13), ME_JOYSTICK_BUTTON(14), ME_JOYSTICK_BUTTON(15),
    ME_JOYSTICK_BUTTON(16), ME_JOYSTICK_BUTTON(17), ME_JOYSTICK_BUTTON(18), ME_JOYSTICK_BUTTON(19),
    ME_JOYSTICK_BUTTON(20), ME_JOYSTICK_BUTTON(21), ME_JOYSTICK_BUTTON(22), ME_JOYSTICK_BUTTON(23),
    ME_JOYSTICK_BUTTON(24), ME_JOYSTICK_BUTTON(25), ME_JOYSTICK_BUTTON(26), ME_JOYSTICK_BUTTON(27),
    ME_JOYSTICK_BUTTON(28), ME_JOYSTICK_BUTTON(29), ME_JOYSTICK_BUTTON(30), ME_JOYSTICK_BUTTON(31),
};

// GLOBAL: GRACHTEN 0x004ef758
extern "C" const DIDATAFORMAT c_dfDIJoystick = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_ABSAXIS, sizeof(DIJOYSTATE), 44, c_rgodfDIJoy};

// DIEFFECT of DirectInput 6 and later, which ends with dwStartDelay; the game
// fills in 0x38 bytes. The original leaves dwStartDelay unset.
struct MEDIEffect { // SIZE 0x38
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwDuration;
    DWORD dwSamplePeriod;
    DWORD dwGain;
    DWORD dwTriggerButton;
    DWORD dwTriggerRepeatInterval;
    DWORD cAxes;
    LPDWORD rgdwAxes;
    LPLONG rglDirection;
    LPDIENVELOPE lpEnvelope;
    DWORD cbTypeSpecificParams;
    LPVOID lpvTypeSpecificParams;
    DWORD dwStartDelay;
};

DECOMP_SIZE_ASSERT(MEDIEffect, 0x38)

typedef HRESULT(WINAPI* MEDirectInputCreateProc)(HINSTANCE, DWORD, IMEDirectInput**, IUnknown*);

// FUNCTION: GRACHTEN 0x004877b0
MEDirectInputJoystick::MEDirectInputJoystick(HWND p_hwnd, HINSTANCE p_instance, bool p_forceFeedback, bool p_exclusive)
    : m_library(NULL), m_effect(NULL), m_input(NULL), m_device(NULL), m_forceFeedback(p_forceFeedback), m_hwnd(p_hwnd)
{
    m_library = LoadLibrary("DINPUT.DLL");
    if (m_library) {
        MEDirectInputCreateProc create = (MEDirectInputCreateProc) GetProcAddress(m_library, "DirectInputCreateA");
        if (create) {
            m_result = create(p_instance, 0x700, &m_input, NULL);
            if (FAILED(m_result)) {
                CString message;
                message.Format("Joystick error %i in function \"%s\" in Class \"MEDirectInputJoystick\"", m_result, "DirectInputCreate");
            }
            else {
                if (Init(p_exclusive)) {
                    return;
                }
                if (m_effect) {
                    m_effect->Release();
                    m_effect = NULL;
                }
                if (m_device) {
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

// FUNCTION: GRACHTEN 0x004878e0
CString MEDirectInputJoystick::GetName()
{
    return "DirectInput Joystick";
}

// FUNCTION: GRACHTEN 0x00487930
bool MEDirectInputJoystick::Init(bool p_exclusive)
{
    DWORD flags = DIEDFL_ATTACHEDONLY;
    if (m_forceFeedback) {
        flags = DIEDFL_ATTACHEDONLY | 0x100; // DIEDFL_FORCEFEEDBACK, which DirectInput 5 does not have
    }
    m_result = m_input->EnumDevices(DIDEVTYPE_JOYSTICK, EnumDevice, NULL, flags);
    if (!CheckResult(m_result, "EnumDevices")) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    m_result = m_device->SetDataFormat(&c_dfDIJoystick);
    if (!CheckResult(m_result, "SetDataFormat")) {
        return false;
    }
    if (p_exclusive) {
        m_result = m_device->SetCooperativeLevel(m_hwnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    }
    else {
        m_result = m_device->SetCooperativeLevel(m_hwnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    }
    if (!CheckResult(m_result, "SetCooperativeLevel")) {
        return false;
    }

    DIPROPRANGE range;
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = -1000;
    range.lMax = 1000;
    range.diph.dwObj = DIJOFS_X;
    m_result = m_device->SetProperty(DIPROP_RANGE, &range.diph);
    range.diph.dwObj = DIJOFS_Y;
    m_result = m_device->SetProperty(DIPROP_RANGE, &range.diph);
    range.diph.dwObj = DIJOFS_Z;
    m_result = m_device->SetProperty(DIPROP_RANGE, &range.diph);
    range.diph.dwObj = DIJOFS_RZ;
    m_result = m_device->SetProperty(DIPROP_RANGE, &range.diph);

    if (m_forceFeedback) {
        DIPROPDWORD autoCenter;
        autoCenter.diph.dwSize = sizeof(DIPROPDWORD);
        autoCenter.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        autoCenter.diph.dwObj = 0;
        autoCenter.diph.dwHow = DIPH_DEVICE;
        autoCenter.dwData = DIPROPAUTOCENTER_OFF;
        m_result = m_device->SetProperty(DIPROP_AUTOCENTER, &autoCenter.diph);
        if (FAILED(m_result)) {
            return false;
        }

        DWORD axes[2] = {DIJOFS_X, DIJOFS_Y};
        LONG directions[2] = {0, 0};
        DICONSTANTFORCE force;
        force.lMagnitude = 0;

        MEDIEffect effect;
        effect.dwSize = sizeof(MEDIEffect);
        effect.dwFlags = DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS;
        effect.dwDuration = INFINITE;
        effect.dwSamplePeriod = 0;
        effect.dwGain = DI_FFNOMINALMAX;
        effect.dwTriggerButton = DIEB_NOTRIGGER;
        effect.dwTriggerRepeatInterval = 0;
        effect.cAxes = 2;
        effect.rgdwAxes = axes;
        effect.rglDirection = directions;
        effect.lpEnvelope = NULL;
        effect.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
        effect.lpvTypeSpecificParams = &force;
        m_result = m_device->CreateEffect(GUID_ConstantForce, &effect, &m_effect, NULL);
        if (!CheckResult(m_result, "CreateEffect")) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00487b70
MEDirectInputJoystick::~MEDirectInputJoystick()
{
    if (m_effect) {
        m_effect->Release();
        m_effect = NULL;
    }
    if (m_device) {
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

// GLOBAL: GRACHTEN 0x004ef330
extern "C" const GUID IID_IDirectInputDevice2A = {0x5944e682, 0xc92e, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// FUNCTION: GRACHTEN 0x00487c00
BOOL CALLBACK MEDirectInputJoystick::EnumDevice(const MEDeviceInstance* p_instance, void* p_context)
{
    IUnknown* device;
    if (FAILED(((MEDirectInputJoystick*) g_joystick)->m_input->CreateDevice(p_instance->m_instance, &device, NULL))) {
        return TRUE;
    }
    IMEDirectInputDevice* device2;
    device->QueryInterface(IID_IDirectInputDevice2A, (void**) &device2);
    ((MEDirectInputJoystick*) g_joystick)->m_device = device2;
    return FALSE;
}

// FUNCTION: GRACHTEN 0x00487c60
bool MEDirectInputJoystick::SetActive(bool p_active)
{
    if (!m_available) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (p_active) {
        m_device->Acquire();
        if (m_effect) {
            m_effect->Start(1, 0);
        }
    }
    else {
        m_device->Unacquire();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00487cb0
bool MEDirectInputJoystick::Read()
{
    if (!m_available) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    m_result = m_device->Poll();
    if (m_result < 0) {
        m_result = m_device->Acquire();
        return false;
    }
    MEJoystickState state;
    m_result = m_device->GetDeviceState(sizeof(state), &state);
    if (!CheckResult(m_result, "GetDeviceState")) {
        m_result = m_device->Acquire();
        return false;
    }
    m_x = state.m_x * 0.001;
    m_y = state.m_y * 0.001;
    m_x *= g_axisScale;
    m_y *= g_axisScale;
    for (int i = 0; i < 32; i++) {
        m_buttons[i] = state.m_buttons[i] >> 7;
    }
    return true;
}

// The original's -10000.0f lies right after this class's vtable; naming it
// here keeps the x87 operands paired without changing the immediate stores.
// FUNCTION: GRACHTEN 0x00487d90
bool MEDirectInputJoystick::SetForce(float p_x, float p_y)
{
    if (!m_available || !m_forceFeedback) {
        return false;
    }

    p_x *= 10000.0f;
    p_y *= 10000.0f;
    if (p_x < g_minForce) {
        p_x = -10000.0f;
    }
    else if (p_x > 10000.0f) {
        p_x = 10000.0f;
    }
    if (p_y < g_minForce) {
        p_y = g_minForce;
    }
    else if (p_y > 10000.0f) {
        p_y = 10000.0f;
    }

    LONG directions[2];
    directions[0] = p_x;
    directions[1] = p_y;
    DICONSTANTFORCE force;
    force.lMagnitude = sqrt(p_x * p_x + p_y * p_y);

    MEDIEffect effect;
    effect.dwSize = sizeof(MEDIEffect);
    effect.dwFlags = DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS;
    effect.cAxes = 2;
    effect.rglDirection = directions;
    effect.lpEnvelope = NULL;
    effect.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
    effect.lpvTypeSpecificParams = &force;
    m_result = m_effect->SetParameters(&effect, DIEP_DIRECTION | DIEP_TYPESPECIFICPARAMS | DIEP_START);
    return true;
}

// FUNCTION: GRACHTEN 0x00487ec0
bool MEDirectInputJoystick::CheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result >= 0) {
        return true;
    }
    CString message;
    message.Format("Joystick error %i in function \"%s\" in Class \"MEDirectInputJoystick\"", p_result, p_function);
    return false;
}
