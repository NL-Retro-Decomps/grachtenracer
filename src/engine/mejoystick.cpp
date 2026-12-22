#include "engine/meinput.h"

// GLOBAL: GRACHTEN 0x005229cc
MEJoystick* g_joystick;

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
