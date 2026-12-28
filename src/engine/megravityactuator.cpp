/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meactuator.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047d1d0
void MEGravityActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    float mass = p_navigator->m_mass;
    p_navigator->AddForce(MEVector3(mass * m_gravity.m_x, mass * m_gravity.m_y, mass * m_gravity.m_z));
}
