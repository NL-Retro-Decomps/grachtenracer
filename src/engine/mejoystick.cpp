/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
bool MEJoystick::SetForce(float p_x, float p_y)
{
    return false;
}

// FUNCTION: GRACHTEN 0x004733e0
MEJoystick::~MEJoystick()
{
    g_joystick = NULL;
}
