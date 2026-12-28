/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x0046c180
MEMouse::MEMouse()
{
    m_lastReadTime = 0;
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
