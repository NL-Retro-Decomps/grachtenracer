/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MINECONTROL_H
#define MINECONTROL_H

#include "torpedocontrol.h"

class ME3DAudioSource;

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ee200
class CMineControl : public CFakeFloatingControl {
public:
    CMineControl(const METransform& p_matrix, MEControl* p_owner); // p_owner name guessed
    // FUNCTION: GRACHTEN 0x00462a20
    // CMineControl::`scalar deleting destructor'
    virtual ~CMineControl();
    static MEParticleSystem* CreateExplosion(const METransform& p_matrix); // name guessed: the game module calls it
    void Update();  // vtable+0x08, goes off when a boat comes near or after a minute
    void Explode(); // 0x00462c60, name guessed

    unsigned int m_dropTime;   // 0xb8, name guessed: the game time when it was laid
    MEControl* m_owner;        // 0xbc, name guessed
    ME3DAudioSource* m_sound;  // 0xc0, name guessed: the explosion

};

#endif // MINECONTROL_H
