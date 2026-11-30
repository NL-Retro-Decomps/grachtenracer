#include "engine/meinput.h"

// GLOBAL: GRACHTEN 0x005229c8
MEKeyboard* g_keyboard;

// GLOBAL: GRACHTEN 0x005229cc
MEJoystick* g_joystick;

// FUNCTION: GRACHTEN 0x004731d0
MEKeyboard::MEKeyboard()
{
    if (g_keyboard) {
        delete g_keyboard;
    }
    g_keyboard = this;
    for (int i = 0; i < 0x100; i++) {
        m_unk0x30[i] = 0;
        m_unk0x130[i] = 0;
    }
}

// FUNCTION: GRACHTEN 0x00473270
MEKeyboard::~MEKeyboard()
{
    g_keyboard = NULL;
}

// FUNCTION: GRACHTEN 0x00473290
void MEKeyboard::VTable0x10()
{
    for (int i = 0; i < 0x100; i++) {
        m_unk0x30[i] = 0;
        m_unk0x130[i] = 0;
    }
}

// FUNCTION: GRACHTEN 0x00473350
MEJoystick::MEJoystick()
{
    if (g_joystick) {
        delete g_joystick;
    }
    g_joystick = this;
}

// FUNCTION: GRACHTEN 0x004733b0
bool MEJoystick::VTable0x14(undefined4 p_a, undefined4 p_b)
{
    return false;
}

// FUNCTION: GRACHTEN 0x004733e0
MEJoystick::~MEJoystick()
{
    g_joystick = NULL;
}
