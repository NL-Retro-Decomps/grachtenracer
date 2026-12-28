/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "engine/methreedwords.h"

#include <string.h>

// The menu builds the rotation as a temporary and copies it into the
// argument slot. The position is built directly in its slot. Name guessed.
struct CMainMenuRotation { // SIZE 0x0c
    CMainMenuRotation(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

DECOMP_SIZE_ASSERT(CMainMenuRotation, 0x0c)
DECOMP_SIZE_ASSERT(CMainMenuItem, 0x20)

// FUNCTION: GRACHTEN 0x00417ca0
CMainMenuItem::CMainMenuItem(int p_id, CMainMenuRotation p_rotation, CThreeDwords p_position, const char* p_file) :
    m_id(p_id)
{
    // The two vectors are copied differently in the original: the turn as a
    // whole, the place one value at a time.
    memcpy(&m_rotation, &p_rotation, sizeof(m_rotation));
    m_position.m_x = p_position.m_x;
    m_position.m_y = p_position.m_y;
    m_position.m_z = p_position.m_z;
    m_file = p_file;
}

// The seven items of the main menu, around a circle a seventh of a turn apart.
// name guessed
// GLOBAL: GRACHTEN 0x005208c0
CMainMenuItem g_mainMenuItems[] = {
    CMainMenuItem(101, CMainMenuRotation(-1.5707964f, 0.0f, 0.0f), CThreeDwords(-14.0f, 0.0f, 1.6f), "Media\\Menu\\Main\\champion.meo"),
    CMainMenuItem(102, CMainMenuRotation(-0.67319846f, 0.0f, 0.0f), CThreeDwords(-7.6f, 0.0f, 12.0f), "Media\\Menu\\Main\\timetrial.meo"),
    CMainMenuItem(201, CMainMenuRotation(0.22439948f, 0.0f, 0.0f), CThreeDwords(4.6f, 0.0f, 13.4f), "Media\\Menu\\Main\\sights.meo"),
    CMainMenuItem(401, CMainMenuRotation(1.1219974f, 0.0f, 0.0f), CThreeDwords(13.4f, 0.0f, 4.8f), "Media\\Menu\\Main\\hiscore.meo"),
    CMainMenuItem(501, CMainMenuRotation(2.9171932f, 0.0f, 0.0f), CThreeDwords(12.0f, 0.0f, -7.6f), "Media\\Menu\\Main\\options.meo"),
    CMainMenuItem(801, CMainMenuRotation(2.0195954f, 0.0f, 0.0f), CThreeDwords(1.6f, 0.0f, -14.0f), "Media\\Menu\\Main\\credits.meo"),
    CMainMenuItem(701, CMainMenuRotation(3.8147912f, 0.0f, 0.0f), CThreeDwords(-10.0f, 0.0f, -10.0f), "Media\\Menu\\Main\\exit.meo")
};
