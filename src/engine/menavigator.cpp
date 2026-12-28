/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/menavigator.h"
#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MENavigator, 0x0c)

// FUNCTION: GRACHTEN 0x004a8b00
MENavigator::MENavigator(MEControl* p_control) : m_control(p_control), m_world(g_world)
{
    if (m_world) {
        m_world->AddNavigator(this);
    }
    if (p_control) {
        p_control->SetNavigator(this);
    }
}

// The original inlines this body into MENavigator's deleting destructor
// (0x004a8b40) but calls it from the derived destructors, as with MELight.
// FUNCTION: GRACHTEN 0x004a8b70
MENavigator::~MENavigator()
{
    if (m_world) {
        m_world->RemoveNavigator(this);
    }
}

// FUNCTION: GRACHTEN 0x004a8b90
void MENavigator::Attach()
{
    if (!m_world) {
        m_world = g_world;
        if (m_world) {
            m_world->AddNavigator(this);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a8bb0
void MENavigator::Detach()
{
    m_world = NULL;
}
