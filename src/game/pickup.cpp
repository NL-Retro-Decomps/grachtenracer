/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickup.h"

#include "boat.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CPickUp, 0x0c)
DECOMP_SIZE_ASSERT(CTurboPickUp, 0x0c)

// GLOBAL: GRACHTEN 0x004ee380
static const float g_turboTime = 4.0f;

// FUNCTION: GRACHTEN 0x00464c70
void CTurboPickUp::LoadName()
{
    g_stringTable.GetString(10004);
}

// FUNCTION: GRACHTEN 0x00464c80
void CTurboPickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        p_boat->m_turboTime = g_turboTime;
    }
    m_count--;
}
