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

// STUB: GRACHTEN 0x00487b70
MEDirectInputJoystick::~MEDirectInputJoystick()
{
    // TODO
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
