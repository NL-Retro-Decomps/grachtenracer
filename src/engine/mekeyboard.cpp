#include "engine/meinput.h"

// GLOBAL: GRACHTEN 0x005229c8
MEKeyboard* g_keyboard;

// GLOBAL: GRACHTEN 0x005229cc
MEJoystick* g_joystick;

// GLOBAL: GRACHTEN 0x0050f1cc
float g_keyStep = 0.1f; // name guessed: how far an arrow key moves the axis

// GLOBAL: GRACHTEN 0x0050f1ec
float g_axisScale = 0.1f; // name guessed: the joystick and the Windows keyboard scale by it

// The level editor's huge VTable0x14 keeps IsKeyDown out of line (0x0042ca00);
// this unused call keeps the build emitting it. name guessed
#pragma inline_depth(0)
bool FUN_keyboard_isKeyDown_holder(MEKeyboard* p_keyboard, int p_key) // name guessed
{
    return p_keyboard->IsKeyDown(p_key) != 0;
}
#pragma inline_depth()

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

// FUNCTION: GRACHTEN 0x004732c0
bool MEKeyboard::VTable0x08()
{
    m_x = 0;
    if (IsKeyDown(VK_LEFT)) {
        m_x = -g_keyStep;
    }
    if (IsKeyDown(VK_RIGHT)) {
        m_x = g_keyStep;
    }
    m_y = 0;
    if (IsKeyDown(VK_UP)) {
        m_y = -g_keyStep;
    }
    if (IsKeyDown(VK_DOWN)) {
        m_y = g_keyStep;
    }
    m_buttons[0] = IsKeyDown(VK_CONTROL);
    m_buttons[1] = IsKeyDown(VK_SHIFT);
    return true;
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
bool MEJoystick::VTable0x14(float p_x, float p_y)
{
    return false;
}

// FUNCTION: GRACHTEN 0x004733e0
MEJoystick::~MEJoystick()
{
    g_joystick = NULL;
}
