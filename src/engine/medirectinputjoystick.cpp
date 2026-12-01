#include "engine/meinput.h"

// STUB: GRACHTEN 0x004877b0
MEDirectInputJoystick::MEDirectInputJoystick(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004878e0
CString MEDirectInputJoystick::GetName()
{
    return "DirectInput Joystick";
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
    m_unk0x04 = false;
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
bool MEDirectInputJoystick::VTable0x0c(bool p_on)
{
    if (!m_unk0x04) {
        return false;
    }
    if (!m_device) {
        return false;
    }
    if (p_on) {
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
bool MEDirectInputJoystick::VTable0x08()
{
    if (!m_unk0x04) {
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
    m_result = m_device->GetState(sizeof(state), &state);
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
