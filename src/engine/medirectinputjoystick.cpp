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
