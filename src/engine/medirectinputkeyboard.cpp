#include "engine/meinput.h"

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
    m_unk0x04 = false;
}

// The original puts the "return true" block after the shared "return false".
// FUNCTION: GRACHTEN 0x00487600
bool MEDirectInputKeyboard::VTable0x0c(bool p_on)
{
    // The original has this check the wrong way round: it only goes on
    // without a device, and then calls through the null pointer.
    if (!m_device) {
        HRESULT result;
        if (p_on) {
            result = m_device->Acquire();
        }
        else {
            result = m_device->Unacquire();
        }
        m_result = result;
        if (result >= 0) {
            return true;
        }
    }
    return false;
}
