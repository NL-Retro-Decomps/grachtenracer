/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef BOAT_H
#define BOAT_H

#include "decomp.h"
#include "engine/mecontrol.h"

// Class name not confirmed by RTTI; the pick-ups write to it. It is a control
// with a physics navigator, probably CBoatControl.
class CBoat : public MEModelControl {
public:
    undefined m_unk0xb8[0xb0]; // 0xb8
    float m_turboTime;         // 0x168
};

#endif // BOAT_H
