/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEOBJECT_H
#define MEOBJECT_H

#include "decomp.h"
#include "engine/mevector3.h"

// Class name not known yet. A thing in the 3D world that a sound can follow.
class MEObject {
public:
    MEVector3 GetPosition() { return MEVector3(m_transform[0][3], m_transform[1][3], m_transform[2][3]); }
    MEVector3 GetVelocity() { return m_velocity; }

    undefined m_unk0x00[0x64];
    float m_transform[3][4]; // 0x64, the position is column 3
    MEVector3 m_velocity;    // 0x94
};

#endif // MEOBJECT_H
