/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

DECOMP_SIZE_ASSERT(MEInputDevice, 0x30)
DECOMP_SIZE_ASSERT(MEMouse, 0x34)

// GLOBAL: GRACHTEN 0x005226d4
MEInputDevice* g_activeInput;

// GLOBAL: GRACHTEN 0x005226d8
MEMouse* g_mouse;

// FUNCTION: GRACHTEN 0x0046c0d0
MEInputDevice::MEInputDevice() : m_available(true)
{
    m_x = 0;
    m_y = 0;
    memset(m_buttons, 0, sizeof(m_buttons));
}

// FUNCTION: GRACHTEN 0x0046c140
MEInputDevice::~MEInputDevice()
{
    if (g_activeInput == this) {
        g_activeInput = NULL;
    }
}
