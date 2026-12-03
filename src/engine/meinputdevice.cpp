#include "engine/meinput.h"

DECOMP_SIZE_ASSERT(MEInputDevice, 0x30)
DECOMP_SIZE_ASSERT(MEMouse, 0x34)

// GLOBAL: GRACHTEN 0x005226d4
MEInputDevice* g_unk0x5226d4;

// GLOBAL: GRACHTEN 0x005226d8
MEMouse* g_mouse;

// The state of the button at p_index; an index outside the table reads as 0.
// name guessed
// FUNCTION: GRACHTEN 0x0042c9e0
unsigned char MEInputDevice::GetButtonState(int p_index) // name guessed
{
    if (p_index < 0 || p_index >= 0x20) {
        return 0;
    }
    return m_buttons[p_index];
}

// FUNCTION: GRACHTEN 0x0046c0d0
MEInputDevice::MEInputDevice() : m_unk0x04(true)
{
    m_x = 0;
    m_y = 0;
    memset(m_buttons, 0, sizeof(m_buttons));
}

// FUNCTION: GRACHTEN 0x0046c140
MEInputDevice::~MEInputDevice()
{
    if (g_unk0x5226d4 == this) {
        g_unk0x5226d4 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0046c180
MEMouse::MEMouse()
{
    m_unk0x30 = 0;
    if (g_mouse) {
        delete g_mouse;
    }
    g_mouse = this;
}

// FUNCTION: GRACHTEN 0x0046c200
MEMouse::~MEMouse()
{
    g_mouse = NULL;
}
